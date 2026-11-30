from pathlib import Path
import hashlib,json,re,shutil
root=Path(__file__).parent;p=root/'rkgpeval';accepted=root.parent/'static-gp-952fea';long=root.parent/'static-gp-long-acceptance'
assert not p.exists()
for folder in ['R','src','man','tests','inst/provenance','inst/licenses']:(p/folder).mkdir(parents=True,exist_ok=True)
sha=lambda x:hashlib.sha256(Path(x).read_bytes()).hexdigest()
assert sha(long/'c-export/kernel.c')=='9a581015fa4e8affe91097fa9f5226d408fda7a908660c6fbcc54ccfa1b84859'
shutil.copy2(long/'c-export/kernel.c',p/'src/kernel.c');shutil.copy2(accepted/'emitted/rmath-bridge.c',p/'src/rmath_bridge.c')
schema=json.loads((accepted/'schema.json').read_text());basis_names=json.loads((accepted/'emitted/native-receipt.json').read_text())['basis_have'];types=dict(schema)
# Header and argument dispatch are mechanical ABI plumbing, with no numerical code.
raw={'Float64':'double','Int64':'uint64_t','Bool':'unsigned char'}
args=[];members=[];bindings=[];call=[]
for name,typ in schema:
 if typ.startswith('Vector'):
  ctyp='double' if 'Float64' in typ else 'int64_t'
  members += [f'    {ctyp} *{name};',f'    uint64_t {name}_n;']
  args += [f'void *{name}',f'uint64_t {name}_n'];call += [f'a.{name}',f'a.{name}_n']
  if name!='q':bindings.append(f'    a.{name} = read_{"real" if ctyp=="double" else "i64"}_vector(field(data, "{name}"), "{name}", &a.{name}_n, protections);')
 else:
  members.append(f'    {raw[typ]} {name};');args.append(f'{raw[typ]} {name}');call.append(f'a.{name}')
  read={'Float64':'real_scalar','Int64':'i64_scalar','Bool':'bool_scalar'}[typ]
  bindings.append(f'    a.{name} = read_{read}(field(data, "{name}"), "{name}");')
header=['/* Exact CBE scalar/pointer ABI; kernel.c remains verbatim exporter output. */','#ifndef RKGP_MODEL_ABI_H','#define RKGP_MODEL_ABI_H','#include <stdint.h>']
for mode in ['original','full','staged']:
 sig=args+(['void *basis','uint64_t basis_n'] if mode=='staged' else [])
 header += [f'uint32_t gp_{mode}('+', '.join(sig+['void *result'])+');',f'void gp_{mode}_gradient('+', '.join(sig+['void *gradient'])+');']
header.append('uint32_t gp_basis('+', '.join([raw[types[n]]+' '+n for n in basis_names]+['void *result','uint64_t capacity','void *length'])+');')
header+=['#endif',''];(p/'src/model_abi.h').write_text('\n'.join(header))
body=r'''/* R-owned marshalling only. Model values/gradients stay in unchanged kernel.c. */
#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <string.h>
#include "model_abi.h"

static SEXP field(SEXP data, const char *name) {
    if (TYPEOF(data) != VECSXP) Rf_error("data must be a named list");
    SEXP names = Rf_getAttrib(data, R_NamesSymbol);
    if (TYPEOF(names) == STRSXP && XLENGTH(names) == XLENGTH(data))
        for (R_xlen_t j = 0; j < XLENGTH(data); ++j)
            if (STRING_ELT(names, j) != NA_STRING &&
                strcmp(CHAR(STRING_ELT(names, j)), name) == 0)
                return VECTOR_ELT(data, j);
    Rf_error("missing data field '%s'", name);
    return R_NilValue;
}
static void numeric(SEXP x, const char *name) {
    if (TYPEOF(x) != REALSXP && TYPEOF(x) != INTSXP)
        Rf_error("'%s' must be a numeric vector", name);
}
static double read_real_scalar(SEXP x, const char *name) {
    numeric(x, name);
    if (XLENGTH(x) != 1) Rf_error("'%s' must have length one", name);
    /* Float64 NaN/Inf and inactive settings are passed to the model unchanged. */
    return TYPEOF(x) == REALSXP ? REAL(x)[0] : Rf_asReal(x);
}
static int64_t i64_element(SEXP x, R_xlen_t j, const char *name) {
    if (TYPEOF(x) == INTSXP) {
        int v = INTEGER(x)[j];
        if (v == NA_INTEGER) Rf_error("'%s' cannot represent NA as Int64", name);
        return (int64_t)v;
    }
    double v = REAL(x)[j];
    /* Upper bound is exclusive: double(INT64_MAX) rounds to 2^63. */
    if (!R_FINITE(v) || v < -0x1p63 || v >= 0x1p63 || trunc(v) != v)
        Rf_error("'%s' must contain representable Int64 values", name);
    return (int64_t)v;
}
static uint64_t read_i64_scalar(SEXP x, const char *name) {
    numeric(x, name);
    if (XLENGTH(x) != 1) Rf_error("'%s' must have length one", name);
    /* Signed-to-unsigned conversion preserves the CBE integer bit pattern. */
    return (uint64_t)i64_element(x, 0, name);
}
static unsigned char read_bool_scalar(SEXP x, const char *name) {
    if (XLENGTH(x) != 1) Rf_error("'%s' must have length one", name);
    double v;
    if (TYPEOF(x) == LGLSXP) {
        int b = LOGICAL(x)[0];
        if (b == NA_LOGICAL) Rf_error("'%s' cannot represent NA as Bool", name);
        v = (double)b;
    } else v = read_real_scalar(x, name);
    if (v != 0.0 && v != 1.0) Rf_error("'%s' must be TRUE, FALSE, zero or one", name);
    return (unsigned char)v;
}
static uint64_t vector_length(SEXP x, const char *name) {
    R_xlen_t n = XLENGTH(x);
    if ((uint64_t)n > (uint64_t)INT64_MAX || (uint64_t)n > SIZE_MAX / sizeof(double))
        Rf_error("'%s' is too long for the native ABI", name);
    return (uint64_t)n;
}
static double *read_real_vector(SEXP x, const char *name, uint64_t *n, int *protections) {
    numeric(x, name); *n = vector_length(x, name);
    SEXP value = PROTECT(Rf_coerceVector(x, REALSXP)); ++*protections;
    return REAL(value);
}
static int64_t *read_i64_vector(SEXP x, const char *name, uint64_t *n, int *protections) {
    (void)protections; numeric(x, name); *n = vector_length(x, name);
    int64_t *out = (int64_t *)R_alloc(*n ? (size_t)*n : 1, sizeof(int64_t));
    for (R_xlen_t j = 0; j < XLENGTH(x); ++j) out[j] = i64_element(x, j, name);
    return out;
}
static void check_status(uint32_t status) {
    static const char *const text[] = {"success", "shape/input", "length", "bounds", "domain", "allocation", "capacity", "inexact conversion", "overflow"};
    if (status) Rf_error("GP kernel status %u (%s)", (unsigned)status,
        status < sizeof(text) / sizeof(*text) ? text[status] : "unknown");
}

/* MODEL_STRUCT */
static model_args read_model(SEXP q, SEXP data, int *protections) {
    model_args a;
    a.q = read_real_vector(q, "q", &a.q_n, protections);
/* MODEL_BINDINGS */
    return a;
}

SEXP rkgp_evaluate(SEXP q, SEXP data, SEXP mode, SEXP basis) {
    if (TYPEOF(mode) != STRSXP || XLENGTH(mode) != 1 || STRING_ELT(mode, 0) == NA_STRING)
        Rf_error("mode must be original, full or staged");
    const char *name = CHAR(STRING_ELT(mode, 0));
    int selected = strcmp(name, "original") == 0 ? 0 : strcmp(name, "full") == 0 ? 1 : strcmp(name, "staged") == 0 ? 2 : -1;
    if (selected < 0) Rf_error("mode must be original, full or staged");
    int protections = 0;
    model_args a = read_model(q, data, &protections);
    double *bp = NULL; uint64_t bn = 0;
    if (selected == 2 && basis != R_NilValue)
        bp = read_real_vector(basis, "basis", &bn, &protections);
    double value = 0.0;
    uint32_t status;
/* PRIMAL_DISPATCH */
    /* Raw gradient has no status ABI; propagate the primal's error first. */
    check_status(status);
    SEXP gradient = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)a.q_n)); ++protections;
/* GRADIENT_DISPATCH */
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 2)); ++protections;
    SEXP labels = PROTECT(Rf_allocVector(STRSXP, 2)); ++protections;
    SET_VECTOR_ELT(result, 0, Rf_ScalarReal(value));
    SET_VECTOR_ELT(result, 1, gradient);
    SET_STRING_ELT(labels, 0, Rf_mkChar("value")); SET_STRING_ELT(labels, 1, Rf_mkChar("gradient"));
    Rf_setAttrib(result, R_NamesSymbol, labels);
    UNPROTECT(protections); return result;
}
SEXP rkgp_basis(SEXP data) {
/* BASIS_BINDINGS */
    uint64_t n = 0;
/* BASIS_QUERY */
    if (n > (uint64_t)R_XLEN_T_MAX || n > SIZE_MAX / sizeof(double))
        Rf_error("basis length exceeds R allocation limits");
    SEXP result = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n));
    uint64_t filled = n;
/* BASIS_FILL */
    if (filled != n) Rf_error("basis length changed between query and fill");
    UNPROTECT(1); return result;
}
static const R_CallMethodDef methods[] = {
    {"rkgp_evaluate", (DL_FUNC)&rkgp_evaluate, 4},
    {"rkgp_basis", (DL_FUNC)&rkgp_basis, 1},
    {NULL, NULL, 0}
};
void attribute_visible R_init_rkgpeval(DllInfo *dll) {
    R_registerRoutines(dll, NULL, methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
}
'''
body=body.replace('/* MODEL_STRUCT */','typedef struct {\n'+'\n'.join(members)+'\n} model_args;').replace('/* MODEL_BINDINGS */','\n'.join(bindings))
primal=[];grad=[]
for j,mode in enumerate(['original','full','staged']):
 extra=['bp','bn'] if mode=='staged' else []
 cond='if' if j==0 else 'else if' if j==1 else 'else'
 lead=f'    {cond} (selected == {j})' if j<2 else '    else'
 primal.append(lead+' status = gp_'+mode+'('+', '.join(call+extra+['&value'])+');')
 grad.append(lead+' gp_'+mode+'_gradient('+', '.join(call+extra+['REAL(gradient)'])+');')
body=body.replace('/* PRIMAL_DISPATCH */','\n'.join(primal)).replace('/* GRADIENT_DISPATCH */','\n'.join(grad))
bbind=[]
for name in basis_names:
 read={'Float64':'real_scalar','Int64':'i64_scalar','Bool':'bool_scalar'}[types[name]]
 bbind.append(f'    {raw[types[name]]} {name} = read_{read}(field(data, "{name}"), "{name}");')
body=body.replace('/* BASIS_BINDINGS */','\n'.join(bbind)).replace('/* BASIS_QUERY */','    check_status(gp_basis('+', '.join(basis_names+['NULL','0','&n'])+'));').replace('/* BASIS_FILL */','    check_status(gp_basis('+', '.join(basis_names+['REAL(result)','n','&filled'])+'));')
(p/'src/bridge.c').write_text(body)
(p/'R/evaluate.R').write_text('''gp_evaluate <- function(q, data, mode = c("original", "full", "staged"), basis = NULL) {
    .Call(C_rkgp_evaluate, q, data, match.arg(mode), basis)
}

gp_basis <- function(data) {
    .Call(C_rkgp_basis, data)
}
''')
(p/'NAMESPACE').write_text('useDynLib(rkgpeval, .registration = TRUE, .fixes = "C_")\nexport(gp_evaluate)\nexport(gp_basis)\n')
(p/'DESCRIPTION').write_text('''Package: rkgpeval
Type: Package
Title: Precompiled ReactiveKernels Gaussian Process Model Evaluator
Version: 0.0.1
Authors@R: person("Package", "Maintainer", role = c("aut", "cre"), email = "maintainer@example.org")
Description: A developer evaluator for an EpiNow2-derived ReactiveKernels
    model, with Gaussian process basis preparation, density evaluation and
    gradients with respect to the parameter vector. The generated C source
    is assembled before installation. Only ordinary C compilation is needed
    for a source installation; binary installation runs no model generator.
    Numerical acceptance covers the Poisson path with only the parameter
    vector active. This package provides no inference or sampling functions.
License: MIT + file LICENSE
Encoding: UTF-8
NeedsCompilation: yes
Depends: R (>= 4.3.0)
SystemRequirements: USE_C17
''')
(p/'LICENSE').write_text('YEAR: 2026\nCOPYRIGHT HOLDER: ReactiveKernels contributors\n')
old=root.parent/'r-package-smoke/epinow2-rk-package/inst'
for name in ['Apache-2.0-LICENSE.txt','EpiNow2-MIT-LICENSE.txt']:shutil.copy2(old/name,p/'inst/licenses'/name)
for src,name in [(accepted/'primary.jl','primary.jl'),(accepted/'schema.json','schema.json'),(accepted/'emitted/enzyme-wrapper.cpp','enzyme-wrapper.cpp'),(long/'receipt.json','accepted-c-receipt.json')]:shutil.copy2(src,p/'inst/provenance'/name)
for name in ['gp_original.cpp','gp_full.cpp','gp_staged.cpp','gp_basis.cpp']:shutil.copy2(accepted/'emitted'/name,p/'inst/provenance'/name)
prov={'kernel_sha256':sha(p/'src/kernel.c'),'model_sha256':sha(accepted/'primary.jl'),'numeric_emitter_commit':'cec2f75896841d9ef62f6d68096d7b94f5884537','libEnzyme_commit':'952fea4f5fd736bd1093cd3781d4f393fc1012b6','LLVM_CBE_binary_sha256':'9e51b23edd7f9f0745cff6e48dced376d07073abc9fbb990cf0d8fbfdad54551','optimized_IR_sha256':'4ba130b420fa7a928b7bbadcfcfe69dd35777c7742314563da3fd2c511ba5ada','model_scope':'Current graph8277d46c, original/full/staged query cuts. Acceptance Poisson and q-active; other paths are not newly prohibited by this binding and are not numerically accepted here. No fits/chains.','packaging':'kernel.c and rmath_bridge.c copied byte-for-byte; no generator executables or build-time generator dependencies. Raw C ABI uses void pointers, uint64 integers, unsigned-char Booleans.','basis_have':basis_names,'files':{str(x.relative_to(p)):sha(x) for x in p.rglob('*') if x.is_file()}}
(p/'inst/provenance/package-inputs.json').write_text(json.dumps(prov,indent=2)+'\n')
(p/'inst/NOTICE').write_text('''Developer evaluator; maintainer metadata is a placeholder for this isolated package.
The current graph is derived from EpiNow2 main5f089a4d (MIT, EpiForecasts).
The growth-rate Newton iteration follows R_to_r.hpp and CDCgov/Rt-without-renewal
code under Apache2.0; license texts are in licenses/.
ReactiveKernels generated the primal C++; ordinary Enzyme static activity
created q gradients; LLVM-CBE exported the unchanged C source before packaging.
The Rmath binding is unchanged. No handwritten model derivative is included.
Poisson/q-active kernels have numerical acceptance. NB2 gradients of this
current artifact remain unaccepted; no new observation-family policy is added.
This package is an evaluator, not a released EpiNow2 backend or CRAN submission.
''')
# Keep a review-oriented schema map outside the package.
(root/'interface.json').write_text(json.dumps({'package':str(p),'exports':['gp_evaluate(q,data,mode,basis=NULL)','gp_basis(data)'],'schema':schema,'basis_have':basis_names,'status':'SCAFFOLD PREPARED; root boundary review required before builds','checks':'Only R storage/scalar arity/Int64 Bool representation/access safety. No family rejection, finite Float64 guard, or exact basis-size policy.'},indent=2)+'\n')
print('Prepared',p,'kernel',sha(p/'src/kernel.c'))
