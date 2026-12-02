# Fixed-point references for the delay layout of the shared model: composed
# nonparametric delays (stage 1), estimated nonparametric delays (stage 2),
# truncation (stage 3), accumulated reporting (stage 4), parametric delays
# (parametric1 to parametric4: lognormal, gamma, Weibull, mixed) and
# susceptible depletion (population1), back-calculation (backcalc1), and both
# with every earlier component (combined1), then the GP's alpha and rho through
# upstream's generic parameters (gpprior1), the R0 prior on R[1] (rtprior1)
# and the Matérn 1/2 and 5/2 kernels (matern1), then those with everything
# earlier (combined2), alone and together with the GP, breakpoints, NB2 and
# the observation components.
#
# Rscript inst/dev/rk/evidence/delays/make_reference.R \
#   CACHED_STAN_MODEL OUTPUT_DIRECTORY STAGE...
#
# Run from the EpiNow2 repository root. rstan::sampling(chains = 0) only
# builds the point evaluator: no chains, fits or Stan compilation. Never call
# constrain_pars(), which runs generated quantities in this rstan version.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 3L)
stages <- args[-(1:2)]
source("inst/dev/rk/evidence/delays/reference.R")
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
# combined-nb2-gp/make_reference.R. Not a derivative rule. Upstream R_to_r
# (inst/include/epinow2/R_to_r.hpp) differentiates the root implicitly in both
# of its inputs: dr/dR = S0 / (R S1) and dr/dp_k = exp(-r k) / S1. RK
# differentiates the finite Newton iteration instead. With estimated
# generation-time delays the growth rate depends on q through the PMF as well
# as through R, so both routes are compared: the implicit gradient over q
# against the finite iteration's (central differences of the oracle's growth).
predicted_stan_minus_finite_newton <- function(q, d, h = 1e-5) {
  # Back-calculation has no growth rate in its density.
  if (identical(as.integer(d$estimate_r), 0L)) return(numeric(length(q)))
  model <- delay_reference(q, d)
  pmf <- rev(model$gt_rev_pmf)
  lag <- seq_along(pmf) - 1L
  e <- exp(-model$growth * lag)
  s0 <- sum(pmf * e)
  s1 <- sum(pmf * e * lag)
  central <- function(f) {
    vapply(seq_along(q), function(j) {
      up <- down <- q
      up[j] <- up[j] + h
      down[j] <- down[j] - h
      (f(delay_reference(up, d)) - f(delay_reference(down, d))) / (2 * h)
    }, numeric(length(f(model))))
  }
  dlogR_dq <- central(function(m) m$log_R[1])
  dpmf_dq <- matrix(central(function(m) rev(m$gt_rev_pmf)), nrow = length(pmf))
  finite <- central(function(m) m$growth)
  implicit <- (s0 / s1) * dlogR_dq + colSums((e / s1) * dpmf_dq)
  density_at_growth <- function(growth) {
    isolated <- primary_rt_delay_reference
    cut <- new.env(parent = environment(isolated))
    cut$growth_reference <- function(...) growth
    environment(isolated) <- cut
    delay_reference(q, d, base = isolated)$log_density
  }
  dtarget <- (density_at_growth(model$growth + h) -
    density_at_growth(model$growth - h)) / (2 * h)
  dtarget * (implicit - finite)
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

# Composed delays: components (np), each delay type's component list (types),
# and the type ids of the generation time and the reporting delay (0 = none).
gt_a <- c(0, 0.3, 0.7); gt_b <- c(0.6, 0.4)
# The mixed parametric delays of parametric stage 4, reused by combined 1.
mixed_three <- list(
  list(dist = 1L, max = 6L, lower = c(-Inf, 0), mean = c(0.6, 0.4),
    sd = c(0.1, 0.05), weight = 1L, u = c(0.55, log(0.45))),
  list(dist = 2L, max = 8L, lower = c(0, 0), mean = c(2, 0.9),
    sd = c(0.2, 0.1), weight = 1L, u = log(c(2.1, 0.95))),
  list(dist = 3L, max = 5L, lower = c(0, 0), mean = c(1.5, 2),
    sd = c(0.1, 0.2), weight = 1L, u = log(c(1.4, 2.2))))
mixed_all_delays <- list(np = list(gt_a, gt_b, c(0.3, 0.3, 0.2, 0.1, 0.1)),
  types = list(c(1L, 2L, -1L), c(-2L, -3L), c(3L, -3L)), gt = 1L, rep = 2L, trunc = 3L)
mixed_all_estimated <- list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8))))
mixed_all_parametric <- list(
  list(dist = 1L, max = 6L, lower = c(-Inf, 0), mean = c(0.7, 0.5),
    sd = c(0.1, 0.1), weight = 1L, u = c(0.65, log(0.55))),
  list(dist = 2L, max = 10L, lower = c(0, 0), mean = c(4, 1.5),
    sd = c(0.4, 0.15), weight = 1L, u = log(c(3.8, 1.4))),
  list(dist = 3L, max = 5L, lower = c(0, 0), mean = c(1.8, 2.5),
    sd = c(0.2, 0.2), weight = 2L, u = log(c(1.9, 2.4))))
plan <- list(
  list(stage = "stage1", name = "gt2_rep2_nb2_matern32", from = "stationary_matern32", od = 0.25,
    delays = list(np = list(gt_a, gt_b, c(0.2, 0.5, 0.3), c(0.5, 0.5)),
      types = list(c(1L, 2L), c(3L, 4L)), gt = 1L, rep = 2L)),
  list(stage = "stage1", name = "rep3_poisson_gp_off", from = "gp_off", family = 0L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.4, 0.6), c(0.7, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, c(2L, 3L, 4L)), gt = 1L, rep = 2L)),
  list(stage = "stage1", name = "no_reporting_nb2_SE", from = "SE_stationary_matern32", od = 0.25,
    delays = list(np = list(gt_a, gt_b), types = list(c(1L, 2L)), gt = 1L, rep = 0L)),
  list(stage = "stage1", name = "shared_component_nb2_hold", from = "nonstationary_hold", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.5, 0.5)),
      types = list(1L, c(2L, 2L)), gt = 1L, rep = 2L)),
  list(stage = "stage1", name = "types_reversed_unit_nb2_more_basis", from = "more_basis", od = 0.25,
    delays = list(np = list(1, c(0.2, 0.5, 0.3), gt_a, gt_b),
      types = list(c(1L, 2L), c(3L, 4L)), gt = 2L, rep = 1L)),
  list(stage = "stage1", name = "all_composed_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.2, 0.5, 0.3), c(0.3, 0.4, 0.3)),
      types = list(c(1L, 2L), c(3L, 4L)), gt = 1L, rep = 2L)),
  # Stage 2: estimated nonparametric delays (positions are in delay_np_pmf).
  list(stage = "stage2", name = "est_gt_nb2_matern32", from = "stationary_matern32", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L), gt = 1L, rep = 2L),
    estimated = list(list(pos = 2:4, alpha = c(2, 5, 3), u = log(c(1.8, 5.2, 2.9))))),
  list(stage = "stage2", name = "est_reporting_poisson_gp_off", from = "gp_off", family = 0L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L), gt = 1L, rep = 2L),
    estimated = list(list(pos = 5:7, alpha = c(4, 8, 6), u = log(c(3.5, 8.4, 5.6))))),
  list(stage = "stage2", name = "est_both_composed_nb2_SE", from = "SE_stationary_matern32", od = 0.25,
    delays = list(np = list(gt_a, gt_b, c(0.2, 0.5, 0.3), c(0.5, 0.5)),
      types = list(c(1L, 2L), c(3L, 4L)), gt = 1L, rep = 2L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(2.7, 7.6))),
      list(pos = 6:8, alpha = c(2, 5, 3), u = log(c(2.2, 4.6, 3.1))))),
  list(stage = "stage2", name = "est_shared_partial_nb2_hold", from = "nonstationary_hold", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.4, 0.6, 0)),
      types = list(1L, c(2L, 2L)), gt = 1L, rep = 2L),
    estimated = list(list(pos = 5:6, alpha = c(2, 2), u = log(c(0.9, 1.3))))),
  list(stage = "stage2", name = "all_estimated_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.2, 0.5, 0.3), c(0.3, 0.4, 0.3)),
      types = list(c(1L, 2L), c(3L, 4L)), gt = 1L, rep = 2L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8))),
      list(pos = 6:8, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8))))),
  # Stage 3: truncation of the observed window (the first n_centre days).
  list(stage = "stage3", name = "trunc_nb2_matern32", from = "stationary_matern32", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3), c(0.5, 0.3, 0.2)),
      types = list(1L, 2L, 3L), gt = 1L, rep = 2L, trunc = 3L)),
  list(stage = "stage3", name = "trunc_composed_poisson_gp_off", from = "gp_off", family = 0L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3), c(0.6, 0.4), c(0.5, 0.3, 0.2)),
      types = list(1L, 2L, c(3L, 4L)), gt = 1L, rep = 2L, trunc = 3L)),
  list(stage = "stage3", name = "trunc_no_reporting_nb2_SE", from = "SE_stationary_matern32", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.7, 0.2, 0.1)),
      types = list(1L, 2L), gt = 1L, rep = 0L, trunc = 2L)),
  list(stage = "stage3", name = "trunc_longer_than_window_short_series", from = "one_basis_short_series",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3), c(0.4, 0.3, 0.2, 0.1)),
      types = list(1L, 2L, 3L), gt = 1L, rep = 2L, trunc = 3L)),
  list(stage = "stage3", name = "trunc_estimated_nb2_hold", from = "nonstationary_hold", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3), c(0.5, 0.3, 0.2)),
      types = list(1L, 2L, 3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 8:10, alpha = c(3, 2, 1), u = log(c(2.6, 1.7, 1.2))))),
  list(stage = "stage3", name = "all_truncated_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.2, 0.5, 0.3), c(0.3, 0.4, 0.3), c(0.3, 0.3, 0.2, 0.1, 0.1)),
      types = list(c(1L, 2L), c(3L, 4L), 5L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8))),
      list(pos = 6:8, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8))))),
  # Stage 4: accumulated reporting within the observed window.
  list(stage = "stage4", name = "accumulate3_nb2_matern32", from = "stationary_matern32", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L), gt = 1L, rep = 2L),
    accumulate = list(every = 3L)),
  list(stage = "stage4", name = "accumulate2_truncated_poisson_gp_off", from = "gp_off", family = 0L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3), c(0.5, 0.3, 0.2)),
      types = list(1L, 2L, 3L), gt = 1L, rep = 2L, trunc = 3L),
    accumulate = list(every = 2L, shift = 1L)),
  list(stage = "stage4", name = "accumulate7_week_estimated_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25, week = 7L, shift = 2L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L), gt = 1L, rep = 2L),
    estimated = list(list(pos = 5:7, alpha = c(4, 8, 6), u = log(c(3.5, 8.4, 5.6)))),
    accumulate = list(every = 4L)),
  list(stage = "stage4", name = "all_accumulated_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.2, 0.5, 0.3), c(0.3, 0.4, 0.3), c(0.3, 0.3, 0.2, 0.1, 0.1)),
      types = list(c(1L, 2L), c(3L, 4L), 5L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8))),
      list(pos = 6:8, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8)))),
    accumulate = list(every = 7L, shift = 3L)),
  # Parametric 1: lognormal delays (meanlog unbounded, sdlog > 0).
  list(stage = "parametric1", name = "lognormal_reporting_nb2_matern32", from = "stationary_matern32",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)), types = list(1L, -1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 1L, max = 8L, lower = c(-Inf, 0), mean = c(1.0, 0.5),
      sd = c(0.1, 0.05), weight = 1L, u = c(0.95, log(0.55))))),
  list(stage = "parametric1", name = "lognormal_generation_poisson_gp_off", from = "gp_off",
    family = 0L,
    delays = list(np = list(c(0.2, 0.5, 0.3)), types = list(-1L, 1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 1L, max = 10L, lower = c(-Inf, 0), mean = c(1.2, 0.4),
      sd = c(0.15, 0.05), weight = 1L, u = c(1.1, log(0.45))))),
  list(stage = "parametric1", name = "lognormal_truncation_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L, -1L), gt = 1L, rep = 2L, trunc = 3L),
    parametric = list(list(dist = 1L, max = 6L, lower = c(-Inf, 0), mean = c(0.4, 0.6),
      sd = c(0.2, 0.1), weight = 1L, u = c(0.5, log(0.7))))),
  list(stage = "parametric1", name = "lognormal_fixed_sd_weight2_nb2_hold", from = "nonstationary_hold",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)), types = list(1L, -1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 1L, max = 7L, lower = c(-Inf, 0), mean = c(0.8, 0.5),
      sd = c(0.2, 0), weight = 2L, u = c(0.7, log(0.5))))),
  list(stage = "parametric1", name = "lognormal_all_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.3, 0.3, 0.2, 0.1, 0.1)),
      types = list(c(1L, 2L), -1L, 3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8)))),
    parametric = list(list(dist = 1L, max = 12L, lower = c(-Inf, 0), mean = c(1.3, 0.5),
      sd = c(0.1, 0.1), weight = 1L, u = c(1.25, log(0.55)))),
    accumulate = list(every = 7L, shift = 3L)),
  # Parametric 2: gamma delays (shape > 0, rate > 0).
  list(stage = "parametric2", name = "gamma_reporting_nb2_matern32", from = "stationary_matern32",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)), types = list(1L, -1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 2L, max = 10L, lower = c(0, 0), mean = c(2.5, 0.8),
      sd = c(0.3, 0.1), weight = 1L, u = log(c(2.4, 0.85))))),
  list(stage = "parametric2", name = "gamma_generation_poisson_gp_off", from = "gp_off",
    family = 0L,
    delays = list(np = list(c(0.2, 0.5, 0.3)), types = list(-1L, 1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 2L, max = 10L, lower = c(0, 0), mean = c(3, 1.2),
      sd = c(0.2, 0.1), weight = 1L, u = log(c(3.2, 1.1))))),
  list(stage = "parametric2", name = "gamma_truncation_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L, -1L), gt = 1L, rep = 2L, trunc = 3L),
    parametric = list(list(dist = 2L, max = 6L, lower = c(0, 0), mean = c(1.5, 1),
      sd = c(0.2, 0.1), weight = 1L, u = log(c(1.6, 0.9))))),
  list(stage = "parametric2", name = "gamma_small_shape_fixed_rate_weight2_nb2_hold",
    from = "nonstationary_hold", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)), types = list(1L, -1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 2L, max = 7L, lower = c(0, 0), mean = c(0.8, 0.5),
      sd = c(0.1, 0), weight = 2L, u = log(c(0.7, 0.45))))),
  list(stage = "parametric2", name = "gamma_large_shape_all_SE_length100_basis16",
    from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.3, 0.3, 0.2, 0.1, 0.1)),
      types = list(c(1L, 2L), -1L, 3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8)))),
    parametric = list(list(dist = 2L, max = 12L, lower = c(0, 0), mean = c(20, 5),
      sd = c(2, 0.5), weight = 1L, u = log(c(19.5, 4.8)))),
    accumulate = list(every = 7L, shift = 3L)),
  # Parametric 3: Weibull delays (shape > 0, scale > 0). Shapes 0.5 and 2 make
  # 1 + 1/shape an integer and a half-integer.
  list(stage = "parametric3", name = "weibull_reporting_nb2_matern32", from = "stationary_matern32",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)), types = list(1L, -1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 3L, max = 10L, lower = c(0, 0), mean = c(1.8, 4),
      sd = c(0.2, 0.3), weight = 1L, u = log(c(1.7, 4.2))))),
  list(stage = "parametric3", name = "weibull_generation_poisson_gp_off", from = "gp_off",
    family = 0L,
    delays = list(np = list(c(0.2, 0.5, 0.3)), types = list(-1L, 1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 3L, max = 10L, lower = c(0, 0), mean = c(2.3, 5),
      sd = c(0.2, 0.3), weight = 1L, u = log(c(2, 5.3))))),
  list(stage = "parametric3", name = "weibull_truncation_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.2, 0.5, 0.3)),
      types = list(1L, 2L, -1L), gt = 1L, rep = 2L, trunc = 3L),
    parametric = list(list(dist = 3L, max = 6L, lower = c(0, 0), mean = c(1.2, 2),
      sd = c(0.1, 0.2), weight = 1L, u = log(c(1.3, 2.1))))),
  list(stage = "parametric3", name = "weibull_small_shape_fixed_scale_weight2_nb2_hold",
    from = "nonstationary_hold", od = 0.25,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)), types = list(1L, -1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 3L, max = 7L, lower = c(0, 0), mean = c(0.6, 3),
      sd = c(0.1, 0), weight = 2L, u = log(c(0.5, 3))))),
  # Stan's gradient is not a reference here: reverse-mode gamma_p returns a
  # zero derivative whenever x / a > 10 (stan/math/rev/fun/gamma_p.hpp), and
  # at shape 5.8 and scale 7.2 the Weibull's last days reach x / a = 16.6
  # with 1 - P = 6.7e-9. The tail's tiny PMF increments amplify the dropped
  # derivative. The gradient is checked against finite differences instead.
  list(stage = "parametric3", name = "weibull_large_shape_all_SE_length100_basis16",
    from = "SE_length100_basis16",
    stan_gradient_exception = "Stan Math gamma_p: zero reverse-mode derivative for x / a > 10",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(gt_a, gt_b, c(0.3, 0.3, 0.2, 0.1, 0.1)),
      types = list(c(1L, 2L), -1L, 3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 2:3, alpha = c(3, 7), u = log(c(3.1, 6.8)))),
    parametric = list(list(dist = 3L, max = 12L, lower = c(0, 0), mean = c(6, 7),
      sd = c(0.5, 0.5), weight = 1L, u = log(c(5.8, 7.2)))),
    accumulate = list(every = 7L, shift = 3L)),
  # Parametric 4: parametric and nonparametric components mixed in one delay
  # type, several families in one model, a parametric delay shared between
  # types and repeated within one, estimated nonparametric components, and no
  # breakpoints.
  list(stage = "parametric4", name = "mixed_three_families_nb2_matern32",
    from = "stationary_matern32", od = 0.25,
    delays = list(np = list(gt_a, c(0.2, 0.5, 0.3)),
      types = list(c(1L, -1L), c(-2L, 2L), -3L), gt = 1L, rep = 2L, trunc = 3L),
    parametric = mixed_three),
  list(stage = "parametric4", name = "mixed_shared_parametric_poisson_gp_off", from = "gp_off",
    family = 0L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)),
      types = list(1L, c(-1L, -1L), -1L), gt = 1L, rep = 2L, trunc = 3L),
    parametric = list(list(dist = 2L, max = 5L, lower = c(0, 0), mean = c(1.5, 1.2),
      sd = c(0.2, 0.1), weight = 1L, u = log(c(1.4, 1.3))))),
  # Stan's gradient is not a reference here either: the Weibull (shape 2.2,
  # scale 1.4, delay_max 4) reaches x / a = 11.3 at its last day, past
  # gamma_p's zero-derivative cutoff (see weibull_large_shape_all_...).
  list(stage = "parametric4", name = "mixed_estimated_weights_nb2_hold",
    from = "nonstationary_hold", od = 0.25,
    stan_gradient_exception = "Stan Math gamma_p: zero reverse-mode derivative for x / a > 10",
    delays = list(np = list(c(0, 0.2, 0.5, 0.3), c(0.3, 0.4, 0.3)),
      types = list(c(1L, -1L), c(2L, -2L)), gt = 1L, rep = 2L),
    estimated = list(list(pos = 5:7, alpha = c(3, 4, 3), u = log(c(2.8, 4.3, 3.1)))),
    parametric = list(
      list(dist = 3L, max = 4L, lower = c(0, 0), mean = c(2, 1.5),
        sd = c(0.2, 0.1), weight = 1L, u = log(c(2.2, 1.4))),
      list(dist = 1L, max = 6L, lower = c(-Inf, 0), mean = c(0.9, 0.5),
        sd = c(0.1, 0), weight = 2L, u = c(0.85, log(0.5))))),
  list(stage = "parametric4", name = "mixed_no_breakpoints_nb2", from = "no_breakpoints",
    od = 0.25,
    delays = list(np = list(c(0.2, 0.5, 0.3)), types = list(-1L, c(1L, -2L)), gt = 1L, rep = 2L),
    parametric = list(
      list(dist = 2L, max = 7L, lower = c(0, 0), mean = c(2.5, 1),
        sd = c(0.2, 0.1), weight = 1L, u = log(c(2.6, 1.1))),
      list(dist = 1L, max = 5L, lower = c(-Inf, 0), mean = c(0.5, 0.5),
        sd = c(0.1, 0.05), weight = 1L, u = c(0.45, log(0.5))))),
  list(stage = "parametric4", name = "mixed_all_SE_length100_basis16",
    from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = mixed_all_delays, estimated = mixed_all_estimated,
    parametric = mixed_all_parametric,
    accumulate = list(every = 7L, shift = 3L)),
  # Population 1: susceptible depletion in the renewal (use_pop 1 or 2),
  # with pop fixed (value) or estimated (index into params), its floor and,
  # for use_pop 1, the future_time days on which depletion applies.
  list(stage = "population1", name = "pop_all_poisson_gp_off", from = "gp_off", family = 0L,
    pop = list(use = 2L, value = 600, floor = 1)),
  list(stage = "population1", name = "pop_forecast_into_window_nb2_matern32",
    from = "stationary_matern32", od = 0.25,
    pop = list(use = 1L, value = 400, floor = 1, future = 8L)),
  list(stage = "population1", name = "pop_estimated_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25, params = list(param(0, Inf, 0L, log(500), 0.2, log(480))),
    pop = list(use = 2L, value = 0, floor = 1, index = 1L)),
  # The cumulative infections pass pop - pop_floor, so later days take the
  # floor (and no gradient with respect to pop) and earlier days do not.
  list(stage = "population1", name = "pop_floor_reached_nb2_hold", from = "nonstationary_hold",
    od = 0.25, pop = list(use = 2L, value = 150, floor = 20)),
  list(stage = "population1", name = "pop_all_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45)),
      param(0, Inf, 0L, log(40000), 0.1, log(38000))),
    pop = list(use = 2L, value = 0, floor = 1, index = 3L)),
  # Back-calculation 1: estimate_r = 0, infections from shifted_cases and the
  # GP noise (backcalc_prior 0 noise only, 1 shifted cases times the noise, 2 a
  # random walk; without the GP, the shifted cases). The R_mean and initial
  # infection coordinates are dropped, and with keep_breakpoints FALSE the
  # breakpoints too, as upstream's rt = NULL does. gen_R reads a generation
  # time rebuilt from delay_params_sample (the draws of normal_lb_rng
  # upstream); growth is the growth_method of the growth-rate cut.
  list(stage = "backcalc1", name = "backcalc_fixed_nb2_estimated_dispersion", from = "gp_off",
    od_index = 1L, params = list(param(0, Inf, 2L, 0, 0.25, log(0.1))),
    backcalc = list(prior = 0L, window = 0L, growth = 0L)),
  list(stage = "backcalc1", name = "backcalc_noise_only_nb2_matern32", from = "stationary_matern32",
    od = 0.25, backcalc = list(prior = 0L, window = 1L, growth = 0L)),
  list(stage = "backcalc1", name = "backcalc_shifted_cases_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25, backcalc = list(prior = 1L, window = 3L, growth = 1L)),
  list(stage = "backcalc1", name = "backcalc_random_walk_poisson_more_basis", from = "more_basis",
    family = 0L, backcalc = list(prior = 2L, window = 1L, growth = 1L)),
  list(stage = "backcalc1", name = "backcalc_breakpoints_nb2_matern32", from = "stationary_matern32",
    od = 0.25, backcalc = list(prior = 1L, window = 0L, growth = 0L, keep_breakpoints = TRUE)),
  list(stage = "backcalc1", name = "backcalc_parametric_gt_SE_length100_basis16",
    from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = list(np = list(c(0.2, 0.5, 0.3)), types = list(-1L, 1L), gt = 1L, rep = 2L),
    parametric = list(list(dist = 2L, max = 8L, lower = c(0, 0), mean = c(3, 1.2),
      sd = c(0.3, 0.1), weight = 1L, u = log(c(2.9, 1.1)))),
    backcalc = list(prior = 1L, window = 3L, growth = 1L, sample = c(3.2, 1.15))),
  # The growth-rate cut on the Rt path, with the infectiousness method.
  list(stage = "backcalc1", name = "renewal_growth_infectiousness_nb2_matern32",
    from = "stationary_matern32", od = 0.25, growth = 1L),
  # Combined 1: population adjustment and back-calculation each with every
  # landed component: nonparametric and parametric delays mixed in a type,
  # estimated nonparametric components, truncation, accumulation and, in the
  # 100-day configurations, the observation components.
  list(stage = "combined1", name = "population_mixed_three_families_nb2_matern32",
    from = "stationary_matern32", od = 0.25,
    delays = list(np = list(gt_a, c(0.2, 0.5, 0.3)),
      types = list(c(1L, -1L), c(-2L, 2L), -3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 4:6, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8)))),
    parametric = mixed_three,
    accumulate = list(every = 3L),
    pop = list(use = 2L, value = 500, floor = 1)),
  list(stage = "combined1", name = "population_forecast_shared_parametric_poisson_gp_off",
    from = "gp_off", family = 0L,
    delays = list(np = list(c(0, 0.2, 0.5, 0.3)),
      types = list(1L, c(-1L, -1L), -1L), gt = 1L, rep = 2L, trunc = 3L),
    parametric = list(list(dist = 2L, max = 5L, lower = c(0, 0), mean = c(1.5, 1.2),
      sd = c(0.2, 0.1), weight = 1L, u = log(c(1.4, 1.3)))),
    accumulate = list(every = 2L, shift = 1L),
    pop = list(use = 1L, value = 400, floor = 1, future = 8L)),
  list(stage = "combined1", name = "population_mixed_all_SE_length100_basis16",
    from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45)),
      param(0, Inf, 0L, log(40000), 0.1, log(38000))),
    delays = mixed_all_delays, estimated = mixed_all_estimated,
    parametric = mixed_all_parametric, accumulate = list(every = 7L, shift = 3L),
    pop = list(use = 2L, value = 0, floor = 1, index = 3L)),
  list(stage = "combined1", name = "backcalc_mixed_three_families_nb2_matern32",
    from = "stationary_matern32", od = 0.25,
    delays = list(np = list(gt_a, c(0.2, 0.5, 0.3)),
      types = list(c(1L, -1L), c(-2L, 2L), -3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 4:6, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8)))),
    parametric = mixed_three,
    accumulate = list(every = 3L),
    backcalc = list(prior = 1L, window = 1L, growth = 1L,
      sample = c(0.62, 0.42, 2.05, 0.92, 1.45, 2.1))),
  list(stage = "combined1", name = "backcalc_random_walk_mixed_all_SE_length100_basis16",
    from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    delays = mixed_all_delays, estimated = mixed_all_estimated,
    parametric = mixed_all_parametric, accumulate = list(every = 7L, shift = 3L),
    backcalc = list(prior = 2L, window = 3L, growth = 0L,
      sample = c(0.68, 0.52, 4.1, 1.45, 1.75, 2.45))),
  # GP prior 1: alpha and rho each estimated, with bounds and one of
  # upstream's prior families (prior = its two parameters, u = the
  # unconstrained coordinate), or fixed at a value without a prior.
  list(stage = "gpprior1", name = "alpha_gamma_rho_normal_bounded_nb2_matern32",
    from = "stationary_matern32", od = 0.25,
    gp = list(alpha = list(dist = 1L, prior = c(2, 10), lower = 0, upper = Inf, u = log(0.18)),
      rho = list(dist = 2L, prior = c(7, 3), lower = 1, upper = 20, u = qlogis(5 / 19)))),
  list(stage = "gpprior1", name = "alpha_lognormal_bounded_rho_gamma_nb2_SE",
    from = "SE_stationary_matern32", od = 0.25,
    gp = list(alpha = list(dist = 0L, prior = c(log(0.1), 0.5), lower = 0, upper = 0.5,
        u = qlogis(0.15 / 0.5)),
      rho = list(dist = 1L, prior = c(4, 0.6), lower = 0, upper = Inf, u = log(6)))),
  list(stage = "gpprior1", name = "alpha_fixed_rho_lognormal_nb2_hold", from = "nonstationary_hold",
    od = 0.25, gp = list(alpha = list(value = 0.12))),
  list(stage = "gpprior1", name = "rho_fixed_alpha_normal_poisson_more_basis", from = "more_basis",
    family = 0L, gp = list(rho = list(value = 6))),
  list(stage = "gpprior1", name = "both_fixed_nb2_matern32", from = "stationary_matern32",
    od = 0.25, gp = list(alpha = list(value = 0.15), rho = list(value = 5))),
  list(stage = "gpprior1", name = "gp_priors_all_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    gp = list(alpha = list(dist = 1L, prior = c(3, 150), lower = 0, upper = Inf, u = log(0.02)),
      rho = list(dist = 0L, prior = c(log(20), 0.3), lower = 2, upper = 60,
        u = qlogis(19 / 58)))),
  # R0 prior 1: upstream's init_priors_lp on R[1], with each family (prior =
  # its two parameters, as rt_meanlog and rt_sdlog) and truncation bounds.
  list(stage = "rtprior1", name = "rt_gamma_prior_nb2_matern32", from = "stationary_matern32",
    od = 0.25, rt = list(dist = 1L, prior = c(8, 7), lower = 0, upper = Inf)),
  list(stage = "rtprior1", name = "rt_normal_prior_bounded_nb2_SE", from = "SE_stationary_matern32",
    od = 0.25, rt = list(dist = 2L, prior = c(1.1, 0.3), lower = 0, upper = 3)),
  list(stage = "rtprior1", name = "rt_lognormal_bounded_poisson_gp_off", from = "gp_off",
    family = 0L, rt = list(dist = 0L, prior = c(log(1.1), 0.4), lower = 0.5, upper = 2)),
  list(stage = "rtprior1", name = "rt_normal_lower_bound_nb2_hold", from = "nonstationary_hold",
    od = 0.25, rt = list(dist = 2L, prior = c(1.3, 0.4), lower = 0.9, upper = Inf)),
  list(stage = "rtprior1", name = "rt_priors_all_SE_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    rt = list(dist = 1L, prior = c(10, 9), lower = 0, upper = 5)),
  # Matérn 1: upstream's gp_type 2 with nu 0.5 and 2.5, each with the
  # stationary GP and the increment form.
  list(stage = "matern1", name = "matern12_stationary_nb2", from = "stationary_matern32",
    od = 0.25, kernel = list(type = 2L, nu = 0.5)),
  list(stage = "matern1", name = "matern52_stationary_poisson_more_basis", from = "more_basis",
    family = 0L, kernel = list(type = 2L, nu = 2.5)),
  list(stage = "matern1", name = "matern12_increment_nb2_hold", from = "nonstationary_hold",
    od = 0.25, kernel = list(type = 2L, nu = 0.5)),
  list(stage = "matern1", name = "matern52_increment_nb2_no_breakpoints",
    from = "nonstationary_no_breakpoints", od = 0.25, kernel = list(type = 2L, nu = 2.5)),
  list(stage = "matern1", name = "matern52_all_length100_basis16", from = "SE_length100_basis16",
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    kernel = list(type = 2L, nu = 2.5)),
  # Combined 2: the generic GP and R0 priors and the Matérn kernels together
  # with population adjustment, back-calculation, mixed delays, estimated
  # components, truncation, accumulation and the observation components.
  list(stage = "combined2", name = "priors_population_matern12_mixed_nb2",
    from = "stationary_matern32", od = 0.25, kernel = list(type = 2L, nu = 0.5),
    gp = list(alpha = list(dist = 1L, prior = c(2, 10), lower = 0, upper = Inf, u = log(0.18)),
      rho = list(dist = 2L, prior = c(7, 3), lower = 1, upper = 20, u = qlogis(5 / 19))),
    rt = list(dist = 1L, prior = c(8, 7), lower = 0, upper = Inf),
    delays = list(np = list(gt_a, c(0.2, 0.5, 0.3)),
      types = list(c(1L, -1L), c(-2L, 2L), -3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 4:6, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8)))),
    parametric = mixed_three, accumulate = list(every = 3L),
    pop = list(use = 2L, value = 500, floor = 1)),
  list(stage = "combined2", name = "priors_population_forecast_SE_length100_basis16",
    from = "SE_length100_basis16", kernel = list(type = 0L, nu = 1.5),
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45)),
      param(0, Inf, 0L, log(40000), 0.1, log(38000))),
    gp = list(alpha = list(value = 0.02),
      rho = list(dist = 0L, prior = c(log(20), 0.3), lower = 2, upper = 60,
        u = qlogis(19 / 58))),
    rt = list(dist = 2L, prior = c(1.1, 0.3), lower = 0, upper = 3),
    delays = mixed_all_delays, estimated = mixed_all_estimated,
    parametric = mixed_all_parametric, accumulate = list(every = 7L, shift = 3L),
    pop = list(use = 1L, value = 0, floor = 1, index = 3L, future = 30L)),
  list(stage = "combined2", name = "priors_backcalc_random_walk_matern52_length100_basis16",
    from = "SE_length100_basis16", kernel = list(type = 2L, nu = 2.5),
    week = 7L, scale = 1, od_index = 1L, frac_index = 2L,
    params = list(param(0, Inf, 2L, 0, 0.25, log(0.1)),
      param(0, 1, 2L, 0.4, 0.05, qlogis(0.45))),
    gp = list(alpha = list(dist = 0L, prior = c(log(0.02), 0.5), lower = 0, upper = 0.5,
        u = qlogis(0.02 / 0.5)),
      rho = list(dist = 1L, prior = c(4, 0.2), lower = 0, upper = Inf, u = log(20))),
    delays = mixed_all_delays, estimated = mixed_all_estimated,
    parametric = mixed_all_parametric, accumulate = list(every = 7L, shift = 3L),
    backcalc = list(prior = 2L, window = 3L, growth = 1L,
      sample = c(0.68, 0.52, 4.1, 1.45, 1.75, 2.45))),
  list(stage = "combined2", name = "priors_backcalc_rho_fixed_matern12_mixed_nb2",
    from = "stationary_matern32", od = 0.25, kernel = list(type = 2L, nu = 0.5),
    gp = list(rho = list(value = 6)),
    delays = list(np = list(gt_a, c(0.2, 0.5, 0.3)),
      types = list(c(1L, -1L), c(-2L, 2L), -3L), gt = 1L, rep = 2L, trunc = 3L),
    estimated = list(list(pos = 4:6, alpha = c(2, 5, 3), u = log(c(1.9, 5.3, 2.8)))),
    parametric = mixed_three, accumulate = list(every = 3L),
    backcalc = list(prior = 1L, window = 1L, growth = 0L,
      sample = c(0.62, 0.42, 2.05, 0.92, 1.45, 2.1))),
  # Periodic: both process forms, varying frequency, length scale and basis
  # size, including a high harmonic whose scaled Bessel value underflows.
  list(stage = "periodic1", name = "periodic_one_harmonic_poisson",
    from = "one_basis_short_series", family = 0L,
    kernel = list(type = 1L, nu = 1.5, w0 = 0.7)),
  list(stage = "periodic1", name = "periodic_short_scale_nb2",
    from = "stationary_matern32", od = 0.25,
    kernel = list(type = 1L, nu = 1.5, w0 = 2.3),
    gp = list(rho = list(dist = 0L, prior = c(log(1.2), 0.5),
      lower = 0, upper = Inf, u = log(1.2)))),
  list(stage = "periodic1", name = "periodic_stationary_poisson_basis12",
    from = "more_basis", family = 0L,
    kernel = list(type = 1L, nu = 1.5, w0 = 1)),
  list(stage = "periodic1", name = "periodic_increment_hold_nb2",
    from = "nonstationary_hold", od = 0.25,
    kernel = list(type = 1L, nu = 1.5, w0 = 3.1),
    gp = list(rho = list(dist = 0L, prior = c(log(20), 0.5),
      lower = 0, upper = 60, u = 0))),
  list(stage = "periodic1", name = "periodic_lower_scale_length100",
    from = "SE_length100_basis16", family = 0L,
    stan_value_exception = "Stan Math log Bessel accuracy at large arguments",
    stan_gradient_exception = "Stan Math log Bessel accuracy at large arguments",
    kernel = list(type = 1L, nu = 1.5, w0 = 4.2),
    gp = list(rho = list(dist = 0L, prior = c(log(20), 0.5),
      lower = 0, upper = 60, u = qlogis(0.25 / 60)))),
  list(stage = "periodic1", name = "periodic_upper_scale_underflow",
    from = "stationary_bounded", od = 0.25, expect_underflow = TRUE,
    kernel = list(type = 1L, nu = 1.5, w0 = 1.3, M = 128L),
    gp = list(rho = list(dist = 0L, prior = c(log(20), 0.5),
      lower = 0, upper = 60, u = qlogis(58 / 60)))),
  list(stage = "periodic1", name = "periodic_fixed_hyperparameters",
    from = "nonstationary_no_breakpoints", od = 0.25,
    kernel = list(type = 1L, nu = 1.5, w0 = 1.9, M = 8L),
    gp = list(alpha = list(value = 0.1), rho = list(value = 7)))
)

# Exercise the same mixed settings as combined2, changing only the kernel.
# This covers estimated mixed delays, population depletion and forecasting,
# generic priors, weekly effects, truncation, accumulation and back-calculation.
periodic_combinations <- list(
  list(from = "priors_population_matern12_mixed_nb2",
    name = "periodic_population_mixed_nb2", w0 = 0.9),
  list(from = "priors_population_forecast_SE_length100_basis16",
    name = "periodic_population_forecast_length100", w0 = 2.7),
  list(from = "priors_backcalc_random_walk_matern52_length100_basis16",
    name = "periodic_backcalc_random_walk_length100", w0 = 1.4),
  list(from = "priors_backcalc_rho_fixed_matern12_mixed_nb2",
    name = "periodic_backcalc_rho_fixed_mixed_nb2", w0 = 3.2)
)
plan <- c(plan, lapply(periodic_combinations, function(item) {
  source <- Filter(function(p) p$name == item$from, plan)
  stopifnot(length(source) == 1L)
  p <- source[[1]]
  p$stage <- "periodic2"
  p$name <- item$name
  p$kernel <- list(type = 1L, nu = 1.5, w0 = item$w0)
  p
}))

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
  d <- one_component_layout(d)
  if (!is.null(item$delays)) {
    parts <- item$delays$np
    d$delay_np_pmf <- as.numeric(unlist(parts))
    d$delay_np_pmf_groups <- as.integer(cumsum(c(1L, lengths(parts))))
    # A negative component id -k is parametric delay k (item$parametric[[k]]).
    ids <- as.integer(unlist(item$delays$types))
    d$delay_types_id <- abs(ids)
    d$delay_types_p <- as.integer(ids < 0L)
    d$delay_types_groups <- as.integer(cumsum(c(1L, lengths(item$delays$types))))
    d$delay_id_generation_time <- item$delays$gt
    d$delay_id_reporting <- item$delays$rep
    d$delay_id_truncation <- if (is.null(item$delays$trunc)) 0L else as.integer(item$delays$trunc)
  }
  # Accumulated reporting: cases are observed every `every` days (offset
  # `shift`), and each unobserved day's reports are accumulated into the next.
  if (!is.null(item$accumulate)) {
    every <- item$accumulate$every
    shift <- if (is.null(item$accumulate$shift)) 0L else item$accumulate$shift
    observed <- (seq_len(d$n_time) + shift) %% every == 0L
    keep <- observed[d$case_times]
    d$cases <- d$cases[keep]
    d$case_times <- d$case_times[keep]
    d$any_accumulate <- TRUE
    d$accumulate <- as.integer(!observed)
  }
  # Estimated delays: each entry gives the positions in delay_np_pmf, their
  # gamma shapes and the starting unconstrained (log raw) coordinates.
  est <- item$estimated
  d$delay_np_est_groups <- as.integer(cumsum(c(1L, vapply(est, function(e) length(e$pos), 1L))))
  d$delay_np_est_alpha <- as.numeric(unlist(lapply(est, `[[`, "alpha")))
  d$delay_np_est_pos <- as.integer(unlist(lapply(est, `[[`, "pos")))
  u_delay <- as.numeric(unlist(lapply(est, `[[`, "u")))
  # Parametric delays: family (1 lognormal, 2 gamma, 3 Weibull), delay_max,
  # per-parameter lower bounds, prior means and sds, the prior weight and the
  # starting unconstrained coordinates.
  par <- item$parametric
  d$delay_dist <- as.integer(vapply(par, `[[`, 0L, "dist"))
  d$delay_max <- as.integer(vapply(par, `[[`, 0L, "max"))
  d$delay_params_lower <- as.numeric(unlist(lapply(par, `[[`, "lower")))
  d$delay_params_mean <- as.numeric(unlist(lapply(par, `[[`, "mean")))
  d$delay_params_sd <- as.numeric(unlist(lapply(par, `[[`, "sd")))
  d$delay_params_groups <- as.integer(cumsum(c(1L, lengths(lapply(par, `[[`, "lower")))))
  d$delay_weight <- as.integer(vapply(par, `[[`, 0L, "weight"))
  u_params <- as.numeric(unlist(lapply(par, `[[`, "u")))
  for (k in seq_along(par)) {
    value <- delay_params_value(d, u_params)[d$delay_params_groups[k] + 0:1]
    closed <- parametric_pmf(par[[k]]$dist, value[1], value[2], par[[k]]$max)
    integrated <- parametric_pmf_by_integration(par[[k]]$dist, value[1], value[2], par[[k]]$max)
    stopifnot(max(abs(closed - integrated)) < 1e-9)
  }
  # Population adjustment: use_pop, the fixed pop (or its index in params),
  # the floor and future_time.
  if (!is.null(item$pop)) {
    d$use_pop <- item$pop$use
    d$pop <- item$pop$value
    d$pop_floor <- item$pop$floor
    d$future_time <- if (is.null(item$pop$future)) 0L else item$pop$future
    d$pop_index <- if (is.null(item$pop$index)) 0L else item$pop$index
  }
  # Back-calculation: shifted_cases as a smooth positive series around the
  # mean count, over every day including seeding.
  base_q <- as.numeric(unlist(source_fixture$q))
  if (!is.null(item$backcalc)) {
    days <- d$seeding_time + d$n_time
    d$estimate_r <- 0L
    d$backcalc_prior <- item$backcalc$prior
    d$shifted_cases <- mean(d$cases) * exp(0.03 * (seq_len(days) - days / 2)) *
      (1 + 0.2 * sin(seq_len(days) / 3))
    d$rt_half_window <- item$backcalc$window
    d$growth_method <- item$backcalc$growth
    if (!is.null(item$backcalc$sample)) d$delay_params_sample <- item$backcalc$sample
    base_q <- base_q[-(1:2)]
    if (!isTRUE(item$backcalc$keep_breakpoints) && d$bp_n > 0L) {
      base_q <- base_q[-seq_len(1L + d$bp_n)]
      d$bp_n <- 0L
      d$breakpoints <- rep(1L, d$n_time)
    }
  }
  if (!is.null(item$growth)) d$growth_method <- item$growth
  # The kernel: upstream's gp_type and nu, with 2M periodic coordinates.
  if (!is.null(item$kernel)) {
    d$gp_type <- item$kernel$type
    d$nu <- item$kernel$nu
    if (d$gp_type == 1L) {
      eta_at <- (if (identical(as.integer(d$estimate_r), 0L)) 0L else 2L) +
        (if (d$bp_n) 1L + d$bp_n else 0L) + 2L
      if (!is.null(item$kernel$M)) d$gp_M <- item$kernel$M
      d$w0 <- item$kernel$w0
      base_q <- c(head(base_q, eta_at),
        0.03 * cos(seq_len(2L * d$gp_M) / 3))
    }
  }
  # The R0 prior: family, its two parameters and the truncation bounds.
  if (!is.null(item$rt)) {
    d$rt_prior_dist <- item$rt$dist
    d$rt_meanlog <- item$rt$prior[1]
    d$rt_sdlog <- item$rt$prior[2]
    d$rt_prior_lower <- item$rt$lower
    d$rt_prior_upper <- item$rt$upper
  }
  # GP alpha and rho: an estimated one takes its family, prior parameters,
  # bounds and coordinate; a fixed one loses its coordinate.
  if (!is.null(item$gp)) {
    at <- (if (identical(as.integer(d$estimate_r), 0L)) 0L else 2L) +
      (if (d$bp_n) 1L + d$bp_n else 0L) + 1L
    drop <- integer()
    for (name in c("alpha", "rho")) {
      g <- item$gp[[name]]
      if (!is.null(g$value)) {
        d[[paste0(name, "_estimated")]] <- FALSE
        d[[paste0(name, "_value")]] <- g$value
        drop <- c(drop, at)
      } else if (!is.null(g)) {
        d[[paste0(name, "_prior_dist")]] <- g$dist
        d[[if (name == "alpha") "alpha_prior_mean" else "rho_prior_meanlog"]] <- g$prior[1]
        d[[if (name == "alpha") "alpha_prior_sd" else "rho_prior_sdlog"]] <- g$prior[2]
        d[[paste0(name, "_lower")]] <- g$lower
        d[[paste0(name, "_upper")]] <- g$upper
        base_q[at] <- g$u
      }
      at <- at + 1L
    }
    if (length(drop)) base_q <- base_q[-drop]
  }
  d <- with_delay_defaults(d)
  y0 <- if (d$week_effect > 1L) seq(-0.3, 0.25, length.out = d$week_effect - 1L) else numeric()
  q0 <- c(base_q, vapply(ps, `[[`, 0, "u"), y0, u_delay, u_params)
  evaluator <- rstan::sampling(model,
    data = delay_stan_data(d), chains = 0, refresh = 0
  )
  stopifnot(length(evaluator@sim$samples) == 0L)
  map_parameters <- function(q) {
    as.numeric(rstan::unconstrain_pars(evaluator, delay_stan_parameters(q, d)))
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
    oracle <- delay_reference(q, d)
    if (isTRUE(item$expect_underflow)) {
      stopifnot(any(oracle$gp_spectral == 0))
    }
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
    # With depletion: the oracle's infections and R_adj for the native WANT
    # check, and how close the susceptibles came to their floor (relative to
    # pop) on a depleting day, which says how far the point is from a tie.
    # With back-calculation or the growth-rate cut: the oracle's infections,
    # growth rate and gen_R.
    cuts <- c(
      if (d$gp_type == 1L) list(
        oracle_gp_spectral = oracle$gp_spectral,
        oracle_gp_noise = oracle$gp_noise),
      if (d$use_pop > 0L) list(
        oracle_infections = oracle$infections, oracle_R_adj = oracle$R_adj,
        susceptible_margin = oracle$susceptible_margin),
      if (item$stage %in%
          c("backcalc1", "combined1", "combined2", "periodic2")) list(
        oracle_infections = oracle$infections, oracle_r = oracle$r),
      if (d$estimate_r == 0L) list(oracle_gen_R = oracle$gen_R))
    cuts <- cuts[!duplicated(names(cuts))]
    c(list(
      point = label, q = q,
      oracle_log_density = oracle$log_density,
      oracle_log_prior = oracle$log_prior,
      oracle_transform_log_jacobian = oracle$transform_log_jacobian,
      oracle_fd_gradient = fourth_order_gradient(function(p) {
        delay_reference(p, d)$log_density
      }, q),
      stan_value = as.numeric(stan_value), stan_gradient = stan_gradient,
      stan_transform_log_jacobian = as.numeric(stan_jacobian),
      mapping_abs_error = mapping_error,
      predicted_stan_minus_finite_newton =
        predicted_stan_minus_finite_newton(q, d)
    ), cuts)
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
  group <- list(
    stage = item$stage, name = item$name, source_fixture = item$from, data = d,
    rk_to_stan = rk_to_stan, stan_minus_oracle = stan_minus_oracle,
    stan_minus_oracle_spread = spread, transform_jacobian_abs_error = jacobian_error,
    points = points
  )
  group$stan_gradient_exception <- item$stan_gradient_exception
  group$stan_value_exception <- item$stan_value_exception
  group
})
spread <- max(vapply(groups, `[[`, 0, "stan_minus_oracle_spread"))
checked_spread <- max(vapply(Filter(function(g) {
  is.null(g$stan_value_exception)
}, groups), `[[`, 0, "stan_minus_oracle_spread"))
jacobian <- max(vapply(groups, `[[`, 0, "transform_jacobian_abs_error"))
jsonlite::write_json(
  list(
    sampler_chains = 0L, stages = stages, reference_model = normalizePath(args[[1]]),
    reference_model_md5 = unname(tools::md5sum(args[[1]])),
    source_commit = "5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c",
    oracle = paste(
      "delays/reference.R: components composed by an outer-sum convolution, then",
      "the observation and gp-covariance oracles; fourth-order centred differences, step 1e-4"
    ),
    stan_mapping = paste(
      "delays/reference.R: the ragged nonparametric delay data passed to upstream as",
      "given; permutation and transforms verified by perturbation"
    ),
    transformed_output = "Not run: constrain_pars() would run generated quantities.",
    rstan = as.character(packageVersion("rstan")),
    StanHeaders = as.character(packageVersion("StanHeaders")),
    stan_minus_oracle_max_spread = spread,
    checked_stan_minus_oracle_max_spread = checked_spread,
    transform_jacobian_max_abs_error = jacobian, groups = groups
  ),
  file.path(args[[2]], "reference.json"),
  auto_unbox = TRUE, pretty = TRUE, digits = 17
)
stopifnot(checked_spread < 1e-9, jacobian < 1e-10)
cat("Evaluated", sum(vapply(groups, function(g) length(g$points), 1L)),
  "points in", length(groups), "groups; zero sampler chains\n")
