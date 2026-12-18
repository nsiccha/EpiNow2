# Installed-package checks of the compiled model; no compilation, sampler,
# chain or fit. evidence/rkppl/check_compiled.R checks the installed entries
# at the reference points; this file checks the private R interface.
#
# 1. The entries stay private.
# 2. At points of real estimate_infections configurations, built by the
#    package's own builders (builder_points.R, attribute_builders.R,
#    program_points.R), the interface matches the package's Stan model: Stan
#    minus the density is constant per configuration (spread < 1e-9), the
#    gradient is within 5e-7 absolute and 2e-7 scaled of Stan's, both in the
#    program's coordinates, and the trajectories are within 1e-10 of Stan's
#    (R, infections, reports, obs_reports) or of the R oracle (R_adj, gen_R,
#    r).
# 3. The same at points of real estimate_secondary and estimate_truncation
#    configurations, built by the package's own builders
#    (evidence/{secondary,truncation}/make_points.R), with every trajectory
#    within 1e-10 of Stan's.
# 4. Malformed input is refused with an R error, after which the same call
#    gives the same result.
# 5. The daily carry on those configurations.
#
# Usage:
#   Rscript check_installed.R BUILDER_PROGRAM.rds OTHER_PROGRAM.rds...
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 2L)
suppressPackageStartupMessages(library(EpiNow2))
ns <- asNamespace("EpiNow2")
stopifnot(!any(grepl("^\\.rk_", getNamespaceExports("EpiNow2"))))
prepare <- get(".rk_prepare", ns)
log_prob <- get(".rk_log_prob", ns)
trajectories <- get(".rk_trajectories", ns)
bytes <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) {
  stopifnot(length(x) == length(y), identical(is.nan(x), is.nan(y)))
  defined <- !is.nan(y)
  max(c(0, abs(x[defined] - y[defined]) / (1 + abs(y[defined]))))
}

# 2. Builder configurations against the package's Stan model.
builders <- readRDS(args[[1]])
# Both sides differentiate the Newton steps taken by R_to_r().
check_gradient <- function(name, stan_gradient, gradient) {
  if (is.null(stan_gradient)) {
    stop("Missing Stan gradient for ", name, ". Recapture the points.")
  }
  stopifnot(
    is.numeric(stan_gradient), length(stan_gradient) == length(gradient)
  )
  error <- abs(stan_gradient - gradient)
  if (any(error > 5e-7) || any(error / (1 + abs(stan_gradient)) > 2e-7)) {
    stop("gradient differs from Stan: ", name)
  }
}
for (name in names(builders)) {
  group <- builders[[name]]
  prepared <- prepare(group$stan_data, group$data$delay_params_sample)
  kept <- bytes(prepared)
  offsets <- numeric()
  for (point in group$points) {
    u <- point$unconstrained
    result <- log_prob(prepared, u, gradient = TRUE)
    stopifnot(identical(log_prob(prepared, u), result$value))
    offsets <- c(offsets, point$program_value - result$value)
    check_gradient(name, point$program_gradient, result$gradient)
    paths <- trajectories(prepared, u)
    for (port in c("R", "infections", "reports", "obs_reports")) {
      if (scaled(paths[[port]], as.numeric(point$trajectories[[port]])) >
        1e-10) {
        stop(port, " differs from Stan: ", name)
      }
    }
    oracle <- point$oracle_trajectories
    # As in Stan, only a model that estimates Rt has an adjusted one.
    if (group$stan_data$estimate_r == 0L) oracle$R_adj <- numeric()
    for (port in c("R_adj", "gen_R", "r")) {
      if (scaled(paths[[port]], oracle[[port]]) > 1e-10) {
        stop(port, " differs from the oracle: ", name)
      }
    }
    stopifnot(
      identical(log_prob(prepared, u, gradient = TRUE), result),
      identical(trajectories(prepared, u), paths),
      identical(bytes(prepared), kept)
    )
  }
  spread <- diff(range(offsets))
  if (spread > 1e-9) {
    stop("Stan minus the density is not constant: ", name)
  }
  cat(
    "BUILDER_PACKAGE_PASS", name, length(group$points), "points spread",
    format(spread, digits = 3), "\n"
  )
}

# 3. The other models' builder configurations against the package's Stan
# models. `stan_paths` names each trajectory by Stan's quantity.
stan_paths <- list(
  estimate_secondary = c(secondary = "secondary"),
  estimate_truncation = c(
    truncation_cmf = "trunc_rev_cmf", trunc_obs = "trunc_obs",
    recon_obs = "recon_obs", pointwise = "log_lik"
  )
)
others <- do.call(c, lapply(args[-1], readRDS))
secondary <- Filter(function(g) g$model == "estimate_secondary", others)
# The models share configuration names, so the groups go by position.
for (i in seq_along(others)) {
  name <- names(others)[[i]]
  group <- others[[i]]
  model <- group$model
  prepared <- prepare(group$stan_data, model = model)
  kept <- bytes(prepared)
  offsets <- numeric()
  for (point in group$points) {
    u <- point$unconstrained
    result <- log_prob(prepared, u, gradient = TRUE)
    stopifnot(identical(log_prob(prepared, u), result$value))
    offsets <- c(offsets, point$program_value - result$value)
    check_gradient(name, point$program_gradient, result$gradient)
    paths <- trajectories(prepared, u)
    stopifnot(setequal(names(paths), names(stan_paths[[model]])))
    for (port in names(paths)) {
      expected <- as.numeric(point$stan_paths[[stan_paths[[model]][[port]]]])
      # Without a likelihood no count adds to the density.
      if (port == "pointwise" && group$stan_data$likelihood == 0) {
        expected <- 0 * expected
      }
      if (scaled(paths[[port]], expected) > 1e-10) {
        stop(port, " differs from Stan: ", name)
      }
    }
    stopifnot(
      identical(log_prob(prepared, u, gradient = TRUE), result),
      identical(trajectories(prepared, u), paths),
      identical(bytes(prepared), kept)
    )
  }
  spread <- diff(range(offsets))
  if (spread > 1e-9) {
    stop("Stan minus the density is not constant: ", name)
  }
  cat(
    "OTHER_PACKAGE_PASS", model, name, length(group$points), "points spread",
    format(spread, digits = 3), "\n"
  )
}

# 4. Malformed input.
group <- builders$matern32
upars <- group$points[[1]]$unconstrained
prepared <- prepare(group$stan_data, group$data$delay_params_sample)
expected <- log_prob(prepared, upars, gradient = TRUE)
refused <- function(expr) {
  caught <- tryCatch(
    {
      force(expr)
      FALSE
    },
    error = function(e) TRUE
  )
  stopifnot(
    caught,
    identical(log_prob(prepared, upars, gradient = TRUE), expected)
  )
}
# An entry ignores an input it does not take, so a case naming one would test
# nothing: the name must be one of the prepared inputs.
with_input <- function(name, value) {
  inputs <- prepared
  stopifnot(name %in% names(inputs$inputs))
  inputs$inputs[name] <- list(value)
  inputs
}
refused(log_prob(prepared, "wrong type"))
refused(log_prob(prepared, upars[-1]))
refused(log_prob(prepared, c(upars, 0)))
refused(log_prob(with_input("cases", integer()), upars))
refused(log_prob(with_input("gp_noise.spectrum", numeric()), upars))
refused(log_prob(with_input("week_effect", NA_integer_), upars))
refused(log_prob(with_input("gp_on", 2), upars))
refused(log_prob(with_input("n_centre", 1.5), upars))
refused(prepare(within(group$stan_data, M <- -1)))
refused(prepare(group$stan_data[setdiff(names(group$stan_data), "cases")]))
refused(prepare(within(group$stan_data, prior_dist[1] <- 7L)))
refused(trajectories(prepared, upars[-1]))
refused(trajectories(with_input("gp_noise.spectrum", numeric()), upars))
refused(prepare(group$stan_data, model = "estimate_secondary"))
refused(prepare(group$stan_data, model = "estimate_truncation"))
secondary_group <- secondary[[1]]
secondary_upars <- secondary_group$points[[1]]$unconstrained
secondary_prepared <- prepare(secondary_group$stan_data,
  model = "estimate_secondary"
)
refused(log_prob(secondary_prepared, secondary_upars[-1]))
refused(trajectories(secondary_prepared, secondary_upars, which = "R"))
refused(prepare(
  secondary_group$stan_data[setdiff(names(secondary_group$stan_data), "obs")],
  model = "estimate_secondary"
))
refused(prepare(secondary_group$stan_data, 1, model = "estimate_secondary"))
truncation_group <- others$lognormal_negbin
truncation_prepared <- prepare(truncation_group$stan_data,
  model = "estimate_truncation"
)
refused(log_prob(
  truncation_prepared, truncation_group$points[[1]]$unconstrained[-1]
))
refused(prepare(
  within(truncation_group$stan_data, obs <- obs[-1, ]),
  model = "estimate_truncation"
))
refused(prepare(
  within(truncation_group$stan_data, obs_dist[1] <- t),
  model = "estimate_truncation"
))
cat("BOUNDARY_RECOVERY_PASS 22 cases; fits 0 chains 0\n")

# 5. The daily carry.
coord_layout <- get(".rk_coordinate_layout", ns)
daily_n_new <- get(".rk_daily_carry_n_new", ns)
daily_carry <- get(".rk_daily_carry", ns)

prepare_group <- function(group, stan_data = group$stan_data) {
  prepare(stan_data, group$data$delay_params_sample)
}
for (name in names(builders)) {
  stopifnot(
    coord_layout(prepare_group(builders[[name]]))$n ==
      length(builders[[name]]$points[[1]]$unconstrained)
  )
}

# The same data with one day and one basis function more.
next_day <- function(s) {
  last <- function(x) x[length(x)]
  s$t <- s$t + 1L
  s$M <- s$M + 1L
  s$case_times <- c(s$case_times, max(s$case_times) + 1L)
  s$day_of_week <- c(
    s$day_of_week, (last(s$day_of_week) %% s$week_effect) + 1L
  )
  s$accumulate <- c(s$accumulate, 0L)
  for (field in c("cases", "breakpoints", "shifted_cases")) {
    s[[field]] <- c(s[[field]], last(s[[field]]))
  }
  s
}

# Onto the same day a carry changes nothing. Onto the next it keeps the mean
# of log R over the source's days, its proposal density follows from the
# source's, and its log Jacobian is that of the map by central differences.
# The initial Rt prior is unbounded above in matern32 and bounded in matern52.
check_carry <- function(name) {
  group <- builders[[name]]
  src <- prepare_group(group)
  dst <- prepare_group(group, next_day(group$stan_data))
  u <- group$points[[1]]$unconstrained
  same <- daily_carry(src, src, u, new_normals = numeric())
  stopifnot(
    daily_n_new(src, src) == 0L, daily_n_new(src, dst) == 1L,
    max(abs(same$unconstrained - u)) < 1e-12, same$log_new == 0,
    abs(same$p0 - log_prob(src, u)) < 1e-12
  )
  step <- daily_carry(src, dst, u, new_normals = 0.25)
  days <- seq_len(src$inputs$n_centre)
  mean_log_R <- function(prepared, point) {
    mean(log(trajectories(prepared, point, "R")$R[days]))
  }
  gap <- abs(mean_log_R(src, u) - mean_log_R(dst, step$unconstrained))
  carried <- function(x) {
    daily_carry(src, dst, x[seq_along(u)],
      new_normals = x[length(x)], lp_src = 0
    )$unconstrained
  }
  x <- c(u, 0.25)
  h <- 1e-5
  jacobian <- vapply(seq_along(x), function(k) {
    e <- replace(numeric(length(x)), k, h)
    (carried(x + e) - carried(x - e)) / (2 * h)
  }, x)
  log_det <- as.numeric(determinant(jacobian)$modulus)
  stopifnot(
    length(step$unconstrained) == coord_layout(dst)$n,
    is.finite(log_prob(dst, step$unconstrained)), gap < 1e-12,
    abs(step$p0 - (log_prob(src, u) + step$log_new - step$log_jacobian)) <
      1e-12,
    abs(log_det - step$log_jacobian) < 1e-6
  )
  cat(
    "DAILY_CARRY_PACKAGE_PASS", name, "mean_log_R_gap",
    format(gap, digits = 3), "log_jacobian",
    format(step$log_jacobian, digits = 6), "numeric",
    format(log_det, digits = 6), "\n"
  )
  refused(daily_carry(src, dst, u, new_normals = c(0.1, 0.2)))
}
check_carry("matern32")
check_carry("matern52")

# A disabled GP adds no coordinate; a periodic GP, another model and an
# earlier day are refused.
fixed <- prepare_group(builders$no_gp)
fixed_u <- builders$no_gp$points[[1]]$unconstrained
stopifnot(max(abs(
  daily_carry(fixed, fixed, fixed_u, numeric())$unconstrained - fixed_u
)) < 1e-12)
periodic <- prepare_group(builders$periodic)
periodic_u <- builders$periodic$points[[1]]$unconstrained
refused(daily_carry(periodic, periodic, periodic_u, numeric()))
refused(coord_layout(secondary_prepared))
refused(daily_n_new(
  prepare_group(builders$matern32, next_day(builders$matern32$stan_data)),
  prepare_group(builders$matern32)
))
cat("INSTALLED_CHECKS_PASS\n")
