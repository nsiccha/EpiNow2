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
here <- dirname(sub("^--file=", "", grep("^--file=", commandArgs(FALSE),
  value = TRUE
)[1]))
source(file.path(here, "stan_coordinates.R"))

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
    u <- program_values(q, map, s, log_R0$value)
    value <- value - (log_R0$value - R0$log_slope)
    gradient <- gradient - (1 - R0$d_log_slope) * log_R0$gradient
    if (length(at$bp_sd) > 0L) {
      scale <- exp(q[at$bp_sd])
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
