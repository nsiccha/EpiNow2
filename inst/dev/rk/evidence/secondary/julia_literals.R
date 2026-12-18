# Julia literals of the RK programs' data, typed by name: the field lists of
# both programs (rkppl_points.py for the infections model's), so that a
# points writer gives every datum the type its binding reads.
int_vectors <- c(
  "cases", "case_times", "delay_np_pmf_groups", "delay_types_groups",
  "delay_types_id", "breakpoints", "day_of_week", "delay_np_est_groups",
  "delay_np_est_pos", "accumulate", "delay_types_p", "delay_max",
  "delay_dist", "delay_params_groups", "delay_weight", "delay_shift",
  "delay_prior_log", "prior_dist", "obs", "snapshots", "obs_dist"
)
float_vectors <- c(
  "delay_np_pmf", "delay_np_est_alpha", "delay_params_lower",
  "delay_params_mean", "delay_params_sd", "delay_prior_corr",
  "params_lower", "params_upper", "prior_dist_params", "primary",
  "shifted_cases", "delay_params_sample"
)
ints <- c(
  "week_effect", "delay_id_reporting", "delay_id_truncation", "n_time",
  "predict", "observation_family", "param_id_dispersion", "param_id_fraction",
  "delay_id_generation_time", "seeding_time", "initial_window",
  "growth_max_steps", "bp_n", "n_centre", "gp_M", "gp_fixed_from", "use_pop",
  "future_time", "estimate_r", "backcalc_prior", "rt_half_window",
  "growth_method", "gp_type", "param_id_alpha", "param_id_rho",
  "param_id_pop", "rt_prior_dist", "param_id_sigma"
)
floats <- c(
  "obs_weight", "reporting_overdispersion", "fraction_observed",
  "initial_sd", "growth_tolerance", "bp_prior_sd", "gp_L", "rt_meanlog",
  "rt_sdlog", "rt_prior_lower", "rt_prior_upper", "nu", "w0", "alpha_value",
  "rho_value", "pop", "pop_floor", "sigma"
)
bools <- c(
  "obs_scale", "any_accumulate", "cumulative", "historic",
  "primary_hist_additive", "current", "primary_current_additive", "gp_on",
  "gp_future_fixed", "gp_stationary", "initial_as_scale"
)

float_text <- function(x) {
  vapply(as.numeric(x), function(v) {
    if (is.nan(v)) return("NaN")
    if (is.infinite(v)) return(if (v > 0) "Inf" else "-Inf")
    text <- sprintf("%.17g", v)
    if (grepl("^-?[0-9]+$", text)) paste0(text, ".0") else text
  }, character(1))
}
int_text <- function(x) {
  stopifnot(all(as.numeric(x) == round(as.numeric(x))))
  sprintf("%d", as.integer(x))
}
field <- function(name, value) {
  text <- if (name %in% int_vectors) {
    paste0("Int64[", paste(int_text(value), collapse = ", "), "]")
  } else if (name %in% float_vectors) {
    paste0("Float64[", paste(float_text(value), collapse = ", "), "]")
  } else if (name %in% ints) {
    stopifnot(length(value) == 1L)
    int_text(value)
  } else if (name %in% floats) {
    stopifnot(length(value) == 1L)
    float_text(value)
  } else if (name %in% bools) {
    stopifnot(length(value) == 1L)
    if (as.logical(value)) "true" else "false"
  } else {
    stop("no Julia type for ", name)
  }
  paste0(name, " = ", text)
}
floats_text <- function(x) {
  paste0("Float64[", paste(float_text(x), collapse = ", "), "]")
}
