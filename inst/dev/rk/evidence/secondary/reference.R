# Independent R oracle for estimate_secondary: upstream estimate_secondary.stan
# and functions/secondary.stan (EpiNow2 main 636d4b43, MIT EpiForecasts). From
# Stan's own data and a point in Stan's unconstrained order it gives the log
# density with every constant and Jacobian, and the mean of the secondary
# series. It shares no code with the model; it reuses the delay and parameter
# oracles of the infections model. No fits, chains or compilation.
source("inst/dev/rk/evidence/delays/reference.R")

# Upstream get_param: a fixed value, an estimated one, or 0 when unused.
secondary_param <- function(s, id, params) {
  if (id == 0L) return(0)
  fixed <- s$params_fixed_lookup[id]
  if (fixed != 0L) return(s$params_value[fixed])
  params[s$params_variable_lookup[id]]
}

# Upstream calculate_secondary, element by element as Stan computes it.
calculate_secondary_reference <- function(scaled, convolved, obs, s, predict) {
  n <- length(scaled)
  out <- numeric(n)
  for (i in seq_len(n)) {
    if (s$cumulative != 0 && i > 1) {
      out[i] <- if (i > predict) out[i - 1L] else obs[i - 1L]
    }
    if (s$historic != 0) {
      out[i] <- if (s$primary_hist_additive != 0) {
        out[i] + convolved[i]
      } else {
        max(0, out[i] - convolved[i])
      }
    }
    if (s$current != 0) {
      out[i] <- if (s$primary_current_additive != 0) {
        out[i] + scaled[i]
      } else {
        out[i] - scaled[i]
      }
    }
    out[i] <- 1e-6 + out[i]
  }
  out
}

# The reversed-PMF convolution, z_t = sum_d pmf[d + 1] x[t - d].
convolve_reference <- function(x, pmf) {
  vapply(seq_along(x), function(t) {
    lags <- 0:min(length(pmf) - 1L, t - 1L)
    sum(pmf[lags + 1L] * x[t - lags])
  }, numeric(1))
}

# Upstream's log density minus the programs', a data constant from two
# terms the programs write in another form:
# - they score delays_lp's weight-w normal prior as a normal with sd /
#   sqrt(w), which differs by (w - 1) (-log(sd) - log(2 pi) / 2) - log(w) / 2
#   for each scored parameter;
# - they declare the day-of-week simplex with a Dirichlet(1, ..., 1) prior,
#   uniform as upstream's implicit one, whose density on the simplex is
#   Gamma(week_effect) rather than 1.
form_constant <- function(s) {
  total <- if (is.null(s$week_effect)) 0 else -lgamma(s$week_effect)
  for (k in seq_len(length(s$delay_params_groups) - 1L)) {
    rows <- seq.int(s$delay_params_groups[k], s$delay_params_groups[k + 1L] - 1L)
    for (j in rows[s$delay_params_sd[rows] > 0]) {
      w <- s$delay_weight[k]
      total <- total + (w - 1) * (-log(s$delay_params_sd[j]) - log(2 * pi) / 2) -
        log(w) / 2
    }
  }
  total
}

# f(u[k], lower[k], upper[k]) for each k, numeric also when u is empty.
elementwise <- function(f, u, lower, upper) {
  vapply(seq_along(u), function(k) f(u[k], lower[k], upper[k]), numeric(1))
}

# The parameters both models share at the unconstrained point u (Stan's order:
# delay_params, delay_np_est_raw, day_of_week_simplex, params), with their log
# prior density and the log Jacobian.
constrained_parameters <- function(u, s) {
  at <- 0L
  take <- function(n) {
    x <- u[at + seq_len(n)]
    at <<- at + n
    x
  }
  u_delay <- take(s$delay_params_length)
  u_raw <- take(s$delay_np_est_length)
  u_week <- take(s$week_effect - 1L)
  u_params <- take(s$n_params_variable)
  stopifnot(at == length(u))
  delay_lower <- as.numeric(s$delay_params_lower)
  delay_upper <- rep(Inf, length(u_delay))
  delay_params <- elementwise(bounded_value, u_delay, delay_lower, delay_upper)
  raw <- exp(u_raw)
  params <- elementwise(bounded_value, u_params, s$params_lower,
    s$params_upper)
  week <- if (s$week_effect > 1) simplex_value(u_week) else 1
  jacobian <- sum(elementwise(bounded_log_jacobian, u_delay, delay_lower,
    delay_upper)) +
    sum(u_raw) +
    sum(elementwise(bounded_log_jacobian, u_params, s$params_lower,
      s$params_upper)) +
    (if (s$week_effect > 1) simplex_log_jacobian(u_week) else 0)

  d <- s
  d$delay_params <- delay_params
  prior <- delay_params_log_prior(d, delay_params) +
    sum(dgamma(raw, s$delay_np_est_alpha, 1, log = TRUE))
  for (k in seq_along(params)) {
    prior <- prior + prior_log_density(params[k], s$prior_dist[k],
      s$prior_dist_params[2L * k - 1L], s$prior_dist_params[2L * k])
  }
  list(
    delay_params = delay_params, raw = raw, params = params, week = week,
    jacobian = jacobian, prior = prior
  )
}

# Log density and mean at the unconstrained point u.
secondary_reference <- function(u, s) {
  parts <- constrained_parameters(u, s)
  params <- parts$params
  raw <- parts$raw
  week <- parts$week
  d <- s
  d$delay_params <- parts$delay_params

  fraction <- secondary_param(s, s$param_id_fraction_observed, params)
  dispersion <- secondary_param(s, s$param_id_reporting_overdispersion,
    params)
  scaled <- if (s$obs_scale != 0) s$primary * fraction else s$primary
  if (length(raw)) d$delay_np_pmf <- combined_np_pmf(d, raw)
  convolved <- if (s$delay_id_reporting > 0L) {
    1e-5 + convolve_reference(scaled,
      compose_pmf(delay_components(d, s$delay_id_reporting)))
  } else {
    1e-5 + scaled
  }
  secondary <- calculate_secondary_reference(scaled, convolved, s$obs, s,
    s$t)
  if (s$week_effect > 1) {
    secondary <- secondary * (s$week_effect * week[s$day_of_week])
  }
  d$n_centre <- s$t
  secondary <- truncated_reports(secondary, d)

  rows <- s$burn_in + s$obs_time
  cases <- s$obs[rows]
  mean <- secondary[rows]
  likelihood <- if (s$likelihood == 0) 0 else if (s$model_type != 0) {
    sum(dnbinom(cases, size = 1 / dispersion^2, mu = mean, log = TRUE))
  } else {
    sum(dpois(cases, mean, log = TRUE))
  }
  list(
    log_density = parts$jacobian + parts$prior + likelihood,
    secondary = secondary,
    scaled = scaled, convolved = convolved
  )
}
