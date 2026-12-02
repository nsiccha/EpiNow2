#include <Rcpp.h>

extern "C" {
SEXP epinow2_rk_evaluate_bridge(SEXP, SEXP, SEXP, SEXP);
SEXP epinow2_rk_basis_bridge(SEXP);
SEXP epinow2_rk_trajectories_bridge(SEXP, SEXP);
}

// Registration is generated together with the Stan modules by rstantools.
// [[Rcpp::export(name = ".rk_evaluate")]]
SEXP epinow2_rk_evaluate(SEXP q, SEXP data, SEXP mode, SEXP basis) {
    return epinow2_rk_evaluate_bridge(q, data, mode, basis);
}

// [[Rcpp::export(name = ".rk_basis")]]
SEXP epinow2_rk_basis(SEXP data) {
    return epinow2_rk_basis_bridge(data);
}

// [[Rcpp::export(name = ".rk_trajectories")]]
SEXP epinow2_rk_trajectories(SEXP q, SEXP data) {
    return epinow2_rk_trajectories_bridge(q, data);
}
