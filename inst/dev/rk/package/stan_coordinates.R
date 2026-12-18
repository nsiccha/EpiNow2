# Stan's points in the compiled programs' coordinates: which model EpiNow2
# assembled the data for, where each of Stan's blocks sits, and R0, the
# program's coordinate that replaces Stan's R_mean. program_points.R and
# evidence/daily/check_london.R source this file.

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

# Stan's point q in the program's values, still in Stan's order (`map$order`
# puts them in the program's): R_mean replaced by R0's coordinate, from
# log_R0, the log of Stan's first R at q, and each weekly step divided by the
# steps' scale.
program_values <- function(q, map, s, log_R0) {
  at <- map$at
  u <- q
  if (length(at$R_mean) > 0L) {
    u[at$R_mean] <- bounded_R0(
      log_R0, s$init_lower[1], s$init_upper[1]
    )$coordinate
    if (length(at$bp_sd) > 0L) {
      u[at$bp_effects] <- q[at$bp_effects] / exp(q[at$bp_sd])
    }
  }
  u
}
