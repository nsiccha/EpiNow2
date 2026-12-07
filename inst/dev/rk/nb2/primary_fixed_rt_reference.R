# EpiNow2 fixed-Rt/Poisson configuration, independent R reference for port tests.
# Source: epiforecasts/EpiNow2 5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c.
# Derived from MIT-licensed EpiForecasts code, copyright (c) 2020 EpiForecasts.
# R_to_r is derived upstream from Apache-2.0 CDCgov/Rt-without-renewal;
# retain that provenance when redistributing this reference.
# This is a manual test oracle, NOT a compiled-Stan parity result.
# Supported configuration: estimate_r=1, fixed=1, no GP/breakpoints,
# fixed nonparametric generation time, Poisson likelihood, no reporting
# delay/truncation/week effect/observation scaling/population depletion.
# q = c(log(R_mean), initial_infections); all configuration is runtime data.

growth_reference <- function(R, gt_rev_pmf, tolerance, max_steps) {
  lag <- seq_along(gt_rev_pmf) - 1L
  pmf <- rev(gt_rev_pmf)
  mean_gt <- sum(pmf * lag)
  r <- max((R - 1) / (R * mean_gt), -1)
  step <- tolerance + 1
  iterations <- 0L
  while (iterations < max_steps && abs(step) > tolerance) {
    weighted <- pmf * exp(-r * lag)
    step <- (R * sum(weighted) - 1) / (-R * sum(weighted * lag))
    r <- r - step
    iterations <- iterations + 1L
  }
  r
}

primary_fixed_rt_reference <- function(q, data) {
  stopifnot(length(q) == 2L, data$seeding_time >= 1L, data$n_time >= 1L,
            length(data$generation_pmf) >= 2L,
            data$generation_pmf[1] == 0,
            all(data$generation_pmf >= 0), sum(data$generation_pmf) > 0,
            length(data$cases) == length(data$case_times),
            all(data$case_times >= 1L), all(data$case_times <= data$n_observed),
            data$n_observed <= data$n_time)
  gt <- rev(c(0, data$generation_pmf[-1] / sum(data$generation_pmf[-1])))
  R <- exp(q[1])
  growth <- growth_reference(R, gt, data$growth_tolerance, data$growth_max_steps)
  infections <- numeric(data$seeding_time + data$n_time)
  infections[1] <- exp(q[2] - growth * data$seeding_time)
  if (data$seeding_time > 1L) {
    for (s in 2:data$seeding_time) {
      infections[s] <- infections[s - 1L] * exp(growth)
    }
  }
  for (s in seq_len(data$n_time)) {
    end <- s + data$seeding_time
    start <- max(1L, end - length(gt) + 1L)
    accessed <- min(length(gt), end)
    infections[end] <- R * sum(infections[start:end] * tail(gt, accessed))
  }
  reports <- infections[data$seeding_time + seq_len(data$n_time)]
  n_initial <- min(length(data$cases), data$initial_window)
  initial_guess <- if (n_initial == 0L) 0 else
    max(0, log(mean(head(data$cases, n_initial))))
  # Main's corrected init_prior + lognormal prior + positive-transform Jacobian
  # simplify to this normal density on log(R_mean) for constant Rt.
  log_prior <- dnorm(q[1], data$rt_meanlog, data$rt_sdlog, log = TRUE) +
    dnorm(q[2], initial_guess, data$initial_sd, log = TRUE)
  log_lik <- dpois(data$cases, reports[data$case_times], log = TRUE) * data$obs_weight
  list(log_density = log_prior + sum(log_lik), log_prior = log_prior,
       log_likelihood = sum(log_lik), log_lik = log_lik, growth = growth,
       initial_guess = initial_guess, gt_rev_pmf = gt, R = rep(R, data$n_time),
       infections = infections, reports = reports)
}

fixture <- list(
  n_time = 15L, n_observed = 12L, seeding_time = 3L,
  cases = c(9L, 12L, 12L, 13L, 13L, 15L, 16L, 16L, 18L, 19L, 20L, 22L),
  case_times = seq_len(12L), generation_pmf = c(0, 0.2, 0.5, 0.3),
  rt_meanlog = log(1.1), rt_sdlog = 0.4, initial_sd = 2.0,
  initial_window = 7L, growth_tolerance = 1e-3, growth_max_steps = 100L,
  obs_weight = 1.0
)
points <- list(c(log(1.15), log(10)), c(log(0.8), log(25)), c(log(1.8), log(5)))
result <- lapply(points, function(q) {
  value <- primary_fixed_rt_reference(q, fixture)
  eps <- 1e-6
  grad <- vapply(seq_along(q), function(j) {
    up <- down <- q
    up[j] <- up[j] + eps
    down[j] <- down[j] - eps
    (primary_fixed_rt_reference(up, fixture)$log_density -
       primary_fixed_rt_reference(down, fixture)$log_density) / (2 * eps)
  }, numeric(1))
  list(q = q, expected = value, finite_difference_gradient = grad)
})
if (sys.nframe() == 0L) {
  args <- commandArgs(trailingOnly = TRUE)
  if (length(args)) {
    jsonlite::write_json(list(source_commit = "5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c",
                              reference_kind = "manual R equations; no compiled Stan yet",
                              data = fixture, points = result), args[1],
                         pretty = TRUE, auto_unbox = TRUE, digits = 17)
  }
  print(lapply(result, function(x) list(q=x$q, log_density=x$expected$log_density,
                                      gradient=x$finite_difference_gradient)))
}
