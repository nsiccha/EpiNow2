# Independent R oracle and upstream Stan data mapping for the observation
# components of estimate_infections: estimated parameters (upstream `params`
# with bound transforms and params_lp priors), the day-of-week effect and
# reporting-fraction scaling. EpiNow2 main 5f089a4d, MIT EpiForecasts.
# Builds on the GP oracle and data mapper; no fits, chains or compilation.
evidence <- "inst/dev/rk/evidence"
source(file.path(evidence, "gp-covariance/reference.R"))
source(file.path(evidence, "gp-covariance/stan_data.R"))

# Stan's per-element transform for vector<lower = L, upper = U>.
bounded_value <- function(u, lower, upper) {
  if (is.finite(lower) && is.finite(upper)) lower + (upper - lower) * plogis(u)
  else if (is.finite(lower)) lower + exp(u)
  else if (is.finite(upper)) upper - exp(u)
  else u
}
bounded_log_jacobian <- function(u, lower, upper) {
  if (is.finite(lower) && is.finite(upper)) log(upper - lower) + dlogis(u, log = TRUE)
  else if (is.finite(lower) || is.finite(upper)) u
  else 0
}
# params_lp: 0 lognormal, 1 gamma (shape, rate), 2 normal.
prior_log_density <- function(x, dist, a, b) {
  switch(as.character(dist),
    "0" = dlnorm(x, a, b, log = TRUE),
    "1" = dgamma(x, shape = a, rate = b, log = TRUE),
    "2" = dnorm(x, a, b, log = TRUE),
    stop("dist must be 0, 1 or 2")
  )
}
# Stan >= 2.37 simplex: softmax of the isometric sum-to-zero transform.
sum_to_zero <- function(y) {
  z <- numeric(length(y) + 1L)
  for (i in seq_along(y)) {
    column <- c(rep(1, i), -i, rep(0, length(y) - i)) / sqrt(i * (i + 1))
    z <- z + y[i] * column
  }
  z
}
simplex_value <- function(y) {
  z <- sum_to_zero(y)
  exp(z - max(z)) / sum(exp(z - max(z)))
}
simplex_log_jacobian <- function(y) {
  x <- simplex_value(y)
  sum(log(x)) + 0.5 * log(length(x))
}

with_observation_defaults <- function(d) {
  defaults <- list(
    observation_family = 0L, reporting_overdispersion = 0.25,
    params_lower = numeric(), params_upper = numeric(),
    prior_dist = integer(), prior_dist_params = numeric(),
    overdispersion_index = 0L, week_effect = 1L,
    day_of_week = rep(1L, d$n_time), obs_scale = FALSE,
    fraction_observed = 1, fraction_index = 0L
  )
  for (name in names(defaults)) if (is.null(d[[name]])) d[[name]] <- defaults[[name]]
  d
}

base_coordinates <- function(d) {
  # Back-calculation (estimate_r = 0) has no R_mean or initial_infections.
  (if (identical(as.integer(d$estimate_r), 0L)) 0L else 2L) +
    (if (d$bp_n) 1L + d$bp_n else 0L) + (if (d$gp_on) 2L + d$gp_M else 0L)
}

observation_reference <- function(q, d, base = primary_rt_delay_reference) {
  d <- with_observation_defaults(d)
  n_base <- base_coordinates(d)
  n_params <- length(d$params_lower)
  week <- d$week_effect
  stopifnot(length(q) == n_base + n_params + week - 1L, week >= 1L,
    length(d$params_upper) == n_params, length(d$prior_dist) == n_params,
    length(d$prior_dist_params) == 2L * n_params,
    d$overdispersion_index >= 0L, d$overdispersion_index <= n_params,
    d$fraction_index >= 0L, d$fraction_index <= n_params,
    length(d$day_of_week) >= d$n_time, all(d$day_of_week[seq_len(d$n_time)] %in% seq_len(week)))
  u <- q[n_base + seq_len(n_params)]
  params <- vapply(seq_len(n_params), function(k) {
    bounded_value(u[k], d$params_lower[k], d$params_upper[k])
  }, numeric(1))
  fraction <- if (d$fraction_index > 0L) params[d$fraction_index] else d$fraction_observed
  # generate_infections divides the seed by the fraction before renewal;
  # renewal with population depletion is not linear in the seed.
  if (d$obs_scale) d$seed_divisor <- fraction
  # get_param for pop, which the renewal reads where depletion applies.
  pop_index <- if (is.null(d$pop_index)) 0L else d$pop_index
  stopifnot(pop_index >= 0L, pop_index <= n_params)
  d$pop_value <- if (pop_index > 0L) params[pop_index] else d$pop
  value <- base(q[seq_len(n_base)], d)
  params_log_jacobian <- sum(vapply(seq_len(n_params), function(k) {
    bounded_log_jacobian(u[k], d$params_lower[k], d$params_upper[k])
  }, numeric(1)))
  params_log_prior <- sum(vapply(seq_len(n_params), function(k) {
    prior_log_density(params[k], d$prior_dist[k],
      d$prior_dist_params[2L * k - 1L], d$prior_dist_params[2L * k])
  }, numeric(1)))
  dispersion <- if (d$overdispersion_index > 0L) params[d$overdispersion_index]
    else d$reporting_overdispersion
  infections <- value$infections
  reports <- value$reports
  week_log_jacobian <- 0
  simplex <- 1
  if (week > 1L) {
    y <- q[n_base + n_params + seq_len(week - 1L)]
    simplex <- simplex_value(y)
    week_log_jacobian <- simplex_log_jacobian(y)
    reports <- reports * (week * simplex)[d$day_of_week[seq_len(d$n_time)]]
  }
  if (d$obs_scale) reports <- reports * fraction
  log_prior <- value$log_prior + params_log_prior + params_log_jacobian + week_log_jacobian
  mu <- reports[d$case_times]
  log_lik <- d$obs_weight * if (d$observation_family == 1L) {
    dnbinom(d$cases, size = 1 / dispersion^2, mu = mu, log = TRUE)
  } else dpois(d$cases, mu, log = TRUE)
  value$infections <- infections
  value$reports <- reports
  value$params <- params
  value$simplex <- simplex
  value$transform_log_jacobian <- value$positive_log_jacobian + value$gp_log_jacobian +
    params_log_jacobian + week_log_jacobian
  value$log_prior <- log_prior
  value$log_lik <- log_lik
  value$log_density <- log_prior + sum(log_lik)
  value
}

# Upstream data: the GP mapping, then the RK params as further variable
# parameters, then the fixed dispersion/fraction values; R0's id comes last.
observation_stan_data <- function(d) {
  d <- with_observation_defaults(d)
  s <- primary_gp_stan_data(d)
  s$model_type <- as.integer(d$observation_family)
  n_gp <- s$n_params_variable
  n_params <- length(d$params_lower)
  ids <- n_gp
  fixed_lookup <- as.integer(s$params_fixed_lookup)
  variable_lookup <- as.integer(s$params_variable_lookup)
  fixed_values <- numeric()
  register <- function(index, value) {
    ids <<- ids + 1L
    if (index > 0L) {
      fixed_lookup <<- c(fixed_lookup, 0L)
      variable_lookup <<- c(variable_lookup, n_gp + index)
    } else {
      fixed_values <<- c(fixed_values, value)
      fixed_lookup <<- c(fixed_lookup, length(fixed_values))
      variable_lookup <<- c(variable_lookup, 0L)
    }
    ids
  }
  s$param_id_reporting_overdispersion <- if (d$observation_family == 1L) {
    register(d$overdispersion_index, d$reporting_overdispersion)
  } else 0L
  s$obs_scale <- as.integer(d$obs_scale)
  s$param_id_fraction_observed <- if (d$obs_scale) {
    register(d$fraction_index, d$fraction_observed)
  } else 0L
  # Population adjustment (upstream rt_opts pop, pop_period, pop_floor):
  # pop is registered when it is used or estimated.
  use_pop <- if (is.null(d$use_pop)) 0L else as.integer(d$use_pop)
  pop_index <- if (is.null(d$pop_index)) 0L else as.integer(d$pop_index)
  s$use_pop <- use_pop
  if (!is.null(d$pop_floor)) s$pop_floor <- d$pop_floor
  if (!is.null(d$future_time)) s$future_time <- as.integer(d$future_time)
  s$param_id_pop <- if (use_pop > 0L || pop_index > 0L) register(pop_index, d$pop) else 0L
  s$n_params_variable <- n_gp + n_params
  s$n_params_fixed <- length(fixed_values)
  s$params_lower <- as.array(c(as.numeric(s$params_lower), d$params_lower))
  s$params_upper <- as.array(c(as.numeric(s$params_upper), d$params_upper))
  s$prior_dist <- as.array(c(as.integer(s$prior_dist), as.integer(d$prior_dist)))
  s$prior_dist_params <- as.array(c(as.numeric(s$prior_dist_params), d$prior_dist_params))
  s$prior_dist_params_length <- length(s$prior_dist_params)
  s$params_value <- as.array(fixed_values)
  s$param_id_R0 <- ids + 1L
  # One lookup entry per registered id; R0's id follows them and is not looked up.
  stopifnot(length(fixed_lookup) == s$n_params_fixed + s$n_params_variable)
  s$params_fixed_lookup <- as.array(fixed_lookup)
  s$params_variable_lookup <- as.array(variable_lookup)
  s$init_param_ids <- as.array(s$param_id_R0)
  s$week_effect <- as.integer(d$week_effect)
  s$day_of_week <- as.array(as.integer(d$day_of_week[seq_len(d$n_time)]))
  # Back-calculation: upstream estimate_infections with rt = NULL registers
  # no initial-value prior.
  if (identical(as.integer(d$estimate_r), 0L)) {
    s$estimate_r <- 0L
    s$backcalc_prior <- as.integer(d$backcalc_prior)
    s$shifted_cases <- as.array(as.numeric(d$shifted_cases))
    s$rt_half_window <- as.integer(d$rt_half_window)
    s$n_init_priors <- 0L
    s$init_param_ids <- array(integer(0))
    s$init_dists <- array(integer(0))
    s$init_lower <- array(numeric(0))
    s$init_upper <- array(numeric(0))
    s$init_dist_params_length <- 0L
    s$init_dist_params <- array(numeric(0))
  }
  if (!is.null(d$growth_method)) s$growth_method <- as.integer(d$growth_method)
  s
}

observation_stan_parameters <- function(q, d) {
  d <- with_observation_defaults(d)
  n_base <- base_coordinates(d)
  p <- primary_gp_stan_parameters(q[seq_len(n_base)], d)
  oracle <- observation_reference(q, d)
  p$params <- as.array(c(as.numeric(p$params), oracle$params))
  p$day_of_week_simplex <- as.array(oracle$simplex)
  p$bp_effects <- as.array(p$bp_effects)
  p$eta <- as.array(p$eta)
  p
}
