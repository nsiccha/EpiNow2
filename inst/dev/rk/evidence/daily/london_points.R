# EpiNow2's model of London's first t days, for each t in FIRST..LAST: the
# Stan data estimate_infections() writes for the series cut to its first t days
# (captured before fitting, as package/builder_points.R does), and Stan's log
# density and gradient at a few of EpiNow2's initial points. No sampling.
#
# The options are those of the London retrospective configuration that the
# daily-update research used: rt_opts(rw = 7), gp_opts(basis_prop = 1), the
# example generation time, incubation period and reporting delay, reporting
# scale Normal(0.4, 0.1), no truncation and no forecast.
#
# package/program_points.R converts the result to the compiled program's
# coordinates, for check_london.R.
# Usage: Rscript london_points.R CASES.csv FIRST LAST OUTPUT.rds [POINTS]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 4:5)
suppressPackageStartupMessages({
  library(EpiNow2)
  library(data.table)
})
days <- seq(as.integer(args[2]), as.integer(args[3]))
n_points <- if (length(args) == 5) as.integer(args[5]) else 2L
model <- getFromNamespace("stanmodels", "EpiNow2")$estimate_infections

all_cases <- fread(args[1])
all_cases[, date := as.Date(date)]
stopifnot(!anyDuplicated(all_cases$date), all(diff(all_cases$date) == 1))

capture <- function(cases) {
  intercept <- function(stan, data, init, ...) {
    stop(structure(
      list(message = "captured", call = NULL, data = data, init = init),
      class = c("rk_capture", "error", "condition")
    ))
  }
  testthat::with_mocked_bindings(
    tryCatch(
      estimate_infections(cases,
        generation_time = gt_opts(example_generation_time),
        delays = delay_opts(example_incubation_period +
          example_reporting_delay),
        rt = rt_opts(rw = 7), gp = gp_opts(basis_prop = 1),
        obs = obs_opts(scale = Normal(0.4, 0.1)),
        forecast = forecast_opts(horizon = 0), verbose = FALSE
      ),
      rk_capture = function(e) list(data = e$data, init = e$init)
    ),
    fit_estimate_model = intercept, .package = "EpiNow2"
  )
}

# Stan's unconstrained point from one of EpiNow2's initial values, with the
# random-walk steps and the day-of-week effect moved off their initial
# values so the points differ in every block.
stan_point <- function(fit, init) {
  if (length(init$day_of_week_simplex) > 1) {
    w <- rgamma(length(init$day_of_week_simplex), 10)
    init$day_of_week_simplex <- as.array(w / sum(w))
  }
  if (length(init$bp_effects)) {
    init$bp_sd <- as.array(abs(rnorm(1, 0, 0.1)) + 0.01)
    init$bp_effects <- as.array(rnorm(length(init$bp_effects), 0, 0.01))
  }
  u <- as.vector(rstan::unconstrain_pars(fit, init))
  list(
    stan_q = u,
    stan_value = rstan::log_prob(fit, u, adjust_transform = TRUE),
    stan_gradient = as.vector(rstan::grad_log_prob(fit, u,
      adjust_transform = TRUE
    ))
  )
}

set.seed(20261209)
groups <- lapply(setNames(days, paste0("day", days)), function(t) {
  captured <- capture(all_cases[seq_len(t)])
  fit <- rstan::sampling(model, data = captured$data, chains = 0, refresh = 0)
  points <- list()
  while (length(points) < n_points) {
    p <- try(stan_point(fit, captured$init()), silent = TRUE)
    if (!inherits(p, "try-error") && is.finite(p$stan_value) &&
      all(is.finite(p$stan_gradient))) {
      points[[length(points) + 1]] <- p
    }
  }
  list(
    t = t, stan_data = captured$data,
    data = list(delay_params_sample = numeric()), points = points
  )
})
saveRDS(groups, args[4])
cat("LONDON_POINTS", range(days), "points per day", n_points, "\n")
