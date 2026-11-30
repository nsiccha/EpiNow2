# Fixed-point references for the combined GP, breakpoint, delay and
# fixed-dispersion NB2 graph.
#
# Rscript inst/dev/rk/evidence/combined-nb2-gp/make_reference.R \
#   CACHED_STAN_MODEL OUTPUT_DIRECTORY
#
# Run from the EpiNow2 repository root. rstan::sampling(chains = 0) only
# builds the point evaluator: no chains, fits or Stan compilation. Never call
# constrain_pars(), which runs generated quantities in this rstan version.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
evidence <- "inst/dev/rk/evidence"
source(file.path(evidence, "gp-covariance/reference.R"))
source(file.path(evidence, "gp-covariance/stan_data.R"))
suppressPackageStartupMessages(library(rstan))
dir.create(args[[2]], showWarnings = FALSE, recursive = TRUE)

# The existing GP oracle supplies the latent trajectory and priors; NB2 uses
# R's standard law with phi = 1 / dispersion^2, exactly as nb2/reference.R.
combined_reference <- function(q, d, base = primary_rt_delay_reference) {
  value <- base(q, d)
  if (d$observation_family == 1L) {
    phi <- 1 / d$reporting_overdispersion^2
    value$log_lik <- d$obs_weight * dnbinom(d$cases,
      size = phi, mu = value$reports[d$case_times], log = TRUE
    )
    value$log_density <- value$log_prior + sum(value$log_lik)
  }
  value
}

# The GP data mapper plus the NB2 fixed parameter of nb2/reference.R. Fixed
# parameters follow the variable ones; the initial-Rt id follows both.
combined_stan_data <- function(d) {
  s <- primary_gp_stan_data(d)
  s$model_type <- as.integer(d$observation_family)
  if (d$observation_family == 1L) {
    n_variable <- s$n_params_variable
    s$n_params_fixed <- 1L
    s$params_fixed_lookup <- as.array(c(s$params_fixed_lookup, 1L))
    s$params_variable_lookup <- as.array(c(s$params_variable_lookup, 0L))
    s$params_value <- as.array(d$reporting_overdispersion)
    s$param_id_reporting_overdispersion <- n_variable + 1L
    s$param_id_R0 <- n_variable + 2L
    s$init_param_ids <- as.array(n_variable + 2L)
  }
  s
}

fourth_order_gradient <- function(fn, q, step = 1e-4) {
  vapply(seq_along(q), function(j) {
    at <- function(delta) {
      changed <- q
      changed[j] <- changed[j] + delta
      fn(changed)
    }
    (at(-2 * step) - 8 * at(-step) + 8 * at(step) - at(2 * step)) /
      (12 * step)
  }, numeric(1))
}

# Diagnostic attribution of Stan's implicit-root growth derivative, as in
# gp-covariance/upstream-comparison/diagnose_growth.R. Not a derivative rule.
predicted_stan_minus_finite_newton <- function(q, d, h = 1e-5) {
  model <- combined_reference(q, d)
  pmf <- rev(model$gt_rev_pmf)
  lag <- seq_along(pmf) - 1L
  weights <- pmf * exp(-model$growth * lag)
  implicit <- sum(weights) / sum(weights * lag)
  dlogR_dq <- vapply(seq_along(q), function(j) {
    up <- down <- q
    up[j] <- up[j] + h
    down[j] <- down[j] - h
    (combined_reference(up, d)$log_R[1] -
      combined_reference(down, d)$log_R[1]) / (2 * h)
  }, numeric(1))
  density_at_growth <- function(growth) {
    isolated <- primary_rt_delay_reference
    cut <- new.env(parent = environment(isolated))
    cut$growth_reference <- function(...) growth
    environment(isolated) <- cut
    combined_reference(q, d, base = isolated)$log_density
  }
  finite <- (growth_reference(model$R[1] * exp(h), model$gt_rev_pmf,
    d$growth_tolerance, d$growth_max_steps) -
    growth_reference(model$R[1] * exp(-h), model$gt_rev_pmf,
      d$growth_tolerance, d$growth_max_steps)) / (2 * h)
  dtarget <- (density_at_growth(model$growth + h) -
    density_at_growth(model$growth - h)) / (2 * h)
  dtarget * (implicit - finite) * dlogR_dq
}

canonical <- function(data) {
  d <- lapply(data, function(x) if (is.list(x)) unlist(x, use.names = FALSE) else x)
  for (name in c("cases", "case_times", "breakpoints")) d[[name]] <- as.integer(d[[name]])
  for (name in c("generation_pmf", "reporting_pmf")) d[[name]] <- as.numeric(d[[name]])
  d$rho_upper <- as.numeric(d$rho_upper)
  d$rho_lower <- as.numeric(d$rho_lower)
  d
}

source_fixtures <- jsonlite::read_json(
  file.path(evidence, "gp-covariance/fixtures.json"),
  simplifyVector = FALSE
)$fixtures
by_name <- setNames(source_fixtures, vapply(source_fixtures, `[[`, "", "name"))
plan <- list(
  list(name = "nb2_stationary_matern32", from = "stationary_matern32", od = 0.25),
  list(name = "nb2_SE_stationary", from = "SE_stationary_matern32", od = 0.25),
  list(name = "nb2_nonstationary_hold", from = "nonstationary_hold", od = 0.25),
  list(name = "nb2_default_GP_phi4", from = "default_GP_prior_settings", od = 0.5),
  list(name = "nb2_weighted_more_basis", from = "more_basis", od = 0.25, weight = 0.4),
  list(name = "nb2_extended_held_forecast", from = "extended_held_forecast", od = 0.25),
  list(name = "nb2_SE_length100_basis16_phi100", from = "SE_length100_basis16", od = 0.1),
  list(name = "nb2_empty_observations", from = "empty_cases", od = 0.25),
  list(name = "nb2_gp_off", from = "gp_off", od = 0.25),
  list(name = "poisson_control_stationary_matern32", from = "stationary_matern32", family = 0L)
)
offsets_for <- function(n) {
  rest <- max(0L, n - 3L)
  list(
    original = rep(0, n),
    perturbed_a = c(0.037, -0.081, 0.051, 0.019 * (-1)^seq_len(rest) * -1)[seq_len(n)],
    perturbed_b = c(-0.059, 0.113, -0.043, 0.027 * (-1)^(seq_len(rest) + 1) * -1)[seq_len(n)]
  )
}

model <- readRDS(args[[1]])
groups <- lapply(plan, function(item) {
  source_fixture <- by_name[[item$from]]
  stopifnot(!is.null(source_fixture))
  d <- canonical(source_fixture$data)
  d$observation_family <- if (is.null(item$family)) 1L else item$family
  d$reporting_overdispersion <- if (is.null(item$od)) 0.25 else item$od
  if (!is.null(item$weight)) d$obs_weight <- item$weight
  q0 <- as.numeric(unlist(source_fixture$q))
  evaluator <- rstan::sampling(model,
    data = combined_stan_data(d), chains = 0, refresh = 0
  )
  stopifnot(length(evaluator@sim$samples) == 0L)
  map_parameters <- function(q) {
    pars <- primary_gp_stan_parameters(q, d)
    pars$day_of_week_simplex <- as.array(pars$day_of_week_simplex)
    pars$bp_effects <- as.array(pars$bp_effects)
    pars$eta <- as.array(pars$eta)
    as.numeric(rstan::unconstrain_pars(evaluator, pars))
  }
  u0 <- map_parameters(q0)
  stopifnot(length(u0) == length(q0))
  rk_to_stan <- vapply(seq_along(q0), function(k) {
    changed <- q0
    changed[k] <- changed[k] + 0.125
    delta <- map_parameters(changed) - u0
    position <- which.max(abs(delta))
    expected <- numeric(length(q0))
    expected[position] <- 0.125
    stopifnot(max(abs(delta - expected)) < 1e-8)
    position
  }, integer(1))
  stopifnot(identical(sort(rk_to_stan), seq_along(q0)))
  offsets <- offsets_for(length(q0))
  points <- lapply(names(offsets), function(label) {
    q <- q0 + offsets[[label]]
    oracle <- combined_reference(q, d)
    u <- numeric(length(q))
    u[rk_to_stan] <- q
    mapping_error <- max(abs(map_parameters(q)[rk_to_stan] - q))
    stopifnot(mapping_error < 1e-8)
    stan_value <- rstan::log_prob(evaluator, u, adjust_transform = TRUE)
    stan_gradient <- as.numeric(rstan::grad_log_prob(evaluator, u,
      adjust_transform = TRUE
    ))[rk_to_stan]
    stopifnot(is.finite(stan_value), all(is.finite(stan_gradient)))
    list(
      point = label, q = q,
      oracle_log_density = oracle$log_density,
      oracle_log_prior = oracle$log_prior,
      oracle_fd_gradient = fourth_order_gradient(function(p) {
        combined_reference(p, d)$log_density
      }, q),
      stan_value = as.numeric(stan_value), stan_gradient = stan_gradient,
      mapping_abs_error = mapping_error,
      predicted_stan_minus_finite_newton =
        predicted_stan_minus_finite_newton(q, d)
    )
  })
  stan_minus_oracle <- vapply(points, function(p) {
    p$stan_value - p$oracle_log_density
  }, numeric(1))
  cat(item$name, ": Stan-minus-oracle spread ",
    max(abs(stan_minus_oracle - stan_minus_oracle[1])), "\n",
    sep = ""
  )
  list(
    name = item$name, source_fixture = item$from, data = d,
    rk_to_stan = rk_to_stan, stan_minus_oracle = stan_minus_oracle,
    stan_minus_oracle_spread = max(abs(stan_minus_oracle - stan_minus_oracle[1])),
    points = points
  )
})
spread <- max(vapply(groups, `[[`, 0, "stan_minus_oracle_spread"))
jsonlite::write_json(
  list(
    sampler_chains = 0L, reference_model = normalizePath(args[[1]]),
    reference_model_md5 = unname(tools::md5sum(args[[1]])),
    source_commit = "5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c",
    oracle = paste(
      "gp-covariance/reference.R latent trajectory and priors with the",
      "nb2/reference.R NB2 likelihood; fourth-order centred differences, step 1e-4"
    ),
    stan_mapping = paste(
      "gp-covariance/stan_data.R GP mapping plus the nb2/reference.R fixed",
      "reporting-overdispersion parameter; permutation verified by perturbation"
    ),
    transformed_output = "Not run: constrain_pars() would run generated quantities.",
    rstan = as.character(packageVersion("rstan")),
    StanHeaders = as.character(packageVersion("StanHeaders")),
    stan_minus_oracle_max_spread = spread, groups = groups
  ),
  file.path(args[[2]], "reference.json"),
  auto_unbox = TRUE, pretty = TRUE, digits = 17
)
stopifnot(spread < 1e-9)
cat("Evaluated", sum(vapply(groups, function(g) length(g$points), 1L)),
  "points in", length(groups), "groups; zero sampler chains\n")
