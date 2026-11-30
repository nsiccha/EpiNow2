# Complete data for upstream EpiNow2 main 5f089a4d estimate_infections.stan.
# Reference harness input only; does not install, compile, or sample anything.
# Main is required: v1.9.0 contains an extra initial-Rt Jacobian term.
.base_rt_delay_stan_data <- function(fixture) {
  n <- fixture$n_time
  observed <- fixture$n_observed
  stopifnot(
    fixture$initial_window == 7L, fixture$initial_sd == 2,
    fixture$growth_tolerance == 1e-3,
    fixture$growth_max_steps == 100L
  )
  list(
    t = fixture$seeding_time + n, lt = length(fixture$cases), it = n,
    seeding_time = fixture$seeding_time, horizon = n - observed,
    future_time = observed, cases = as.integer(fixture$cases),
    case_times = as.integer(fixture$case_times), imputed_times = seq_len(n),
    any_accumulate = 0L, accumulate = rep(0L, n),
    delay_n = 1L, delay_n_p = 0L, delay_n_np = 1L,
    delay_max = integer(), delay_dist = integer(),
    delay_np_pmf_length = length(fixture$generation_pmf),
    delay_np_pmf = fixture$generation_pmf,
    delay_np_pmf_groups = c(1L, length(fixture$generation_pmf) + 1L),
    delay_n_np_est = 0L, delay_np_est_length = 0L,
    delay_np_est_groups = as.array(1L), delay_np_est_alpha = numeric(),
    delay_np_est_pos = integer(), delay_np_est_which = integer(),
    delay_params_length = 0L, delay_params_lower = numeric(),
    delay_params_mean = numeric(), delay_params_sd = numeric(),
    delay_params_groups = as.array(1L), delay_weight = integer(),
    delay_types = 1L, delay_types_p = as.array(0L),
    delay_types_id = as.array(1L),
    delay_types_groups = c(1L, 2L),
    L = 1, M = 1L, gp_type = 0L, nu = 1.5, w0 = 1,
    stationary = 1L, fixed = 1L, estimate_r = 1L,
    bp_n = 0L, breakpoints = rep(1L, n), future_fixed = 0L,
    fixed_from = observed, use_pop = 0L, pop_floor = 1e-5,
    delay_id_generation_time = 1L, growth_method = 0L,
    backcalc_prior = 0L, rt_half_window = 0L, shifted_cases = numeric(),
    day_of_week = rep(1L, n), model_type = 0L, week_effect = 1L,
    obs_scale = 0L, obs_weight = fixture$obs_weight,
    likelihood = 1L, return_likelihood = 1L,
    delay_id_truncation = 0L, delay_id_reporting = 0L,
    n_params_variable = 0L, n_params_fixed = 0L,
    params_lower = numeric(), params_upper = numeric(),
    params_fixed_lookup = integer(), params_variable_lookup = integer(),
    params_value = numeric(), prior_dist = integer(),
    prior_dist_params_length = 0L, prior_dist_params = numeric(),
    param_id_alpha = 0L, param_id_rho = 0L, param_id_R0 = 1L,
    param_id_fraction_observed = 0L,
    param_id_reporting_overdispersion = 0L, param_id_pop = 0L,
    n_init_priors = 1L, init_param_ids = as.array(1L),
    init_dists = as.array(0L), init_lower = as.array(0),
    init_upper = as.array(Inf), init_dist_params_length = 2L,
    init_dist_params = c(fixture$rt_meanlog, fixture$rt_sdlog)
  )
}


primary_rt_delay_stan_data <- function(d) {
  stopifnot(d$bp_prior_sd == 0.1)
  d$n_observed <- d$n_centre
  s <- .base_rt_delay_stan_data(d)
  s$cases <- as.array(as.integer(d$cases))
  s$case_times <- as.array(as.integer(d$case_times))
  s$imputed_times <- as.array(seq_len(d$n_time))
  s$accumulate <- as.array(rep(0L,d$n_time))
  s$day_of_week <- as.array(rep(1L,d$n_time))
  s$bp_n <- as.integer(d$bp_n)
  s$breakpoints <- as.array(as.integer(d$breakpoints))
  if(length(d$reporting_pmf)) {
    s$delay_n <- 2L; s$delay_n_np <- 2L; s$delay_types <- 2L
    s$delay_np_pmf <- c(d$generation_pmf,d$reporting_pmf)
    s$delay_np_pmf_length <- length(s$delay_np_pmf)
    s$delay_np_pmf_groups <- c(1L,length(d$generation_pmf)+1L,length(s$delay_np_pmf)+1L)
    s$delay_types_p <- c(0L,0L); s$delay_types_id <- c(1L,2L)
    s$delay_types_groups <- c(1L,2L,3L); s$delay_id_reporting <- 2L
  }
  s
}
primary_rt_delay_stan_parameters <- function(q,d) {
  list(params=numeric(), eta=numeric(), R_mean=as.array(exp(q[1])),
       initial_infections=as.array(q[2]),
       bp_sd=as.array(if(d$bp_n)exp(q[3]) else numeric()),
       bp_effects=as.array(if(d$bp_n)q[3+seq_len(d$bp_n)] else numeric()),
       delay_params=numeric(),delay_np_est_raw=numeric(),day_of_week_simplex=as.array(1))
}
# Only data/parameter construction. No sampling or chains; use direct log_prob/
# grad_log_prob on the existing compiled reference via its parameter-unconstraining API.
