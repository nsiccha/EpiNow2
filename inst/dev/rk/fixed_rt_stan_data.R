# Complete data for upstream EpiNow2 main 5f089a4d estimate_infections.stan.
# Reference harness input only; does not install, compile, or sample anything.
# Main is required: v1.9.0 contains an extra initial-Rt Jacobian term.
primary_fixed_rt_stan_data <- function(fixture) {
  n <- fixture$n_time
  observed <- fixture$n_observed
  stopifnot(
    fixture$initial_window == 7L, fixture$initial_sd == 2,
    fixture$growth_tolerance == 1e-3,
    fixture$growth_max_steps == 100L,
    length(fixture$cases) == length(fixture$case_times),
    all(fixture$case_times %in% seq_len(observed))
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

# Use rstan::unconstrain_pars rather than assuming ordering when evaluating the
# actual full model. Empty parameter blocks still need valid values.
primary_fixed_rt_stan_parameters <- function(q) {
  list(
    params = numeric(), eta = numeric(), R_mean = as.array(exp(q[1])),
    initial_infections = as.array(q[2]),
    bp_sd = numeric(), bp_effects = numeric(),
    delay_params = numeric(), delay_np_est_raw = numeric(),
    day_of_week_simplex = as.array(1)
  )
}

# Compiled reference instructions:
# - Compile the exact upstream model/includes and inst/include/epinow2.hpp,
#   using the package's RStan/rstantools build (three external C++ functions).
# - Build a stanfit initialized with the data above without warmup/sampling, or
#   use BridgeStan with that same model and its C++ helper include flags.
# - RStan log_prob(..., adjust_transform=TRUE) may omit additive constants;
#   compare log-density differences against point 1, plus grad_log_prob.
# - BridgeStan log_density(..., propto=FALSE, jacobian=TRUE) can compare the
#   fixture's full absolute density when its exact upstream build is available.
# - For transformed arrays, use a fixed-parameter generated-quantity draw at
#   the constrained parameter values, then compare R/infections/reports.
# - Upstream R_to_r uses the implicit-root gradient at its finite-tolerance
#   primal. Ordinary AD through Newton steps can differ slightly; record this
#   separately instead of widening all gradient tolerances without evidence.
