#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include "model_api.h"

static SEXP C_evaluate_model(SEXP theta, SEXP data) {
    if (TYPEOF(theta) != REALSXP || TYPEOF(data) != REALSXP) {
        Rf_error("native inputs must be double vectors");
    }
    const R_xlen_t ntheta = XLENGTH(theta);
    const R_xlen_t ndata = XLENGTH(data);
    /* R's vector lengths fit in the signed 64-bit model boundary. */
    SEXP gradient = PROTECT(Rf_allocVector(REALSXP, ntheta));
    for (R_xlen_t i = 0; i < ntheta; ++i) REAL(gradient)[i] = 0.0;
    R_CheckUserInterrupt();
    const double value = smoke_log_density(REAL(theta), (int64_t)ntheta,
                                          REAL(data), (int64_t)ndata);
    if (value == R_NegInf) {
        for (R_xlen_t i = 0; i < ntheta; ++i) REAL(gradient)[i] = NA_REAL;
    } else {
        if (!R_FINITE(value)) {
            Rf_error("model returned a non-finite log density");
        }
        smoke_log_density_gradient(REAL(theta), (int64_t)ntheta,
                                   REAL(data), (int64_t)ndata, REAL(gradient));
    }
    R_CheckUserInterrupt();
    SEXP scalar = PROTECT(Rf_ScalarReal(value));
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 2));
    SEXP names = PROTECT(Rf_allocVector(STRSXP, 2));
    SET_VECTOR_ELT(result, 0, scalar);
    SET_VECTOR_ELT(result, 1, gradient);
    SET_STRING_ELT(names, 0, Rf_mkChar("value"));
    SET_STRING_ELT(names, 1, Rf_mkChar("gradient"));
    Rf_setAttrib(result, R_NamesSymbol, names);
    UNPROTECT(4);
    return result;
}

static const R_CallMethodDef call_methods[] = {
    {"C_evaluate_model", (DL_FUNC) &C_evaluate_model, 2},
    {NULL, NULL, 0}
};

void attribute_visible R_init_rkcranbridge(DllInfo *dll) {
    R_registerRoutines(dll, NULL, call_methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
}
