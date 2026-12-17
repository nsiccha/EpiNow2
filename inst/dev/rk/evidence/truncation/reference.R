# Independent R oracle for estimate_truncation: upstream
# estimate_truncation.stan (EpiNow2 main ceaa91dd, MIT EpiForecasts). From
# Stan's own data and a point in Stan's unconstrained order it gives the log
# density with every constant and Jacobian, the reversed cumulative delay, the
# expected counts of the earlier snapshots with their log likelihoods, and
# every snapshot reconstructed. It shares no code with the model;
# it reuses the delay, parameter and prior oracles of the other models.
# No fits, chains or compilation.
source("inst/dev/rk/evidence/secondary/reference.R")

# Each snapshot's days: those the truncation delay reaches back to from its
# last one.
snapshot_windows <- function(s, n_curve) {
  lapply(seq_len(s$obs_sets), function(i) {
    last <- s$t - s$obs_dist[i]
    seq.int(max(1, last - n_curve + 1), last)
  })
}

# The fraction reported so far of each of `n` days, the last being the newest.
reported_fractions <- function(pmf, n) {
  age <- seq.int(n, 1) - 1
  vapply(age, function(a) {
    if (a >= length(pmf)) 1 else sum(pmf[seq_len(a + 1)])
  }, numeric(1))
}

# Log density and series at the unconstrained point u (Stan's order:
# delay_params, delay_np_est_raw, params).
truncation_reference <- function(u, s) {
  s$week_effect <- 1
  parts <- constrained_parameters(u, s)
  d <- s
  d$delay_params <- parts$delay_params
  if (length(parts$raw)) d$delay_np_pmf <- combined_np_pmf(d, parts$raw)
  pmf <- compose_pmf(delay_components(d, s$delay_id_truncation))
  sigma <- secondary_param(s, s$param_id_sigma, parts$params)
  dispersion <- secondary_param(s, s$param_id_reporting_overdispersion,
    parts$params
  )
  days <- snapshot_windows(s, length(pmf))
  latest <- s$obs[, s$obs_sets] / reported_fractions(pmf, s$t)
  earlier <- seq_len(s$obs_sets - 1)
  expected <- lapply(days[earlier], function(at) {
    latest[at] * reported_fractions(pmf, length(at)) + sigma
  })
  reconstructed <- lapply(seq_len(s$obs_sets), function(i) {
    s$obs[days[[i]], i] / reported_fractions(pmf, length(days[[i]]))
  })
  counts <- unlist(lapply(earlier, function(i) s$obs[days[[i]], i]))
  mean <- unlist(expected)
  log_lik <- if (s$model_type != 0) {
    dnbinom(counts, size = 1 / dispersion^2, mu = mean, log = TRUE)
  } else {
    dpois(counts, mean, log = TRUE)
  }
  list(
    log_density = parts$jacobian + parts$prior +
      (s$likelihood != 0) * sum(log_lik),
    trunc_rev_cmf = rev(cumsum(pmf)), trunc_obs = mean,
    recon_obs = unlist(reconstructed), log_lik = log_lik
  )
}
