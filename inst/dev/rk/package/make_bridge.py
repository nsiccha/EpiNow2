#!/usr/bin/env python3
"""Generate private R marshalling, its Rcpp exports and the CBE ABI.

The retained readers and density/basis bridge are from the accepted rkgpeval
bridge. The density and every trajectory take the GP basis that the basis cut
prepares once per data set. No model equation or derivative belongs here.
"""
import json
import sys
from pathlib import Path

schema_path, destination = sys.argv[1:]
schema = json.loads(Path(schema_path).read_text())
inputs, basis_have = schema["inputs"], schema["basis_have"]
trajectories = schema["trajectories"]
types = dict(inputs)
source = Path(destination)
prelude = Path(__file__).with_name("readers.c.in").read_text()

def is_vector(name):
    return types[name].startswith("Vector")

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
       "#ifndef EPINOW2_RK_MODEL_ABI_H", "#define EPINOW2_RK_MODEL_ABI_H", "#include <stdint.h>"]
prepared = ["void *basis", "uint64_t basis_n"]
vector_out = ["void *result", "uint64_t capacity", "void *length"]
abi.append(f"uint32_t gp_staged({cbe_params(full, prepared + ['void *result'])});")
abi.append(f"void gp_staged_gradient({cbe_params(full, prepared + ['void *gradient'])});")
abi.append(f"uint32_t gp_basis({cbe_params(basis_have, vector_out)});")
for name in trajectories:
    abi.append(f"uint32_t epinow2_{name}({cbe_params(full, prepared + vector_out)});")
abi.append("#endif")
(source / "rk_model_abi.h").write_text("\n".join(abi) + "\n")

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
/* NULL stands for an empty basis, which a disabled GP never reads. */
static double *read_basis(SEXP basis, uint64_t *n, int *protections) {{
    *n = 0;
    return basis == R_NilValue ? NULL : read_real_vector(basis, "basis", n, protections);
}}

SEXP epinow2_rk_evaluate_bridge(SEXP q, SEXP data, SEXP basis) {{
    int protections = 0;
    model_args a = read_model(q, data, &protections);
    uint64_t bn = 0;
    double *bp = read_basis(basis, &bn, &protections);
    double value = 0.0;
    /* Raw gradient has no status ABI; propagate the primal's error first. */
    check_status(gp_staged({model_call}, bp, bn, &value));
    SEXP gradient = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)a.q_n)); ++protections;
    gp_staged_gradient({model_call}, bp, bn, REAL(gradient));
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 2)); ++protections;
    SEXP labels = PROTECT(Rf_allocVector(STRSXP, 2)); ++protections;
    SET_VECTOR_ELT(result, 0, Rf_ScalarReal(value));
    SET_VECTOR_ELT(result, 1, gradient);
    SET_STRING_ELT(labels, 0, Rf_mkChar("value")); SET_STRING_ELT(labels, 1, Rf_mkChar("gradient"));
    Rf_setAttrib(result, R_NamesSymbol, labels);
    UNPROTECT(protections); return result;
}}
SEXP epinow2_rk_basis_bridge(SEXP data) {{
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
typedef uint32_t (*trajectory_function)({cbe_params(full, prepared + vector_out)});
SEXP epinow2_rk_trajectories_bridge(SEXP q, SEXP data, SEXP basis) {{
    int protections = 0;
    model_args a = read_model(q, data, &protections);
    uint64_t bn = 0;
    double *bp = read_basis(basis, &bn, &protections);
    const trajectory_function functions[] = {{
        {", ".join("epinow2_" + port for port in trajectories)}
    }};
    const char *const labels[] = {{
        {", ".join('"' + port + '"' for port in trajectories)}
    }};
    SEXP result = PROTECT(Rf_allocVector(VECSXP, {len(trajectories)}));
    ++protections;
    SEXP names = PROTECT(Rf_allocVector(STRSXP, {len(trajectories)}));
    ++protections;
    for (int j = 0; j < {len(trajectories)}; ++j) {{
        uint64_t n = 0;
        check_status(functions[j]({model_call}, bp, bn, NULL, 0, &n));
        if (n > (uint64_t)R_XLEN_T_MAX || n > SIZE_MAX / sizeof(double))
            Rf_error("trajectory length exceeds R allocation limits");
        SEXP values = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n));
        ++protections;
        uint64_t filled = n;
        check_status(functions[j]({model_call}, bp, bn, REAL(values), n, &filled));
        if (filled != n)
            Rf_error("trajectory length changed between query and fill");
        SET_VECTOR_ELT(result, j, values);
        SET_STRING_ELT(names, j, Rf_mkChar(labels[j]));
    }}
    Rf_setAttrib(result, R_NamesSymbol, names);
    UNPROTECT(protections);
    return result;
}}
"""
(source / "rk_bridge.c").write_text(bridge)

exports = """#include <Rcpp.h>

extern "C" {
SEXP epinow2_rk_evaluate_bridge(SEXP, SEXP, SEXP);
SEXP epinow2_rk_basis_bridge(SEXP);
SEXP epinow2_rk_trajectories_bridge(SEXP, SEXP, SEXP);
}

// Generated with rk_bridge.c by inst/dev/rk/package/make_bridge.py.
// Registration is generated together with the Stan modules by rstantools.
// The density and trajectories take the basis that .rk_basis() prepares once.
// [[Rcpp::export(name = ".rk_evaluate")]]
SEXP epinow2_rk_evaluate(SEXP q, SEXP data, SEXP basis) {
    return epinow2_rk_evaluate_bridge(q, data, basis);
}

// [[Rcpp::export(name = ".rk_basis")]]
SEXP epinow2_rk_basis(SEXP data) {
    return epinow2_rk_basis_bridge(data);
}

// [[Rcpp::export(name = ".rk_trajectories")]]
SEXP epinow2_rk_trajectories(SEXP q, SEXP data, SEXP basis) {
    return epinow2_rk_trajectories_bridge(q, data, basis);
}
"""
(source / "rk_exports.cpp").write_text(exports)
print("wrote RK ABI, bridge and exports", len(full), "inputs", len(trajectories), "trajectories")
