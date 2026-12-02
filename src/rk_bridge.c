/* R-owned marshalling only. Numerical work stays in generated C sources. */
#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <string.h>
#include "rk_model_abi.h"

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
    if (status) Rf_error("RK kernel status %u (%s)", (unsigned)status,
        status < sizeof(text) / sizeof(*text) ? text[status] : "unknown");
}

typedef struct {
    double *q;
    uint64_t q_n;
    int64_t *cases;
    uint64_t cases_n;
    int64_t *case_times;
    uint64_t case_times_n;
    double *delay_np_pmf;
    uint64_t delay_np_pmf_n;
    int64_t *delay_np_pmf_groups;
    uint64_t delay_np_pmf_groups_n;
    int64_t *delay_types_groups;
    uint64_t delay_types_groups_n;
    int64_t *delay_types_id;
    uint64_t delay_types_id_n;
    uint64_t delay_id_generation_time;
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
    uint64_t delay_id_reporting;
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
    int64_t *delay_np_est_groups;
    uint64_t delay_np_est_groups_n;
    double *delay_np_est_alpha;
    uint64_t delay_np_est_alpha_n;
    int64_t *delay_np_est_pos;
    uint64_t delay_np_est_pos_n;
    uint64_t delay_id_truncation;
    unsigned char any_accumulate;
    int64_t *accumulate;
    uint64_t accumulate_n;
    int64_t *delay_types_p;
    uint64_t delay_types_p_n;
    int64_t *delay_max;
    uint64_t delay_max_n;
    int64_t *delay_dist;
    uint64_t delay_dist_n;
    double *delay_params_lower;
    uint64_t delay_params_lower_n;
    double *delay_params_mean;
    uint64_t delay_params_mean_n;
    double *delay_params_sd;
    uint64_t delay_params_sd_n;
    int64_t *delay_params_groups;
    uint64_t delay_params_groups_n;
    int64_t *delay_weight;
    uint64_t delay_weight_n;
    uint64_t use_pop;
    double pop;
    uint64_t pop_index;
    double pop_floor;
    uint64_t future_time;
    uint64_t estimate_r;
    uint64_t backcalc_prior;
    double *shifted_cases;
    uint64_t shifted_cases_n;
    uint64_t rt_half_window;
    uint64_t growth_method;
    double *delay_params_sample;
    uint64_t delay_params_sample_n;
    unsigned char alpha_estimated;
    double alpha_value;
    double alpha_lower;
    double alpha_upper;
    uint64_t alpha_prior_dist;
    unsigned char rho_estimated;
    double rho_value;
    uint64_t rho_prior_dist;
    uint64_t rt_prior_dist;
    double rt_prior_lower;
    double rt_prior_upper;
    uint64_t gp_type;
    double nu;
    double w0;
} model_args;
static model_args read_model(SEXP q, SEXP data, int *protections) {
    model_args a;
    a.q = read_real_vector(q, "q", &a.q_n, protections);
    a.cases = read_i64_vector(field(data, "cases"), "cases", &a.cases_n, protections);
    a.case_times = read_i64_vector(field(data, "case_times"), "case_times", &a.case_times_n, protections);
    a.delay_np_pmf = read_real_vector(field(data, "delay_np_pmf"), "delay_np_pmf", &a.delay_np_pmf_n, protections);
    a.delay_np_pmf_groups = read_i64_vector(field(data, "delay_np_pmf_groups"), "delay_np_pmf_groups", &a.delay_np_pmf_groups_n, protections);
    a.delay_types_groups = read_i64_vector(field(data, "delay_types_groups"), "delay_types_groups", &a.delay_types_groups_n, protections);
    a.delay_types_id = read_i64_vector(field(data, "delay_types_id"), "delay_types_id", &a.delay_types_id_n, protections);
    a.delay_id_generation_time = read_i64_scalar(field(data, "delay_id_generation_time"), "delay_id_generation_time");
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
    a.delay_id_reporting = read_i64_scalar(field(data, "delay_id_reporting"), "delay_id_reporting");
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
    a.delay_np_est_groups = read_i64_vector(field(data, "delay_np_est_groups"), "delay_np_est_groups", &a.delay_np_est_groups_n, protections);
    a.delay_np_est_alpha = read_real_vector(field(data, "delay_np_est_alpha"), "delay_np_est_alpha", &a.delay_np_est_alpha_n, protections);
    a.delay_np_est_pos = read_i64_vector(field(data, "delay_np_est_pos"), "delay_np_est_pos", &a.delay_np_est_pos_n, protections);
    a.delay_id_truncation = read_i64_scalar(field(data, "delay_id_truncation"), "delay_id_truncation");
    a.any_accumulate = read_bool_scalar(field(data, "any_accumulate"), "any_accumulate");
    a.accumulate = read_i64_vector(field(data, "accumulate"), "accumulate", &a.accumulate_n, protections);
    a.delay_types_p = read_i64_vector(field(data, "delay_types_p"), "delay_types_p", &a.delay_types_p_n, protections);
    a.delay_max = read_i64_vector(field(data, "delay_max"), "delay_max", &a.delay_max_n, protections);
    a.delay_dist = read_i64_vector(field(data, "delay_dist"), "delay_dist", &a.delay_dist_n, protections);
    a.delay_params_lower = read_real_vector(field(data, "delay_params_lower"), "delay_params_lower", &a.delay_params_lower_n, protections);
    a.delay_params_mean = read_real_vector(field(data, "delay_params_mean"), "delay_params_mean", &a.delay_params_mean_n, protections);
    a.delay_params_sd = read_real_vector(field(data, "delay_params_sd"), "delay_params_sd", &a.delay_params_sd_n, protections);
    a.delay_params_groups = read_i64_vector(field(data, "delay_params_groups"), "delay_params_groups", &a.delay_params_groups_n, protections);
    a.delay_weight = read_i64_vector(field(data, "delay_weight"), "delay_weight", &a.delay_weight_n, protections);
    a.use_pop = read_i64_scalar(field(data, "use_pop"), "use_pop");
    a.pop = read_real_scalar(field(data, "pop"), "pop");
    a.pop_index = read_i64_scalar(field(data, "pop_index"), "pop_index");
    a.pop_floor = read_real_scalar(field(data, "pop_floor"), "pop_floor");
    a.future_time = read_i64_scalar(field(data, "future_time"), "future_time");
    a.estimate_r = read_i64_scalar(field(data, "estimate_r"), "estimate_r");
    a.backcalc_prior = read_i64_scalar(field(data, "backcalc_prior"), "backcalc_prior");
    a.shifted_cases = read_real_vector(field(data, "shifted_cases"), "shifted_cases", &a.shifted_cases_n, protections);
    a.rt_half_window = read_i64_scalar(field(data, "rt_half_window"), "rt_half_window");
    a.growth_method = read_i64_scalar(field(data, "growth_method"), "growth_method");
    a.delay_params_sample = read_real_vector(field(data, "delay_params_sample"), "delay_params_sample", &a.delay_params_sample_n, protections);
    a.alpha_estimated = read_bool_scalar(field(data, "alpha_estimated"), "alpha_estimated");
    a.alpha_value = read_real_scalar(field(data, "alpha_value"), "alpha_value");
    a.alpha_lower = read_real_scalar(field(data, "alpha_lower"), "alpha_lower");
    a.alpha_upper = read_real_scalar(field(data, "alpha_upper"), "alpha_upper");
    a.alpha_prior_dist = read_i64_scalar(field(data, "alpha_prior_dist"), "alpha_prior_dist");
    a.rho_estimated = read_bool_scalar(field(data, "rho_estimated"), "rho_estimated");
    a.rho_value = read_real_scalar(field(data, "rho_value"), "rho_value");
    a.rho_prior_dist = read_i64_scalar(field(data, "rho_prior_dist"), "rho_prior_dist");
    a.rt_prior_dist = read_i64_scalar(field(data, "rt_prior_dist"), "rt_prior_dist");
    a.rt_prior_lower = read_real_scalar(field(data, "rt_prior_lower"), "rt_prior_lower");
    a.rt_prior_upper = read_real_scalar(field(data, "rt_prior_upper"), "rt_prior_upper");
    a.gp_type = read_i64_scalar(field(data, "gp_type"), "gp_type");
    a.nu = read_real_scalar(field(data, "nu"), "nu");
    a.w0 = read_real_scalar(field(data, "w0"), "w0");
    return a;
}

SEXP epinow2_rk_evaluate_bridge(SEXP q, SEXP data, SEXP mode, SEXP basis) {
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
    if (!staged) status = gp_full(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.delay_np_pmf, a.delay_np_pmf_n, a.delay_np_pmf_groups, a.delay_np_pmf_groups_n, a.delay_types_groups, a.delay_types_groups_n, a.delay_types_id, a.delay_types_id_n, a.delay_id_generation_time, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.delay_id_reporting, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, a.delay_np_est_groups, a.delay_np_est_groups_n, a.delay_np_est_alpha, a.delay_np_est_alpha_n, a.delay_np_est_pos, a.delay_np_est_pos_n, a.delay_id_truncation, a.any_accumulate, a.accumulate, a.accumulate_n, a.delay_types_p, a.delay_types_p_n, a.delay_max, a.delay_max_n, a.delay_dist, a.delay_dist_n, a.delay_params_lower, a.delay_params_lower_n, a.delay_params_mean, a.delay_params_mean_n, a.delay_params_sd, a.delay_params_sd_n, a.delay_params_groups, a.delay_params_groups_n, a.delay_weight, a.delay_weight_n, a.use_pop, a.pop, a.pop_index, a.pop_floor, a.future_time, a.estimate_r, a.backcalc_prior, a.shifted_cases, a.shifted_cases_n, a.rt_half_window, a.growth_method, a.delay_params_sample, a.delay_params_sample_n, a.alpha_estimated, a.alpha_value, a.alpha_lower, a.alpha_upper, a.alpha_prior_dist, a.rho_estimated, a.rho_value, a.rho_prior_dist, a.rt_prior_dist, a.rt_prior_lower, a.rt_prior_upper, a.gp_type, a.nu, a.w0, &value);
    else status = gp_staged(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.delay_np_pmf, a.delay_np_pmf_n, a.delay_np_pmf_groups, a.delay_np_pmf_groups_n, a.delay_types_groups, a.delay_types_groups_n, a.delay_types_id, a.delay_types_id_n, a.delay_id_generation_time, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.delay_id_reporting, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, a.delay_np_est_groups, a.delay_np_est_groups_n, a.delay_np_est_alpha, a.delay_np_est_alpha_n, a.delay_np_est_pos, a.delay_np_est_pos_n, a.delay_id_truncation, a.any_accumulate, a.accumulate, a.accumulate_n, a.delay_types_p, a.delay_types_p_n, a.delay_max, a.delay_max_n, a.delay_dist, a.delay_dist_n, a.delay_params_lower, a.delay_params_lower_n, a.delay_params_mean, a.delay_params_mean_n, a.delay_params_sd, a.delay_params_sd_n, a.delay_params_groups, a.delay_params_groups_n, a.delay_weight, a.delay_weight_n, a.use_pop, a.pop, a.pop_index, a.pop_floor, a.future_time, a.estimate_r, a.backcalc_prior, a.shifted_cases, a.shifted_cases_n, a.rt_half_window, a.growth_method, a.delay_params_sample, a.delay_params_sample_n, a.alpha_estimated, a.alpha_value, a.alpha_lower, a.alpha_upper, a.alpha_prior_dist, a.rho_estimated, a.rho_value, a.rho_prior_dist, a.rt_prior_dist, a.rt_prior_lower, a.rt_prior_upper, a.gp_type, a.nu, a.w0, bp, bn, &value);
    /* Raw gradient has no status ABI; propagate the primal's error first. */
    check_status(status);
    SEXP gradient = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)a.q_n)); ++protections;
    if (!staged) gp_full_gradient(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.delay_np_pmf, a.delay_np_pmf_n, a.delay_np_pmf_groups, a.delay_np_pmf_groups_n, a.delay_types_groups, a.delay_types_groups_n, a.delay_types_id, a.delay_types_id_n, a.delay_id_generation_time, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.delay_id_reporting, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, a.delay_np_est_groups, a.delay_np_est_groups_n, a.delay_np_est_alpha, a.delay_np_est_alpha_n, a.delay_np_est_pos, a.delay_np_est_pos_n, a.delay_id_truncation, a.any_accumulate, a.accumulate, a.accumulate_n, a.delay_types_p, a.delay_types_p_n, a.delay_max, a.delay_max_n, a.delay_dist, a.delay_dist_n, a.delay_params_lower, a.delay_params_lower_n, a.delay_params_mean, a.delay_params_mean_n, a.delay_params_sd, a.delay_params_sd_n, a.delay_params_groups, a.delay_params_groups_n, a.delay_weight, a.delay_weight_n, a.use_pop, a.pop, a.pop_index, a.pop_floor, a.future_time, a.estimate_r, a.backcalc_prior, a.shifted_cases, a.shifted_cases_n, a.rt_half_window, a.growth_method, a.delay_params_sample, a.delay_params_sample_n, a.alpha_estimated, a.alpha_value, a.alpha_lower, a.alpha_upper, a.alpha_prior_dist, a.rho_estimated, a.rho_value, a.rho_prior_dist, a.rt_prior_dist, a.rt_prior_lower, a.rt_prior_upper, a.gp_type, a.nu, a.w0, REAL(gradient));
    else gp_staged_gradient(a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.delay_np_pmf, a.delay_np_pmf_n, a.delay_np_pmf_groups, a.delay_np_pmf_groups_n, a.delay_types_groups, a.delay_types_groups_n, a.delay_types_id, a.delay_types_id_n, a.delay_id_generation_time, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.delay_id_reporting, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, a.delay_np_est_groups, a.delay_np_est_groups_n, a.delay_np_est_alpha, a.delay_np_est_alpha_n, a.delay_np_est_pos, a.delay_np_est_pos_n, a.delay_id_truncation, a.any_accumulate, a.accumulate, a.accumulate_n, a.delay_types_p, a.delay_types_p_n, a.delay_max, a.delay_max_n, a.delay_dist, a.delay_dist_n, a.delay_params_lower, a.delay_params_lower_n, a.delay_params_mean, a.delay_params_mean_n, a.delay_params_sd, a.delay_params_sd_n, a.delay_params_groups, a.delay_params_groups_n, a.delay_weight, a.delay_weight_n, a.use_pop, a.pop, a.pop_index, a.pop_floor, a.future_time, a.estimate_r, a.backcalc_prior, a.shifted_cases, a.shifted_cases_n, a.rt_half_window, a.growth_method, a.delay_params_sample, a.delay_params_sample_n, a.alpha_estimated, a.alpha_value, a.alpha_lower, a.alpha_upper, a.alpha_prior_dist, a.rho_estimated, a.rho_value, a.rho_prior_dist, a.rt_prior_dist, a.rt_prior_lower, a.rt_prior_upper, a.gp_type, a.nu, a.w0, bp, bn, REAL(gradient));
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 2)); ++protections;
    SEXP labels = PROTECT(Rf_allocVector(STRSXP, 2)); ++protections;
    SET_VECTOR_ELT(result, 0, Rf_ScalarReal(value));
    SET_VECTOR_ELT(result, 1, gradient);
    SET_STRING_ELT(labels, 0, Rf_mkChar("value")); SET_STRING_ELT(labels, 1, Rf_mkChar("gradient"));
    Rf_setAttrib(result, R_NamesSymbol, labels);
    UNPROTECT(protections); return result;
}
SEXP epinow2_rk_basis_bridge(SEXP data) {
    unsigned char gp_on = read_bool_scalar(field(data, "gp_on"), "gp_on");
    uint64_t gp_M = read_i64_scalar(field(data, "gp_M"), "gp_M");
    double gp_L = read_real_scalar(field(data, "gp_L"), "gp_L");
    uint64_t n_time = read_i64_scalar(field(data, "n_time"), "n_time");
    uint64_t n_centre = read_i64_scalar(field(data, "n_centre"), "n_centre");
    unsigned char gp_stationary = read_bool_scalar(field(data, "gp_stationary"), "gp_stationary");
    unsigned char gp_future_fixed = read_bool_scalar(field(data, "gp_future_fixed"), "gp_future_fixed");
    uint64_t gp_fixed_from = read_i64_scalar(field(data, "gp_fixed_from"), "gp_fixed_from");
    uint64_t estimate_r = read_i64_scalar(field(data, "estimate_r"), "estimate_r");
    uint64_t seeding_time = read_i64_scalar(field(data, "seeding_time"), "seeding_time");
    uint64_t gp_type = read_i64_scalar(field(data, "gp_type"), "gp_type");
    double w0 = read_real_scalar(field(data, "w0"), "w0");
    uint64_t n = 0;
    check_status(gp_basis(gp_on, gp_M, gp_L, n_time, n_centre, gp_stationary, gp_future_fixed, gp_fixed_from, estimate_r, seeding_time, gp_type, w0, NULL, 0, &n));
    if (n > (uint64_t)R_XLEN_T_MAX || n > SIZE_MAX / sizeof(double))
        Rf_error("basis length exceeds R allocation limits");
    SEXP result = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n));
    uint64_t filled = n;
    check_status(gp_basis(gp_on, gp_M, gp_L, n_time, n_centre, gp_stationary, gp_future_fixed, gp_fixed_from, estimate_r, seeding_time, gp_type, w0, REAL(result), n, &filled));
    if (filled != n) Rf_error("basis length changed between query and fill");
    UNPROTECT(1); return result;
}
typedef uint32_t (*trajectory_function)(void *q, uint64_t q_n, void *cases, uint64_t cases_n, void *case_times, uint64_t case_times_n, void *delay_np_pmf, uint64_t delay_np_pmf_n, void *delay_np_pmf_groups, uint64_t delay_np_pmf_groups_n, void *delay_types_groups, uint64_t delay_types_groups_n, void *delay_types_id, uint64_t delay_types_id_n, uint64_t delay_id_generation_time, uint64_t n_time, uint64_t seeding_time, double rt_meanlog, double rt_sdlog, double initial_sd, uint64_t initial_window, double growth_tolerance, uint64_t growth_max_steps, double obs_weight, uint64_t bp_n, void *breakpoints, uint64_t breakpoints_n, uint64_t n_centre, uint64_t delay_id_reporting, double bp_prior_sd, unsigned char gp_on, uint64_t gp_M, double gp_L, unsigned char gp_future_fixed, uint64_t gp_fixed_from, double alpha_prior_mean, double alpha_prior_sd, double rho_prior_meanlog, double rho_prior_sdlog, unsigned char gp_stationary, double rho_lower, double rho_upper, uint64_t observation_family, double reporting_overdispersion, void *params_lower, uint64_t params_lower_n, void *params_upper, uint64_t params_upper_n, void *prior_dist, uint64_t prior_dist_n, void *prior_dist_params, uint64_t prior_dist_params_n, uint64_t overdispersion_index, uint64_t week_effect, void *day_of_week, uint64_t day_of_week_n, unsigned char obs_scale, double fraction_observed, uint64_t fraction_index, void *delay_np_est_groups, uint64_t delay_np_est_groups_n, void *delay_np_est_alpha, uint64_t delay_np_est_alpha_n, void *delay_np_est_pos, uint64_t delay_np_est_pos_n, uint64_t delay_id_truncation, unsigned char any_accumulate, void *accumulate, uint64_t accumulate_n, void *delay_types_p, uint64_t delay_types_p_n, void *delay_max, uint64_t delay_max_n, void *delay_dist, uint64_t delay_dist_n, void *delay_params_lower, uint64_t delay_params_lower_n, void *delay_params_mean, uint64_t delay_params_mean_n, void *delay_params_sd, uint64_t delay_params_sd_n, void *delay_params_groups, uint64_t delay_params_groups_n, void *delay_weight, uint64_t delay_weight_n, uint64_t use_pop, double pop, uint64_t pop_index, double pop_floor, uint64_t future_time, uint64_t estimate_r, uint64_t backcalc_prior, void *shifted_cases, uint64_t shifted_cases_n, uint64_t rt_half_window, uint64_t growth_method, void *delay_params_sample, uint64_t delay_params_sample_n, unsigned char alpha_estimated, double alpha_value, double alpha_lower, double alpha_upper, uint64_t alpha_prior_dist, unsigned char rho_estimated, double rho_value, uint64_t rho_prior_dist, uint64_t rt_prior_dist, double rt_prior_lower, double rt_prior_upper, uint64_t gp_type, double nu, double w0, void *result, uint64_t capacity, void *length);
SEXP epinow2_rk_trajectories_bridge(SEXP q, SEXP data) {
    int protections = 0;
    model_args a = read_model(q, data, &protections);
    const trajectory_function functions[] = {
        epinow2_R, epinow2_infections, epinow2_reports, epinow2_obs_reports, epinow2_R_adj, epinow2_gen_R, epinow2_r
    };
    const char *const labels[] = {
        "R", "infections", "reports", "obs_reports", "R_adj", "gen_R", "r"
    };
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 7));
    ++protections;
    SEXP names = PROTECT(Rf_allocVector(STRSXP, 7));
    ++protections;
    for (int j = 0; j < 7; ++j) {
        uint64_t n = 0;
        check_status(functions[j](a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.delay_np_pmf, a.delay_np_pmf_n, a.delay_np_pmf_groups, a.delay_np_pmf_groups_n, a.delay_types_groups, a.delay_types_groups_n, a.delay_types_id, a.delay_types_id_n, a.delay_id_generation_time, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.delay_id_reporting, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, a.delay_np_est_groups, a.delay_np_est_groups_n, a.delay_np_est_alpha, a.delay_np_est_alpha_n, a.delay_np_est_pos, a.delay_np_est_pos_n, a.delay_id_truncation, a.any_accumulate, a.accumulate, a.accumulate_n, a.delay_types_p, a.delay_types_p_n, a.delay_max, a.delay_max_n, a.delay_dist, a.delay_dist_n, a.delay_params_lower, a.delay_params_lower_n, a.delay_params_mean, a.delay_params_mean_n, a.delay_params_sd, a.delay_params_sd_n, a.delay_params_groups, a.delay_params_groups_n, a.delay_weight, a.delay_weight_n, a.use_pop, a.pop, a.pop_index, a.pop_floor, a.future_time, a.estimate_r, a.backcalc_prior, a.shifted_cases, a.shifted_cases_n, a.rt_half_window, a.growth_method, a.delay_params_sample, a.delay_params_sample_n, a.alpha_estimated, a.alpha_value, a.alpha_lower, a.alpha_upper, a.alpha_prior_dist, a.rho_estimated, a.rho_value, a.rho_prior_dist, a.rt_prior_dist, a.rt_prior_lower, a.rt_prior_upper, a.gp_type, a.nu, a.w0, NULL, 0, &n));
        if (n > (uint64_t)R_XLEN_T_MAX || n > SIZE_MAX / sizeof(double))
            Rf_error("trajectory length exceeds R allocation limits");
        SEXP values = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n));
        ++protections;
        uint64_t filled = n;
        check_status(functions[j](a.q, a.q_n, a.cases, a.cases_n, a.case_times, a.case_times_n, a.delay_np_pmf, a.delay_np_pmf_n, a.delay_np_pmf_groups, a.delay_np_pmf_groups_n, a.delay_types_groups, a.delay_types_groups_n, a.delay_types_id, a.delay_types_id_n, a.delay_id_generation_time, a.n_time, a.seeding_time, a.rt_meanlog, a.rt_sdlog, a.initial_sd, a.initial_window, a.growth_tolerance, a.growth_max_steps, a.obs_weight, a.bp_n, a.breakpoints, a.breakpoints_n, a.n_centre, a.delay_id_reporting, a.bp_prior_sd, a.gp_on, a.gp_M, a.gp_L, a.gp_future_fixed, a.gp_fixed_from, a.alpha_prior_mean, a.alpha_prior_sd, a.rho_prior_meanlog, a.rho_prior_sdlog, a.gp_stationary, a.rho_lower, a.rho_upper, a.observation_family, a.reporting_overdispersion, a.params_lower, a.params_lower_n, a.params_upper, a.params_upper_n, a.prior_dist, a.prior_dist_n, a.prior_dist_params, a.prior_dist_params_n, a.overdispersion_index, a.week_effect, a.day_of_week, a.day_of_week_n, a.obs_scale, a.fraction_observed, a.fraction_index, a.delay_np_est_groups, a.delay_np_est_groups_n, a.delay_np_est_alpha, a.delay_np_est_alpha_n, a.delay_np_est_pos, a.delay_np_est_pos_n, a.delay_id_truncation, a.any_accumulate, a.accumulate, a.accumulate_n, a.delay_types_p, a.delay_types_p_n, a.delay_max, a.delay_max_n, a.delay_dist, a.delay_dist_n, a.delay_params_lower, a.delay_params_lower_n, a.delay_params_mean, a.delay_params_mean_n, a.delay_params_sd, a.delay_params_sd_n, a.delay_params_groups, a.delay_params_groups_n, a.delay_weight, a.delay_weight_n, a.use_pop, a.pop, a.pop_index, a.pop_floor, a.future_time, a.estimate_r, a.backcalc_prior, a.shifted_cases, a.shifted_cases_n, a.rt_half_window, a.growth_method, a.delay_params_sample, a.delay_params_sample_n, a.alpha_estimated, a.alpha_value, a.alpha_lower, a.alpha_upper, a.alpha_prior_dist, a.rho_estimated, a.rho_value, a.rho_prior_dist, a.rt_prior_dist, a.rt_prior_lower, a.rt_prior_upper, a.gp_type, a.nu, a.w0, REAL(values), n, &filled));
        if (filled != n)
            Rf_error("trajectory length changed between query and fill");
        SET_VECTOR_ELT(result, j, values);
        SET_STRING_ELT(names, j, Rf_mkChar(labels[j]));
    }
    Rf_setAttrib(result, R_NamesSymbol, names);
    UNPROTECT(protections);
    return result;
}
