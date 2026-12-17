# Convert the recorded Stan points to the compiled programs' coordinates, which
# R/rk.R takes: each point gains `unconstrained`, and `program_value` and
# `program_gradient`, Stan's log density and gradient there.
#
# The programs order the coordinates differently, and with estimate_r = 1 two
# of them are other functions of Stan's: R0, the first day's reproduction
# number within its prior's bounds, replaces the mean R_mean of log R, and a
# weekly step is divided by the steps' scale. Both are computed from Stan
# alone, so the comparison stays independent of the compiled code: R0 is the
# first entry of Stan's `R`, whose derivatives come from a five-point
# difference.
# Each group also gains `model`, the model EpiNow2 assembled its data for.
# Usage: Rscript program_points.R POINTS.rds OUTPUT.rds
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
suppressPackageStartupMessages(library(EpiNow2))
prepare <- getFromNamespace(".rk_prepare", "EpiNow2")
models <- getFromNamespace("stanmodels", "EpiNow2")

model_of <- function(stan_data) {
  if (!is.null(stan_data$estimate_r)) {
    "estimate_infections"
  } else if (!is.null(stan_data$obs_sets)) {
    "estimate_truncation"
  } else {
    "estimate_secondary"
  }
}

# The positions of consecutive blocks of the given lengths.
block_positions <- function(lengths) {
  split(seq_len(sum(lengths)), factor(rep(names(lengths), lengths),
    levels = names(lengths)
  ))
}

# For each coordinate of the program, its position in Stan's point.
program_order <- function(s, inputs, infections) {
  delays <- c(
    delay_params = s$delay_params_length,
    delay_np_est_raw = s$delay_np_est_length
  )
  # The truncation model has no day-of-week effect.
  week <- c(day_of_week_simplex = max(s$week_effect, 1L) - 1L)
  at <- block_positions(if (infections) {
    c(
      params = s$n_params_variable,
      eta = if (s$fixed != 0L) 0L else s$M * (1L + (s$gp_type == 1L)),
      R_mean = s$estimate_r, initial_infections = s$estimate_r,
      bp_sd = as.integer(s$bp_n > 0L), bp_effects = s$bp_n, delays, week
    )
  } else {
    c(delays, week, params = s$n_params_variable)
  })
  if (infections && s$estimate_r == 0L) {
    # Back-calculation leaves Stan's breakpoint coordinates unused.
    at$unused_bp_sd <- at$bp_sd
    at$bp_sd <- at$bp_effects <- integer()
  }
  positions <- c(inputs$dp_free_pos, inputs$dp_pos_pos, inputs$dp_flat_pos)
  list(at = at, order = c(
    at$day_of_week_simplex, at$delay_params[positions], at$delay_np_est_raw,
    at$params, at$R_mean, at$initial_infections, at$bp_sd, at$eta,
    at$bp_effects
  ))
}

# The log of Stan's first R at a point, and its derivatives.
log_first_R <- function(evaluator, q) {
  value <- function(x) {
    log(rstan::constrain_pars(evaluator, x)$R[[1L]])
  }
  h <- 1e-3
  list(value = value(q), gradient = vapply(seq_along(q), function(k) {
    step <- replace(numeric(length(q)), k, h)
    (8 * (value(q + step) - value(q - step)) -
      (value(q + 2 * step) - value(q - 2 * step))) / (12 * h)
  }, 0))
}

# The program's coordinate of R0 = exp(log_R0) in (lower, upper); the log of
# R0's derivative in it; and how both move with log R0.
bounded_R0 <- function(log_R0, lower, upper) {
  R0 <- exp(log_R0)
  above <- if (is.finite(lower)) R0 - lower else 1
  below <- if (is.finite(upper)) upper - R0 else 1
  sides <- c(is.finite(lower), is.finite(upper))
  list(
    coordinate = if (all(sides)) {
      log(above / below)
    } else if (sides[1]) {
      log(above)
    } else if (sides[2]) {
      log(below)
    } else {
      R0
    },
    log_slope = log(above) + log(below) -
      if (all(sides)) log(upper - lower) else 0,
    d_coordinate = if (all(sides)) {
      R0 / above + R0 / below
    } else if (sides[1]) {
      R0 / above
    } else if (sides[2]) {
      -R0 / below
    } else {
      R0
    },
    d_log_slope = sides[1] * R0 / above - sides[2] * R0 / below
  )
}

convert_point <- function(point, map, s, evaluator) {
  at <- map$at
  q <- point$stan_q
  value <- point$stan_value
  gradient <- point$stan_gradient
  u <- q
  if (length(at$unused_bp_sd) > 0L) {
    # Stan's flat coordinate for the unused scale adds its own log Jacobian.
    value <- value - q[at$unused_bp_sd]
  }
  if (length(at$R_mean) > 0L) {
    # Stan's density = the program's + log |d program point / d Stan point|.
    log_R0 <- log_first_R(evaluator, q)
    R0 <- bounded_R0(log_R0$value, s$init_lower[1], s$init_upper[1])
    u[at$R_mean] <- R0$coordinate
    value <- value - (log_R0$value - R0$log_slope)
    gradient <- gradient - (1 - R0$d_log_slope) * log_R0$gradient
    if (length(at$bp_sd) > 0L) {
      scale <- exp(q[at$bp_sd])
      u[at$bp_effects] <- q[at$bp_effects] / scale
      value <- value + s$bp_n * q[at$bp_sd]
      gradient[at$bp_sd] <- gradient[at$bp_sd] + s$bp_n
    }
    mean_gradient <- gradient[at$R_mean]
    gradient <- gradient - mean_gradient * log_R0$gradient
    gradient[at$R_mean] <- mean_gradient / R0$d_coordinate
    if (length(at$bp_sd) > 0L) {
      gradient[at$bp_effects] <- scale * gradient[at$bp_effects]
      gradient[at$bp_sd] <- gradient[at$bp_sd] +
        sum(u[at$bp_effects] * gradient[at$bp_effects])
    }
  }
  point$unconstrained <- u[map$order]
  point$program_value <- value
  point$program_gradient <- gradient[map$order]
  point
}

groups <- readRDS(args[[1]])
for (name in names(groups)) {
  group <- groups[[name]]
  s <- group$stan_data
  model <- model_of(s)
  infections <- model == "estimate_infections"
  prepared <- prepare(s, as.numeric(group$data$delay_params_sample), model)
  map <- program_order(s, prepared$inputs, infections)
  evaluator <- if (infections && s$estimate_r == 1L) {
    rstan::sampling(models$estimate_infections,
      data = s, chains = 0, refresh = 0
    )
  }
  groups[[name]]$model <- model
  groups[[name]]$points <- lapply(
    group$points, convert_point, map, s, evaluator
  )
  cat("converted", name, "coordinates", length(map$order), "\n")
}
saveRDS(groups, args[[2]])
