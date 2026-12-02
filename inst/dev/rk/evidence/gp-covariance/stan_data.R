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
  # Back-calculation (estimate_r = 0) has no R_mean or initial_infections.
  rt_n <- if (identical(as.integer(d$estimate_r), 0L)) 0L else 2L
  list(params=numeric(), eta=numeric(),
       R_mean=as.array(if (rt_n) exp(q[1]) else numeric()),
       initial_infections=as.array(if (rt_n) q[2] else numeric()),
       bp_sd=as.array(if(d$bp_n)exp(q[rt_n+1]) else numeric()),
       bp_effects=as.array(if(d$bp_n)q[rt_n+1+seq_len(d$bp_n)] else numeric()),
       delay_params=numeric(),delay_np_est_raw=numeric(),day_of_week_simplex=as.array(1))
}
# Only data/parameter construction. No sampling or chains; use direct log_prob/
# grad_log_prob on the existing compiled reference via its parameter-unconstraining API.

# Extended model mapper; same main Stan program and direct pointwise evaluator.
primary_gp_stan_data <- function(d) {
  s <- primary_rt_delay_stan_data(d)
  s$L <- d$gp_L; s$M <- as.integer(d$gp_M); kernel <- gp_kernel(d); s$gp_type <- kernel$type; s$nu <- if(kernel$type == 0L)Inf else kernel$nu
  s$w0 <- if (is.null(d$w0)) 1 else d$w0
  s$fixed <- as.integer(!d$gp_on); s$stationary <- as.integer(d$gp_stationary)
  s$future_fixed <- as.integer(d$gp_future_fixed); s$fixed_from <- d$gp_fixed_from
  if(d$gp_on) {
    # alpha (id 1) and rho (id 2): estimated entries of params with their
    # bounds and prior family, or fixed values in params_value.
    h <- gp_hyper_settings(d)
    hyper <- list(
      list(estimated = h$alpha_estimated, lower = h$alpha_lower, upper = h$alpha_upper,
        dist = h$alpha_prior_dist, prior = c(d$alpha_prior_mean, d$alpha_prior_sd),
        value = h$alpha_value),
      list(estimated = h$rho_estimated, lower = d$rho_lower, upper = as.numeric(d$rho_upper),
        dist = h$rho_prior_dist, prior = c(d$rho_prior_meanlog, d$rho_prior_sdlog),
        value = h$rho_value))
    estimated <- Filter(function(x) x$estimated, hyper)
    s$n_params_variable <- length(estimated)
    s$params_lower <- as.array(vapply(estimated, `[[`, 0, "lower"))
    s$params_upper <- as.array(vapply(estimated, `[[`, 0, "upper"))
    s$prior_dist <- as.array(vapply(estimated, `[[`, 0L, "dist"))
    s$prior_dist_params <- as.array(as.numeric(unlist(lapply(estimated, `[[`, "prior"))))
    s$prior_dist_params_length <- length(s$prior_dist_params)
    s$params_value <- as.array(vapply(Filter(function(x) !x$estimated, hyper), `[[`, 0, "value"))
    s$n_params_fixed <- length(s$params_value)
    s$params_variable_lookup <- as.array(as.integer(ifelse(
      vapply(hyper, `[[`, TRUE, "estimated"), cumsum(vapply(hyper, `[[`, TRUE, "estimated")), 0L)))
    s$params_fixed_lookup <- as.array(as.integer(ifelse(
      vapply(hyper, `[[`, TRUE, "estimated"), 0L, cumsum(!vapply(hyper, `[[`, TRUE, "estimated")))))
    s$param_id_alpha <- 1L; s$param_id_rho <- 2L; s$param_id_R0 <- 3L
    s$init_param_ids <- as.array(3L)
  }
  s
}
primary_gp_stan_parameters <- function(q,d) {
  offset <- (if (identical(as.integer(d$estimate_r), 0L)) 0L else 2L) +
    if(d$bp_n)1L+d$bp_n else 0L
  p <- primary_rt_delay_stan_parameters(q[seq_len(offset)],d)
  if(d$gp_on) {
    # The estimated hyperparameters' values, in params order (alpha, rho).
    h <- gp_hyper_settings(d)
    at <- offset
    values <- numeric()
    if (h$alpha_estimated) {
      at <- at + 1L
      values <- c(values, bounded_value(q[at], h$alpha_lower, h$alpha_upper))
    }
    if (h$rho_estimated) {
      at <- at + 1L
      values <- c(values, bounded_value(q[at], d$rho_lower, as.numeric(d$rho_upper)))
    }
    p$params <- values
    p$eta <- as.array(q[at+seq_len(gp_basis_count(d))])
  }
  p
}
# Stan unconstrained order (derive with unconstrain_pars before trusting it):
# params=[alpha,rho], eta, R_mean, initial_infections, bp_sd, bp_effects.
# The RK layout keeps its pre-GP coordinates then alpha,rho,eta; gradients must
# be permuted using named parameter blocks rather than compared positionally.
