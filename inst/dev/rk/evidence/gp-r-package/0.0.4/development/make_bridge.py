#!/usr/bin/env python3
"""Generate rkgpeval's native ABI headers and R bridge from the emission schema.

Usage: make_bridge.py SCHEMA_JSON EMIT_DIRECTORY PREVIOUS_BRIDGE_C SOURCE_DIRECTORY

Writes SOURCE_DIRECTORY/src/model_abi.h (the CBE ABI of the density cuts and
the basis query), src/trajectory_abi.h (the emitted C++ prototypes of the three
trajectory queries) and src/bridge.c. The bridge keeps the previous version's
generic R readers (everything before its first struct) and generates the
model-specific marshalling. It holds no model mathematics.
"""
import json
import re
import sys
from pathlib import Path

schema_path, emit, previous, source = sys.argv[1:]
schema = json.loads(Path(schema_path).read_text())
inputs, basis_have, trajectory_have = schema["inputs"], schema["basis_have"], schema["trajectory_have"]
types = dict(inputs)
emit, source = Path(emit), Path(source)
prelude = Path(previous).read_text().split("\ntypedef struct {", 1)[0].rstrip() + "\n"
vector_element = {"Vector{Float64}": "double", "Vector{Int64}": "int64_t"}


def is_vector(name):
    return types[name].startswith("Vector")


# ---- model_abi.h: the CBE ABI (unsigned 64-bit integers, unsigned char booleans,
# void* pointers, uint32_t status), as exported by kernel.c.
def cbe_params(names, extra):
    out = []
    for n in names:
        if is_vector(n):
            out += [f"void *{n}", f"uint64_t {n}_n"]
        else:
            out.append({"Float64": f"double {n}", "Int64": f"uint64_t {n}", "Bool": f"unsigned char {n}"}[types[n]])
    return ", ".join(out + extra)


full = [n for n, _ in inputs]
abi = ["/* Exact CBE scalar/pointer ABI; kernel.c remains verbatim exporter output. */",
       "#ifndef RKGP_MODEL_ABI_H", "#define RKGP_MODEL_ABI_H", "#include <stdint.h>"]
for cut, extra in (("gp_full", []), ("gp_staged", ["void *basis", "uint64_t basis_n"])):
    abi.append(f"uint32_t {cut}({cbe_params(full, extra + ['void *result'])});")
    abi.append(f"void {cut}_gradient({cbe_params(full, extra + ['void *gradient'])});")
abi.append(f"uint32_t gp_basis({cbe_params(basis_have, ['void *result', 'uint64_t capacity', 'void *length'])});")
abi.append("#endif")
(source / "src/model_abi.h").write_text("\n".join(abi) + "\n")

# ---- trajectory_abi.h: the emitted C++ prototypes, copied from the sources.
prototypes = []
for name in ("epinow2_reports", "epinow2_R", "epinow2_infections"):
    text = (emit / f"{name}.cpp").read_text()
    match = re.search(r'extern "C" int ' + name + r'\(([^)]*)\)', text)
    prototypes.append(f"int {name}({match.group(1)});")
(source / "src/trajectory_abi.h").write_text(
    "#ifndef EPINOW2_TRAJECTORIES_H\n#define EPINOW2_TRAJECTORIES_H\n#include <stdint.h>\n"
    "#include <stdbool.h>\n#ifdef __cplusplus\nextern \"C\" {\n#endif\n" + "\n".join(prototypes)
    + "\n#ifdef __cplusplus\n}\n#endif\n#endif\n")


# ---- bridge.c
def members(names, signed):
    out = []
    for n in names:
        if is_vector(n):
            element = "double" if "Float64" in types[n] else "int64_t"
            out += [f"    {'const ' if signed else ''}{element} *{n};", f"    {'int64_t' if signed else 'uint64_t'} {n}_n;"]
        else:
            t = {"Float64": "double", "Int64": "int64_t" if signed else "uint64_t",
                 "Bool": "bool" if signed else "unsigned char"}[types[n]]
            out.append(f"    {t} {n};")
    return out


def readers(names, signed):
    out = []
    for n in names:
        src = "q" if n == "q" else f'field(data, "{n}")'
        if is_vector(n):
            kind = "real" if "Float64" in types[n] else "i64"
            fn = f"read_trajectory_{kind}_vector" if signed else f"read_{kind}_vector"
            out.append(f'    a.{n} = {fn}({src}, "{n}", &a.{n}_n, protections);')
        else:
            fn = {"Float64": "read_real_scalar", "Bool": "read_bool_scalar",
                  "Int64": "read_signed_i64_scalar" if signed else "read_i64_scalar"}[types[n]]
            out.append(f'    a.{n} = {fn}({src}, "{n}");')
    return out


def call_args(names):
    out = []
    for n in names:
        out += [f"a.{n}", f"a.{n}_n"] if is_vector(n) else [f"a.{n}"]
    return ", ".join(out)


model_call = call_args(full)
traj_call = call_args(trajectory_have)
traj_params = []
for n in trajectory_have:
    if is_vector(n):
        element = "double" if "Float64" in types[n] else "int64_t"
        traj_params += [f"const {element} *{n}", f"int64_t {n}_n"]
    else:
        traj_params.append({"Float64": f"double {n}", "Int64": f"int64_t {n}", "Bool": f"bool {n}"}[types[n]])
basis_read = "\n".join(
    f'    {"unsigned char" if types[n] == "Bool" else "uint64_t" if types[n] == "Int64" else "double"} {n} = '
    f'{ {"Bool": "read_bool_scalar", "Int64": "read_i64_scalar", "Float64": "read_real_scalar"}[types[n]] }'
    f'(field(data, "{n}"), "{n}");' for n in basis_have)
basis_args = ", ".join(basis_have)

bridge = prelude + f"""
typedef struct {{
{chr(10).join(members(full, False))}
}} model_args;
static model_args read_model(SEXP q, SEXP data, int *protections) {{
    model_args a;
{chr(10).join(readers(full, False))}
    return a;
}}

SEXP rkgp_evaluate(SEXP q, SEXP data, SEXP mode, SEXP basis) {{
    if (TYPEOF(mode) != STRSXP || XLENGTH(mode) != 1 || STRING_ELT(mode, 0) == NA_STRING)
        Rf_error("mode must be full or staged");
    const char *name = CHAR(STRING_ELT(mode, 0));
    int staged = strcmp(name, "staged") == 0;
    if (!staged && strcmp(name, "full") != 0) Rf_error("mode must be full or staged");
    int protections = 0;
    model_args a = read_model(q, data, &protections);
    double *bp = NULL; uint64_t bn = 0;
    if (staged && basis != R_NilValue)
        bp = read_real_vector(basis, "basis", &bn, &protections);
    double value = 0.0;
    uint32_t status;
    if (!staged) status = gp_full({model_call}, &value);
    else status = gp_staged({model_call}, bp, bn, &value);
    /* Raw gradient has no status ABI; propagate the primal's error first. */
    check_status(status);
    SEXP gradient = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)a.q_n)); ++protections;
    if (!staged) gp_full_gradient({model_call}, REAL(gradient));
    else gp_staged_gradient({model_call}, bp, bn, REAL(gradient));
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 2)); ++protections;
    SEXP labels = PROTECT(Rf_allocVector(STRSXP, 2)); ++protections;
    SET_VECTOR_ELT(result, 0, Rf_ScalarReal(value));
    SET_VECTOR_ELT(result, 1, gradient);
    SET_STRING_ELT(labels, 0, Rf_mkChar("value")); SET_STRING_ELT(labels, 1, Rf_mkChar("gradient"));
    Rf_setAttrib(result, R_NamesSymbol, labels);
    UNPROTECT(protections); return result;
}}
SEXP rkgp_basis(SEXP data) {{
{basis_read}
    uint64_t n = 0;
    check_status(gp_basis({basis_args}, NULL, 0, &n));
    if (n > (uint64_t)R_XLEN_T_MAX || n > SIZE_MAX / sizeof(double))
        Rf_error("basis length exceeds R allocation limits");
    SEXP result = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n));
    uint64_t filled = n;
    check_status(gp_basis({basis_args}, REAL(result), n, &filled));
    if (filled != n) Rf_error("basis length changed between query and fill");
    UNPROTECT(1); return result;
}}
/* Trajectory HAVE marshalling; no likelihood/prior-only inputs are read. */
static const double *read_trajectory_real_vector(SEXP x, const char *name,
        int64_t *n, int *protections) {{
    uint64_t size;
    double *value = read_real_vector(x, name, &size, protections);
    /* vector_length has already established size <= INT64_MAX. */
    *n = (int64_t)size;
    return value;
}}
static const int64_t *read_trajectory_i64_vector(SEXP x, const char *name,
        int64_t *n, int *protections) {{
    uint64_t size;
    int64_t *value = read_i64_vector(x, name, &size, protections);
    *n = (int64_t)size;
    return value;
}}
typedef struct {{
{chr(10).join(members(trajectory_have, True))}
}} trajectory_args;
static trajectory_args read_trajectory_model(SEXP q, SEXP data, int *protections) {{
    trajectory_args a;
{chr(10).join(readers(trajectory_have, True))}
    return a;
}}
typedef int (*trajectory_function)({", ".join(traj_params)}, double *result,
        int64_t capacity, int64_t *length);
SEXP rkgp_trajectories(SEXP q, SEXP data) {{
    int protections = 0;
    trajectory_args a = read_trajectory_model(q, data, &protections);
    const trajectory_function functions[] = {{
        epinow2_R, epinow2_infections, epinow2_reports
    }};
    const char *const labels[] = {{"R", "infections", "expected_reports"}};
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 3)); ++protections;
    SEXP names = PROTECT(Rf_allocVector(STRSXP, 3)); ++protections;
    for (int j = 0; j < 3; ++j) {{
        int64_t n = 0;
        check_status((uint32_t)functions[j]({traj_call}, NULL, 0, &n));
        if (n < 0 || (uint64_t)n > (uint64_t)R_XLEN_T_MAX ||
                (uint64_t)n > SIZE_MAX / sizeof(double))
            Rf_error("trajectory length exceeds R allocation limits");
        SEXP values = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n)); ++protections;
        int64_t filled = n;
        check_status((uint32_t)functions[j]({traj_call}, REAL(values), n, &filled));
        if (filled != n) Rf_error("trajectory length changed between query and fill");
        SET_VECTOR_ELT(result, j, values);
        SET_STRING_ELT(names, j, Rf_mkChar(labels[j]));
    }}
    Rf_setAttrib(result, R_NamesSymbol, names);
    UNPROTECT(protections);
    return result;
}}

static const R_CallMethodDef methods[] = {{
    {{"rkgp_evaluate", (DL_FUNC)&rkgp_evaluate, 4}},
    {{"rkgp_basis", (DL_FUNC)&rkgp_basis, 1}},
    {{"rkgp_trajectories", (DL_FUNC)&rkgp_trajectories, 2}},
    {{NULL, NULL, 0}}
}};
void attribute_visible R_init_rkgpeval(DllInfo *dll) {{
    R_registerRoutines(dll, NULL, methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
}}
"""
(source / "src/bridge.c").write_text(bridge)
print("wrote model_abi.h, trajectory_abi.h and bridge.c:", len(full), "model inputs,",
      len(trajectory_have), "trajectory inputs")
