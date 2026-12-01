/* R-owned marshalling only. Numerical work stays in generated C/C++ sources. */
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
#include "trajectory_abi.h"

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
static int64_t read_signed_i64_scalar(SEXP x, const char *name) {
    numeric(x, name);
    if (XLENGTH(x) != 1) Rf_error("'%s' must have length one", name);
    return i64_element(x, 0, name);
}
static uint64_t read_i64_scalar(SEXP x, const char *name) {
    /* Signed-to-unsigned conversion preserves the CBE integer bit pattern. */
    return (uint64_t)read_signed_i64_scalar(x, name);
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

typedef struct {
    double *q;
    uint64_t q_n;
    int64_t *cases;
    uint64_t cases_n;
    int64_t *case_times;
    uint64_t case_times_n;
    double *generation_pmf;
    uint64_t generation_pmf_n;
    uint64_t n_time;
    uint64_t seeding_time;
    double rt_meanlog;
    double rt_sdlog;
    double initial_sd;
    uint64_t initial_window;
    double growth_tolerance;
    uint64_t growth_max_steps;
    double obs_weight;
    uint64_t bp_n;
    int64_t *breakpoints;
    uint64_t breakpoints_n;
    uint64_t n_centre;
    double *reporting_pmf;
    uint64_t reporting_pmf_n;
    double bp_prior_sd;
    unsigned char gp_on;
    uint64_t gp_M;
    double gp_L;
    unsigned char gp_future_fixed;
    uint64_t gp_fixed_from;
    double alpha_prior_mean;
    double alpha_prior_sd;
    double rho_prior_meanlog;
    double rho_prior_sdlog;
    unsigned char gp_stationary;
    double rho_lower;
    double rho_upper;
    uint64_t observation_family;
    double reporting_overdispersion;
    unsigned char gp_squared_exponential;
    double *params_lower;
    uint64_t params_lower_n;
    double *params_upper;
    uint64_t params_upper_n;
    int64_t *prior_dist;
    uint64_t prior_dist_n;
    double *prior_dist_params;
    uint64_t prior_dist_params_n;
    uint64_t overdispersion_index;
    uint64_t week_effect;
    int64_t *day_of_week;
    uint64_t day_of_week_n;
    unsigned char obs_scale;
    double fraction_observed;
    uint64_t fraction_index;
} model_args;
static model_args read_model(SEXP q, SEXP data, int *protections) {
    model_args a;
    a.q = read_real_vector(q, "q", &a.q_n, protections);
    a.cases = read_i64_vector(field(data, "cases"), "cases", &a.cases_n, protections);
    a.case_times = read_i64_vector(field(data, "case_times"), "case_times", &a.case_times_n, protections);
    a.generation_pmf = read_real_vector(field(data, "generation_pmf"), "generation_pmf", &a.generation_pmf_n, protections);
    a.n_time = read_i64_scalar(field(data, "n_time"), "n_time");
    a.seeding_time = read_i64_scalar(field(data, "seeding_time"), "seeding_time");
    a.rt_meanlog = read_real_scalar(field(data, "rt_meanlog"), "rt_meanlog");
    a.rt_sdlog = read_real_scalar(field(data, "rt_sdlog"), "rt_sdlog");
    a.initial_sd = read_real_scalar(field(data, "initial_sd"), "initial_sd");
    a.initial_window = read_i64_scalar(field(data, "initial_window"), "initial_window");
    a.growth_tolerance = read_real_scalar(field(data, "growth_tolerance"), "growth_tolerance");
    a.growth_max_steps = read_i64_scalar(field(data, "growth_max_steps"), "growth_max_steps");
    a.obs_weight = read_real_scalar(field(data, "obs_weight"), "obs_weight");
    a.bp_n = read_i64_scalar(field(data, "bp_n"), "bp_n");
    a.breakpoints = read_i64_vector(field(data, "breakpoints"), "breakpoints", &a.breakpoints_n, protections);
    a.n_centre = read_i64_scalar(field(data, "n_centre"), "n_centre");
    a.reporting_pmf = read_real_vector(field(data, "reporting_pmf"), "reporting_pmf", &a.reporting_pmf_n, protections);
    a.bp_prior_sd = read_real_scalar(field(data, "bp_prior_sd"), "bp_prior_sd");
    a.gp_on = read_bool_scalar(field(data, "gp_on"), "gp_on");
    a.gp_M = read_i64_scalar(field(data, "gp_M"), "gp_M");
    a.gp_L = read_real_scalar(field(data, "gp_L"), "gp_L");
    a.gp_future_fixed = read_bool_scalar(field(data, "gp_future_fixed"), "gp_future_fixed");
    a.gp_fixed_from = read_i64_scalar(field(data, "gp_fixed_from"), "gp_fixed_from");
    a.alpha_prior_mean = read_real_scalar(field(data, "alpha_prior_mean"), "alpha_prior_mean");
    a.alpha_prior_sd = read_real_scalar(field(data, "alpha_prior_sd"), "alpha_prior_sd");
    a.rho_prior_meanlog = read_real_scalar(field(data, "rho_prior_meanlog"), "rho_prior_meanlog");
    a.rho_prior_sdlog = read_real_scalar(field(data, "rho_prior_sdlog"), "rho_prior_sdlog");
    a.gp_stationary = read_bool_scalar(field(data, "gp_stationary"), "gp_stationary");
    a.rho_lower = read_real_scalar(field(data, "rho_lower"), "rho_lower");
    a.rho_upper = read_real_scalar(field(data, "rho_upper"), "rho_upper");
    a.observation_family = read_i64_scalar(field(data, "observation_family"), "observation_family");
    a.reporting_overdispersion = read_real_scalar(field(data, "reporting_overdispersion"), "reporting_overdispersion");
    a.gp_squared_exponential = read_bool_scalar(field(data, "gp_squared_exponential"), "gp_squared_exponential");
    a.params_lower = read_real_vector(field(data, "params_lower"), "params_lower", &a.params_lower_n, protections);
    a.params_upper = read_real_vector(field(data, "params_upper"), "params_upper", &a.params_upper_n, protections);
    a.prior_dist = read_i64_vector(field(data, "prior_dist"), "prior_dist", &a.prior_dist_n, protections);
    a.prior_dist_params = read_real_vector(field(data, "prior_dist_params"), "prior_dist_params", &a.prior_dist_params_n, protections);
    a.overdispersion_index = read_i64_scalar(field(data, "overdispersion_index"), "overdispersion_index");
    a.week_effect = read_i64_scalar(field(data, "week_effect"), "week_effect");
    a.day_of_week = read_i64_vector(field(data, "day_of_week"), "day_of_week", &a.day_of_week_n, protections);
    a.obs_scale = read_bool_scalar(field(data, "obs_scale"), "obs_scale");
    a.fraction_observed = read_real_scalar(field(data, "fraction_observed"), "fraction_observed");
    a.fraction_index = read_i64_scalar(field(data, "fraction_index"), "fraction_index");
    return a;
}

SEXP rkgp_evaluate(SEXP q, SEXP data, SEXP mode, SEXP basis) {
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
    if (!staged) status = gp_full(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.generation_pmf, a.generation_pmf_n, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.reporting_pmf, a.reporting_pmf_n, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.gp_squared_exponential, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, &value);
    else status = gp_staged(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.generation_pmf, a.generation_pmf_n, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.reporting_pmf, a.reporting_pmf_n, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.gp_squared_exponential, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, bp, bn, &value);
    /* Raw gradient has no status ABI; propagate the primal's error first. */
    check_status(status);
    SEXP gradient = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)a.q_n)); ++protections;
    if (!staged) gp_full_gradient(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.generation_pmf, a.generation_pmf_n, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.reporting_pmf, a.reporting_pmf_n, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.gp_squared_exponential, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, REAL(gradient));
    else gp_staged_gradient(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.generation_pmf, a.generation_pmf_n, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.reporting_pmf, a.reporting_pmf_n, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.gp_squared_exponential, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, bp, bn, REAL(gradient));
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 2)); ++protections;
    SEXP labels = PROTECT(Rf_allocVector(STRSXP, 2)); ++protections;
    SET_VECTOR_ELT(result, 0, Rf_ScalarReal(value));
    SET_VECTOR_ELT(result, 1, gradient);
    SET_STRING_ELT(labels, 0, Rf_mkChar("value")); SET_STRING_ELT(labels, 1, Rf_mkChar("gradient"));
    Rf_setAttrib(result, R_NamesSymbol, labels);
    UNPROTECT(protections); return result;
}
SEXP rkgp_basis(SEXP data) {
    unsigned char gp_on = read_bool_scalar(field(data, "gp_on"), "gp_on");
    uint64_t gp_M = read_i64_scalar(field(data, "gp_M"), "gp_M");
    double gp_L = read_real_scalar(field(data, "gp_L"), "gp_L");
    uint64_t n_time = read_i64_scalar(field(data, "n_time"), "n_time");
    uint64_t n_centre = read_i64_scalar(field(data, "n_centre"), "n_centre");
    unsigned char gp_stationary = read_bool_scalar(field(data, "gp_stationary"), "gp_stationary");
    unsigned char gp_future_fixed = read_bool_scalar(field(data, "gp_future_fixed"), "gp_future_fixed");
    uint64_t gp_fixed_from = read_i64_scalar(field(data, "gp_fixed_from"), "gp_fixed_from");
    uint64_t n = 0;
    check_status(gp_basis(gp_on, gp_M, gp_L, n_time, n_centre, gp_stationary, gp_future_fixed, gp_fixed_from, NULL, 0, &n));
    if (n > (uint64_t)R_XLEN_T_MAX || n > SIZE_MAX / sizeof(double))
        Rf_error("basis length exceeds R allocation limits");
    SEXP result = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n));
    uint64_t filled = n;
    check_status(gp_basis(gp_on, gp_M, gp_L, n_time, n_centre, gp_stationary, gp_future_fixed, gp_fixed_from, REAL(result), n, &filled));
    if (filled != n) Rf_error("basis length changed between query and fill");
    UNPROTECT(1); return result;
}
/* Trajectory HAVE marshalling; no likelihood/prior-only inputs are read. */
static const double *read_trajectory_real_vector(SEXP x, const char *name,
        int64_t *n, int *protections) {
    uint64_t size;
    double *value = read_real_vector(x, name, &size, protections);
    /* vector_length has already established size <= INT64_MAX. */
    *n = (int64_t)size;
    return value;
}
static const int64_t *read_trajectory_i64_vector(SEXP x, const char *name,
        int64_t *n, int *protections) {
    uint64_t size;
    int64_t *value = read_i64_vector(x, name, &size, protections);
    *n = (int64_t)size;
    return value;
}
typedef struct {
    const double *q;
    int64_t q_n;
    const double *generation_pmf;
    int64_t generation_pmf_n;
    int64_t n_time;
    int64_t seeding_time;
    double growth_tolerance;
    int64_t growth_max_steps;
    int64_t bp_n;
    const int64_t *breakpoints;
    int64_t breakpoints_n;
    int64_t n_centre;
    const double *reporting_pmf;
    int64_t reporting_pmf_n;
    bool gp_on;
    int64_t gp_M;
    double gp_L;
    bool gp_future_fixed;
    int64_t gp_fixed_from;
    bool gp_stationary;
    double rho_lower;
    double rho_upper;
    bool gp_squared_exponential;
    const double *params_lower;
    int64_t params_lower_n;
    const double *params_upper;
    int64_t params_upper_n;
    int64_t week_effect;
    const int64_t *day_of_week;
    int64_t day_of_week_n;
    bool obs_scale;
    double fraction_observed;
    int64_t fraction_index;
} trajectory_args;
static trajectory_args read_trajectory_model(SEXP q, SEXP data, int *protections) {
    trajectory_args a;
    a.q = read_trajectory_real_vector(q, "q", &a.q_n, protections);
    a.generation_pmf = read_trajectory_real_vector(field(data, "generation_pmf"), "generation_pmf", &a.generation_pmf_n, protections);
    a.n_time = read_signed_i64_scalar(field(data, "n_time"), "n_time");
    a.seeding_time = read_signed_i64_scalar(field(data, "seeding_time"), "seeding_time");
    a.growth_tolerance = read_real_scalar(field(data, "growth_tolerance"), "growth_tolerance");
    a.growth_max_steps = read_signed_i64_scalar(field(data, "growth_max_steps"), "growth_max_steps");
    a.bp_n = read_signed_i64_scalar(field(data, "bp_n"), "bp_n");
    a.breakpoints = read_trajectory_i64_vector(field(data, "breakpoints"), "breakpoints", &a.breakpoints_n, protections);
    a.n_centre = read_signed_i64_scalar(field(data, "n_centre"), "n_centre");
    a.reporting_pmf = read_trajectory_real_vector(field(data, "reporting_pmf"), "reporting_pmf", &a.reporting_pmf_n, protections);
    a.gp_on = read_bool_scalar(field(data, "gp_on"), "gp_on");
    a.gp_M = read_signed_i64_scalar(field(data, "gp_M"), "gp_M");
    a.gp_L = read_real_scalar(field(data, "gp_L"), "gp_L");
    a.gp_future_fixed = read_bool_scalar(field(data, "gp_future_fixed"), "gp_future_fixed");
    a.gp_fixed_from = read_signed_i64_scalar(field(data, "gp_fixed_from"), "gp_fixed_from");
    a.gp_stationary = read_bool_scalar(field(data, "gp_stationary"), "gp_stationary");
    a.rho_lower = read_real_scalar(field(data, "rho_lower"), "rho_lower");
    a.rho_upper = read_real_scalar(field(data, "rho_upper"), "rho_upper");
    a.gp_squared_exponential = read_bool_scalar(field(data, "gp_squared_exponential"), "gp_squared_exponential");
    a.params_lower = read_trajectory_real_vector(field(data, "params_lower"), "params_lower", &a.params_lower_n, protections);
    a.params_upper = read_trajectory_real_vector(field(data, "params_upper"), "params_upper", &a.params_upper_n, protections);
    a.week_effect = read_signed_i64_scalar(field(data, "week_effect"), "week_effect");
    a.day_of_week = read_trajectory_i64_vector(field(data, "day_of_week"), "day_of_week", &a.day_of_week_n, protections);
    a.obs_scale = read_bool_scalar(field(data, "obs_scale"), "obs_scale");
    a.fraction_observed = read_real_scalar(field(data, "fraction_observed"), "fraction_observed");
    a.fraction_index = read_signed_i64_scalar(field(data, "fraction_index"), "fraction_index");
    return a;
}
typedef int (*trajectory_function)(const double *q, int64_t q_n, const double *generation_pmf, int64_t generation_pmf_n, int64_t n_time, int64_t seeding_time, double growth_tolerance, int64_t growth_max_steps, int64_t bp_n, const int64_t *breakpoints, int64_t breakpoints_n, int64_t n_centre, const double *reporting_pmf, int64_t reporting_pmf_n, bool gp_on, int64_t gp_M, double gp_L, bool gp_future_fixed, int64_t gp_fixed_from, bool gp_stationary, double rho_lower, double rho_upper, bool gp_squared_exponential, const double *params_lower, int64_t params_lower_n, const double *params_upper, int64_t params_upper_n, int64_t week_effect, const int64_t *day_of_week, int64_t day_of_week_n, bool obs_scale, double fraction_observed, int64_t fraction_index, double *result,
        int64_t capacity, int64_t *length);
SEXP rkgp_trajectories(SEXP q, SEXP data) {
    int protections = 0;
    trajectory_args a = read_trajectory_model(q, data, &protections);
    const trajectory_function functions[] = {
        epinow2_R, epinow2_infections, epinow2_reports
    };
    const char *const labels[] = {"R", "infections", "expected_reports"};
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 3)); ++protections;
    SEXP names = PROTECT(Rf_allocVector(STRSXP, 3)); ++protections;
    for (int j = 0; j < 3; ++j) {
        int64_t n = 0;
        check_status((uint32_t)functions[j](a.q, a.q_n, a.generation_pmf, a.generation_pmf_n, a.n_time, a.seeding_time, a.growth_tolerance, a.growth_max_steps, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.reporting_pmf, a.reporting_pmf_n, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.gp_stationary, a.rho_lower, a.rho_upper, a.gp_squared_exponential, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, NULL, 0, &n));
        if (n < 0 || (uint64_t)n > (uint64_t)R_XLEN_T_MAX ||
                (uint64_t)n > SIZE_MAX / sizeof(double))
            Rf_error("trajectory length exceeds R allocation limits");
        SEXP values = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n)); ++protections;
        int64_t filled = n;
        check_status((uint32_t)functions[j](a.q, a.q_n, a.generation_pmf, a.generation_pmf_n, a.n_time, a.seeding_time, a.growth_tolerance, a.growth_max_steps, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.reporting_pmf, a.reporting_pmf_n, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.gp_stationary, a.rho_lower, a.rho_upper, a.gp_squared_exponential, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, REAL(values), n, &filled));
        if (filled != n) Rf_error("trajectory length changed between query and fill");
        SET_VECTOR_ELT(result, j, values);
        SET_STRING_ELT(names, j, Rf_mkChar(labels[j]));
    }
    Rf_setAttrib(result, R_NamesSymbol, names);
    UNPROTECT(protections);
    return result;
}

static const R_CallMethodDef methods[] = {
    {"rkgp_evaluate", (DL_FUNC)&rkgp_evaluate, 4},
    {"rkgp_basis", (DL_FUNC)&rkgp_basis, 1},
    {"rkgp_trajectories", (DL_FUNC)&rkgp_trajectories, 2},
    {NULL, NULL, 0}
};
void attribute_visible R_init_rkgpeval(DllInfo *dll) {
    R_registerRoutines(dll, NULL, methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
}
