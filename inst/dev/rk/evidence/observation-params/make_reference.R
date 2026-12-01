# Fixed-point references for the observation components of the shared model:
# estimated overdispersion (stage 1), the day-of-week effect (stage 2) and
# reporting-fraction scaling (stage 3), alone and together with the GP,
# breakpoints, reporting delay and NB2.
#
# Rscript inst/dev/rk/evidence/observation-params/make_reference.R \
#   CACHED_STAN_MODEL OUTPUT_DIRECTORY STAGE...
#
# Run from the EpiNow2 repository root. rstan::sampling(chains = 0) only
# builds the point evaluator: no chains, fits or Stan compilation. Never call
# constrain_pars(), which runs generated quantities in this rstan version.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 3L)
stages <- args[-(1:2)]
source("inst/dev/rk/evidence/observation-params/reference.R")
suppressPackageStartupMessages(library(rstan))
dir.create(args[[2]], showWarnings = FALSE, recursive = TRUE)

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
# combined-nb2-gp/make_reference.R. Not a derivative rule.
predicted_stan_minus_finite_newton <- function(q, d, h = 1e-5) {
  model <- observation_reference(q, d)
  pmf <- rev(model$gt_rev_pmf)
  lag <- seq_along(pmf) - 1L
  weights <- pmf * exp(-model$growth * lag)
  implicit <- sum(weights) / sum(weights * lag)
  dlogR_dq <- vapply(seq_along(q), function(j) {
    up <- down <- q
    up[j] <- up[j] + h
    down[j] <- down[j] - h
    (observation_reference(up, d)$log_R[1] -
      observation_reference(down, d)$log_R[1]) / (2 * h)
  }, numeric(1))
  density_at_growth <- function(growth) {
    isolated <- primary_rt_delay_reference
    cut <- new.env(parent = environment(isolated))
    cut$growth_reference <- function(...) growth
    environment(isolated) <- cut
    observation_reference(q, d, base = isolated)$log_density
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

# One estimated parameter: bounds, prior (code and its two values) and the
# unconstrained starting coordinate.
param <- function(lower, upper, dist, a, b, u) {
  list(lower = lower, upper = upper, dist = dist, a = a, b = b, u = u)
}
week_days <- function(n, week, shift = 0L) ((seq_len(n) - 1L + shift) %% week) + 1L

plan <- list(
  # Stage 1: estimated overdispersion, each bound shape and prior family.
  list(stage = "stage1", name = "od_halfnormal_matern32", from = "stationary_matern32",
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.25))), od_index = 1L),
  list(stage = "stage1", name = "od_lognormal_SE", from = "SE_stationary_matern32",
    params = list(param(0, Inf, 0L, log(0.3), 0.5, log(0.3))), od_index = 1L),
  list(stage = "stage1", name = "od_gamma_nonstationary_hold", from = "nonstationary_hold",
    params = list(param(0, Inf, 1L, 2, 8, log(0.25))), od_index = 1L),
  list(stage = "stage1", name = "od_bounded_default_GP", from = "default_GP_prior_settings",
    params = list(param(0.01, 2, 2L, 0.2, 0.3, qlogis((0.5 - 0.01) / (2 - 0.01)))),
    od_index = 1L),
  list(stage = "stage1", name = "od_upper_only_gp_off", from = "gp_off",
    params = list(param(-Inf, 3, 2L, 0.3, 0.25, log(3 - 0.3))), od_index = 1L),
  list(stage = "stage1", name = "od_unbounded_weighted_more_basis", from = "more_basis",
    weight = 0.4, params = list(param(-Inf, Inf, 2L, 0.25, 0.1, 0.25)), od_index = 1L),
  list(stage = "stage1", name = "od_empty_observations", from = "empty_cases",
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.25))), od_index = 1L),
  list(stage = "stage1", name = "od_SE_length100_basis16", from = "SE_length100_basis16",
    params = list(param(0, Inf, 0L, log(0.1), 0.3, log(0.1))), od_index = 1L),
  # Stage 2: the day-of-week effect with fixed dispersion or Poisson.
  list(stage = "stage2", name = "week7_nb2_matern32", from = "stationary_matern32",
    od = 0.25, week = 7L),
  list(stage = "stage2", name = "week3_poisson_gp_off", from = "gp_off",
    family = 0L, week = 3L, shift = 1L),
  list(stage = "stage2", name = "week2_nb2_nonstationary_hold", from = "nonstationary_hold",
    od = 0.25, week = 2L),
  list(stage = "stage2", name = "week7_nb2_SE_length100_basis16", from = "SE_length100_basis16",
    od = 0.1, week = 7L, shift = 3L),
  list(stage = "stage2", name = "week7_nb2_empty_observations", from = "empty_cases",
    od = 0.25, week = 7L),
  # Stage 3: reporting-fraction scaling, fixed and estimated.
  list(stage = "stage3", name = "scale_fixed_poisson_matern32", from = "stationary_matern32",
    family = 0L, scale = 0.4),
  list(stage = "stage3", name = "scale_estimated_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25, scale = 1, frac_index = 1L,
    params = list(param(0, 1, 2L, 0.4, 0.05, qlogis(0.4)))),
  list(stage = "stage3", name = "scale_estimated_lognormal_gp_off", from = "gp_off",
    od = 0.25, scale = 1, frac_index = 1L,
    params = list(param(0, 1, 0L, log(0.3), 0.2, qlogis(0.3)))),
  # All three together with GP, breakpoints, reporting delay and NB2, in both
  # parameter orders.
  list(stage = "stage3", name = "all_matern32", from = "stationary_matern32",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.25)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.4)))),
  list(stage = "stage3", name = "all_reversed_nonstationary_hold", from = "nonstationary_hold",
    week = 7L, shift = 2L, scale = 1, od_index = 2L, frac_index = 1L,
    params = list(param(0, 1, 0L, log(0.4), 0.1, qlogis(0.4)),
      param(0, Inf, 1L, 2, 8, log(0.25)))),
  list(stage = "stage3", name = "all_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))))
)

offsets_for <- function(n) {
  rest <- max(0L, n - 3L)
  list(
    original = rep(0, n),
    perturbed_a = c(0.037, -0.081, 0.051, 0.019 * (-1)^seq_len(rest) * -1)[seq_len(n)],
    perturbed_b = c(-0.059, 0.113, -0.043, 0.027 * (-1)^(seq_len(rest) + 1) * -1)[seq_len(n)]
  )
}

source_fixtures <- jsonlite::read_json(
  "inst/dev/rk/evidence/gp-covariance/fixtures.json", simplifyVector = FALSE
)$fixtures
by_name <- setNames(source_fixtures, vapply(source_fixtures, `[[`, "", "name"))
model <- readRDS(args[[1]])
selected <- Filter(function(item) item$stage %in% stages, plan)
stopifnot(length(selected) > 0L)
groups <- lapply(selected, function(item) {
  source_fixture <- by_name[[item$from]]
  stopifnot(!is.null(source_fixture))
  d <- with_observation_defaults(canonical(source_fixture$data))
  d$observation_family <- if (is.null(item$family)) 1L else item$family
  if (!is.null(item$od)) d$reporting_overdispersion <- item$od
  if (!is.null(item$weight)) d$obs_weight <- item$weight
  ps <- item$params
  d$params_lower <- vapply(ps, `[[`, 0, "lower")
  d$params_upper <- vapply(ps, `[[`, 0, "upper")
  d$prior_dist <- vapply(ps, `[[`, 0L, "dist")
  d$prior_dist_params <- as.numeric(unlist(lapply(ps, function(p) c(p$a, p$b))))
  d$overdispersion_index <- if (is.null(item$od_index)) 0L else item$od_index
  d$week_effect <- if (is.null(item$week)) 1L else item$week
  d$day_of_week <- week_days(d$n_time, d$week_effect,
    if (is.null(item$shift)) 0L else item$shift)
  d$obs_scale <- !is.null(item$scale)
  if (d$obs_scale) d$fraction_observed <- item$scale
  d$fraction_index <- if (is.null(item$frac_index)) 0L else item$frac_index
  y0 <- if (d$week_effect > 1L) seq(-0.3, 0.25, length.out = d$week_effect - 1L) else numeric()
  q0 <- c(as.numeric(unlist(source_fixture$q)), vapply(ps, `[[`, 0, "u"), y0)
  evaluator <- rstan::sampling(model,
    data = observation_stan_data(d), chains = 0, refresh = 0
  )
  stopifnot(length(evaluator@sim$samples) == 0L)
  map_parameters <- function(q) {
    as.numeric(rstan::unconstrain_pars(evaluator, observation_stan_parameters(q, d)))
  }
  u0 <- map_parameters(q0)
  stopifnot(length(u0) == length(q0))
  # Each RK coordinate must move exactly one Stan coordinate by the same
  # amount: this checks the permutation and that every transform, the simplex
  # included, is Stan's own.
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
    oracle <- observation_reference(q, d)
    u <- numeric(length(q))
    u[rk_to_stan] <- q
    mapping_error <- max(abs(map_parameters(q)[rk_to_stan] - q))
    stopifnot(mapping_error < 1e-8)
    stan_value <- rstan::log_prob(evaluator, u, adjust_transform = TRUE)
    stan_jacobian <- stan_value - rstan::log_prob(evaluator, u, adjust_transform = FALSE)
    stan_gradient <- as.numeric(rstan::grad_log_prob(evaluator, u,
      adjust_transform = TRUE
    ))[rk_to_stan]
    stopifnot(is.finite(stan_value), all(is.finite(stan_gradient)))
    list(
      point = label, q = q,
      oracle_log_density = oracle$log_density,
      oracle_log_prior = oracle$log_prior,
      oracle_transform_log_jacobian = oracle$transform_log_jacobian,
      oracle_fd_gradient = fourth_order_gradient(function(p) {
        observation_reference(p, d)$log_density
      }, q),
      stan_value = as.numeric(stan_value), stan_gradient = stan_gradient,
      stan_transform_log_jacobian = as.numeric(stan_jacobian),
      mapping_abs_error = mapping_error,
      predicted_stan_minus_finite_newton =
        predicted_stan_minus_finite_newton(q, d)
    )
  })
  stan_minus_oracle <- vapply(points, function(p) {
    p$stan_value - p$oracle_log_density
  }, numeric(1))
  jacobian_error <- max(vapply(points, function(p) {
    abs(p$stan_transform_log_jacobian - p$oracle_transform_log_jacobian)
  }, numeric(1)))
  spread <- max(abs(stan_minus_oracle - stan_minus_oracle[1]))
  cat(item$name, ": Stan-minus-oracle spread ", spread,
    ", transform Jacobian error ", jacobian_error, "\n", sep = "")
  list(
    stage = item$stage, name = item$name, source_fixture = item$from, data = d,
    rk_to_stan = rk_to_stan, stan_minus_oracle = stan_minus_oracle,
    stan_minus_oracle_spread = spread, transform_jacobian_abs_error = jacobian_error,
    points = points
  )
})
spread <- max(vapply(groups, `[[`, 0, "stan_minus_oracle_spread"))
jacobian <- max(vapply(groups, `[[`, 0, "transform_jacobian_abs_error"))
jsonlite::write_json(
  list(
    sampler_chains = 0L, stages = stages, reference_model = normalizePath(args[[1]]),
    reference_model_md5 = unname(tools::md5sum(args[[1]])),
    source_commit = "5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c",
    oracle = paste(
      "observation-params/reference.R on the gp-covariance latent oracle;",
      "fourth-order centred differences, step 1e-4"
    ),
    stan_mapping = paste(
      "observation-params/reference.R upstream data (params, ids, week effect,",
      "obs_scale); permutation and transforms verified by perturbation"
    ),
    transformed_output = "Not run: constrain_pars() would run generated quantities.",
    rstan = as.character(packageVersion("rstan")),
    StanHeaders = as.character(packageVersion("StanHeaders")),
    stan_minus_oracle_max_spread = spread,
    transform_jacobian_max_abs_error = jacobian, groups = groups
  ),
  file.path(args[[2]], "reference.json"),
  auto_unbox = TRUE, pretty = TRUE, digits = 17
)
stopifnot(spread < 1e-9, jacobian < 1e-10)
cat("Evaluated", sum(vapply(groups, function(g) length(g$points), 1L)),
  "points in", length(groups), "groups; zero sampler chains\n")
