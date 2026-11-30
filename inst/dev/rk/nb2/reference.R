# Test oracle: reuse the reviewed latent trajectory and R's standard NB2 law.
# No sampler chains are run by this harness.
source("inst/dev/rk/manual/primary_fixed_rt_reference.R")
source("inst/dev/rk/fixed_rt_stan_data.R")

nb2_reference <- function(q, data) {
  value <- primary_fixed_rt_reference(q, data)
  if (data$observation_family == 1L) {
    phi <- 1 / data$reporting_overdispersion^2
    value$log_lik <- data$obs_weight * dnbinom(
      data$cases,
      size = phi, mu = value$reports[data$case_times],
      log = TRUE
    )
    value$log_likelihood <- sum(value$log_lik)
    value$log_density <- value$log_prior + value$log_likelihood
  }
  value
}

nb2_stan_data <- function(data) {
  result <- primary_fixed_rt_stan_data(data)
  result$model_type <- data$observation_family
  if (data$observation_family == 1L) {
    result$n_params_fixed <- 1L
    result$params_fixed_lookup <- as.array(1L)
    result$params_variable_lookup <- as.array(0L)
    result$params_value <- as.array(data$reporting_overdispersion)
    result$param_id_reporting_overdispersion <- 1L
    # Initial-Rt prior ids are resolved separately from get_param lookups.
    result$param_id_R0 <- 2L
    result$init_param_ids <- as.array(2L)
  }
  result
}

nb2_pack <- function(data) {
  as.double(c(
    data$n_time, data$n_observed, data$seeding_time,
    length(data$generation_pmf), length(data$cases), data$initial_window,
    data$growth_max_steps, data$growth_tolerance, data$rt_meanlog,
    data$rt_sdlog, data$initial_sd, data$obs_weight,
    data$generation_pmf, data$cases, data$case_times,
    data$observation_family, data$reporting_overdispersion
  ))
}

central_gradient <- function(fn, q, step = 1e-5) {
  vapply(seq_along(q), function(j) {
    high <- low <- q
    high[j] <- high[j] + step
    low[j] <- low[j] - step
    (fn(high) - fn(low)) / (2 * step)
  }, numeric(1))
}

# Diagnostic attribution only; this never supplies a production gradient.
growth_gradient_difference <- function(q, data, step = 1e-5) {
  value <- nb2_reference(q, data)
  pmf <- rev(value$gt_rev_pmf)
  lag <- seq_along(pmf) - 1L
  weighted <- pmf * exp(-value$growth * lag)
  implicit <- sum(weighted) / sum(weighted * lag)
  finite <- (
    growth_reference(
      exp(q[1] + step), value$gt_rev_pmf,
      data$growth_tolerance, data$growth_max_steps
    ) -
      growth_reference(
        exp(q[1] - step), value$gt_rev_pmf,
        data$growth_tolerance, data$growth_max_steps
      )
  ) / (2 * step)
  target_at_growth <- function(growth) {
    latent <- primary_fixed_rt_reference
    cut <- new.env(parent = environment(latent))
    cut$growth_reference <- function(...) growth
    environment(latent) <- cut
    oracle <- nb2_reference
    local_oracle <- new.env(parent = environment(oracle))
    local_oracle$primary_fixed_rt_reference <- latent
    environment(oracle) <- local_oracle
    oracle(q, data)$log_density
  }
  sensitivity <- (
    target_at_growth(value$growth + step) -
      target_at_growth(value$growth - step)
  ) / (2 * step)
  c(sensitivity * (implicit - finite), 0)
}
