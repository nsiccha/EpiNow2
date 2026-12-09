# Points for the RK simulation cuts of the two estimating models, against
# upstream's simulate_infections.stan and simulate_secondary.stan. Each
# configuration's draws of the given values are the estimating model's
# constrained values at three points around its initial values (rstan
# constrain_pars, zero chains); the third draw replaces R, or the primary,
# by a scenario of its own, as forecast_infections(R = ...) and
# forecast_secondary(primary = ...) do. The R oracle (reference.R) computes
# every draw, and upstream's value is checked against it to 1e-10.
#
# - simulate_infections: upstream's value is simulate_infections.stan's own
#   deterministic output (infections, reports, r) from one Fixed_param
#   iteration of that program, which has no parameters, as
#   simulate_infections() and forecast_infections() run it; no sampler moves
#   and report_rng's draw is not read. Each configuration runs with
#   initial_as_scale 1 (forecast_infections) and 0 (simulate_infections).
#   The nonparametric delays are the data's delay_np_pmf, which is what that
#   program reads.
# - simulate_secondary returns only report_rng's draws. Its upstream value is
#   estimate_secondary.stan's transformed `secondary` at the same values and
#   data with accumulation off, at the posterior nonparametric delays: that
#   program carries a cumulative series from the observations through day t,
#   so it is the simulation's value at horizon 0, and at any horizon for a
#   series that is not cumulative. Each configuration runs with horizon 0
#   and 7; at horizon 7 a cumulative series is checked against the oracle
#   only.
# Usage (from the worktree root):
#   Rscript inst/dev/rk/evidence/simulations/make_points.R OUTPUT_RDS \
#     SECONDARY_STAGE.rds...
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 2L)
suppressPackageStartupMessages(library(EpiNow2))
suppressPackageStartupMessages(library(distspec))
source("inst/dev/rk/evidence/simulations/reference.R")
stanmodels <- getFromNamespace("stanmodels", "EpiNow2")

capture <- function(options) {
  intercept <- function(stan, data, init, ...) {
    stop(structure(
      list(
        message = "captured before fitting", call = NULL,
        data = data, init = init
      ),
      class = c("rk_builder_capture", "error", "condition")
    ))
  }
  testthat::with_mocked_bindings(
    tryCatch(do.call(estimate_infections, options),
      rk_builder_capture = function(e) list(data = e$data, init = e$init)
    ),
    fit_estimate_model = intercept, .package = "EpiNow2"
  )
}
gap <- function(a, b) {
  a <- as.numeric(a)
  b <- as.numeric(b)
  stopifnot(length(a) == length(b))
  both <- is.nan(a) & is.nan(b)
  if (any(is.nan(a) != is.nan(b))) return(Inf)
  if (all(both)) return(0)
  max(abs(a - b)[!both] / pmax(1, abs(b[!both])))
}
check <- function(name, what, value, tolerance = 1e-10) {
  if (!(value < tolerance)) {
    stop(name, ": the oracle's ", what, " differs from upstream's by ", value)
  }
  value
}
by_row <- function(draws, field) {
  rows <- lapply(draws, function(d) as.numeric(d[[field]]))
  matrix(unlist(rows), nrow = length(rows), byrow = TRUE)
}
results <- list()

cases <- data.table::data.table(
  date = as.Date("2020-03-01") + 0:34,
  confirm = rep(c(10L, 12L, 13L, 15L, 11L), 7)
)
plain_gt <- gt_opts(NonParametric(c(0, 0.3, 0.5, 0.2)))
mixed_gt <- gt_opts(NonParametric(c(0, 0.4, 0.6)) + LogNormal(
  meanlog = Normal(0.6, 0.08), sdlog = Normal(0.4, 0.04), max = 5
))
mixed_delay <- delay_opts(Gamma(
  shape = Normal(2, 0.1), rate = Normal(1, 0.05), max = 7
) + NonParametric(c(0.3, 0.5, 0.2)))
base <- list(
  data = cases, generation_time = plain_gt,
  delays = delay_opts(NonParametric(c(0.2, 0.5, 0.3))),
  truncation = trunc_opts(),
  rt = rt_opts(
    prior = LogNormal(meanlog = log(1.1), sdlog = 0.3), future = "project"
  ),
  gp = gp_opts(basis_prop = 0.2, boundary_scale = 1.5),
  obs = obs_opts(family = "poisson", week_effect = FALSE),
  forecast = forecast_opts(horizon = 4), verbose = FALSE
)
infection_plans <- list(
  poisson_plain = list(),
  negbin_scaled_week = list(
    obs = obs_opts(
      dispersion = Gamma(2, 10), scale = Normal(0.6, 0.03, max = 1)
    )
  ),
  population_all = list(
    rt = rt_opts(prior = Gamma(4, 3), pop = Fixed(5000), pop_period = "all"),
    generation_time = mixed_gt, delays = mixed_delay,
    truncation = trunc_opts(NonParametric(c(0.4, 0.3, 0.2, 0.1))),
    obs = obs_opts(scale = Fixed(0.6))
  ),
  population_forecast_estimated = list(
    rt = rt_opts(
      prior = Normal(1.1, 0.2, max = 3),
      pop = LogNormal(meanlog = log(5000), sdlog = 0.1),
      future = "latest", growth_method = "infectiousness"
    ),
    generation_time = mixed_gt, delays = mixed_delay,
    truncation = trunc_opts(LogNormal(
      meanlog = Normal(0.5, 0.05), sdlog = Normal(0.3, 0.03), max = 4
    ) + NonParametric(Dirichlet(prior = c(0.5, 0.3, 0.2), concentration = 15))),
    obs = obs_opts(dispersion = Gamma(2, 10), week_length = 3)
  ),
  estimated_nonparametric = list(
    generation_time = gt_opts(NonParametric(Dirichlet(
      prior = c(0, 0.3, 0.5, 0.2), concentration = 20
    ))),
    delays = delay_opts(NonParametric(Dirichlet(
      prior = c(0.2, 0.5, 0.3), concentration = 15
    ))),
    obs = obs_opts(dispersion = Fixed(0.2), scale = Fixed(0.6))
  ),
  # Upstream's gt_opts() refuses a Weibull, but its Stan models take one
  # (primarycensored's dist_id 3, shape and scale): the gamma's Stan data
  # with delay_dist 3.
  weibull_generation = list(
    generation_time = gt_opts(Gamma(
      shape = Normal(2, 0.1), rate = Normal(1.5, 0.1), max = 6
    )),
    stan_data = function(s) {
      s$delay_dist[] <- 3L
      s
    }
  )
)
for (i in seq_along(infection_plans)) {
  name <- names(infection_plans)[i]
  plan <- infection_plans[[i]]
  edit <- plan$stan_data
  plan$stan_data <- NULL
  options <- base
  options[names(plan)] <- plan
  options$data <- data.table::copy(options$data)
  captured <- capture(options)
  s <- captured$data
  if (!is.null(edit)) s <- edit(s)
  stopifnot(s$estimate_r == 1L)
  set.seed(5100 + i)
  initial <- captured$init()
  initial$R_mean <- array(1.1)
  initial$initial_infections <- array(log(12))
  evaluator <- rstan::sampling(stanmodels$estimate_infections, data = s,
    chains = 0, refresh = 0)
  u <- as.numeric(rstan::unconstrain_pars(evaluator, initial))
  draws <- lapply(1:3, function(k) {
    at <- u + c(0, -0.03, 0.04)[k] * sin(seq_along(u))
    # constrain_pars also evaluates generated quantities in this RStan API;
    # only parameters and transformed parameters are kept. No chain runs.
    set.seed(6100 + i)
    value <- rstan::constrain_pars(evaluator, at)
    R <- as.numeric(value$R)
    if (k == 3L) R <- R * (1 + 0.25 * sin(seq_along(R) / 3))
    list(
      R = R, initial_infections = as.numeric(value$initial_infections),
      params = as.numeric(value$params),
      delay_params = as.numeric(value$delay_params),
      delay_np_pmf = as.numeric(s$delay_np_pmf),
      day_of_week_simplex = if (s$week_effect > 1) {
        as.numeric(value$day_of_week_simplex)
      } else 1
    )
  })
  for (flag in c(1L, 0L)) {
    simulation <- c(list(
      n = length(draws), initial_as_scale = flag, R = by_row(draws, "R"),
      initial_infections = by_row(draws, "initial_infections"),
      day_of_week_simplex = by_row(draws, "day_of_week_simplex"),
      delay_params = by_row(draws, "delay_params"),
      params = by_row(draws, "params")
    ), s)
    run <- rstan::sampling(stanmodels$simulate_infections, data = simulation,
      algorithm = "Fixed_param", chains = 1, iter = 1, warmup = 0,
      refresh = 0, seed = 1)
    out <- rstan::extract(run)
    label <- paste0(name, "_scale", flag)
    worst <- c(infections = 0, reports = 0, r = 0)
    for (k in seq_along(draws)) {
      oracle <- simulate_infections_reference(s, draws[[k]], flag)
      upstream <- list(
        infections = out$infections[1, k, ], reports = out$reports[1, k, ],
        r = out$r[1, k, ]
      )
      for (field in names(worst)) {
        worst[field] <- max(worst[field], check(label, field,
          gap(oracle[[field]], upstream[[field]])))
      }
      draws[[k]]$upstream <- upstream
      draws[[k]]$oracle <- oracle
    }
    results[[label]] <- list(
      program = "epinow2", stan_data = s, initial_as_scale = flag,
      draws = lapply(draws, function(d) d)
    )
    saveRDS(results, args[1])
    cat(sprintf("%-38s days %d draws %d infections %.1e reports %.1e r %.1e\n",
      label, length(draws[[1]]$R), length(draws), worst[["infections"]],
      worst[["reports"]], worst[["r"]]))
  }
}

for (path in args[-1]) {
  groups <- readRDS(path)
  for (name in names(groups)) {
    s <- groups[[name]]$stan_data
    evaluator <- rstan::sampling(stanmodels$estimate_secondary, data = s,
      chains = 0, refresh = 0)
    draws <- lapply(seq_along(groups[[name]]$points), function(k) {
      set.seed(7100 + k)
      value <- rstan::constrain_pars(evaluator,
        groups[[name]]$points[[k]]$stan_q)
      primary <- as.numeric(s$primary)
      if (k == 3L) primary <- primary * (1 + 0.2 * sin(seq_along(primary) / 4))
      list(
        primary = primary, params = as.numeric(value$params),
        delay_params = as.numeric(value$delay_params),
        delay_np_pmf = as.numeric(value$delay_np_pmf_use),
        day_of_week_simplex = if (s$week_effect > 1) {
          as.numeric(value$day_of_week_simplex)
        } else 1,
        value = value
      )
    })
    for (horizon in c(0L, 7L)) {
      label <- paste0(name, "_horizon", horizon)
      against_upstream <- horizon == 0L || s$cumulative == 0L
      worst <- 0
      for (k in seq_along(draws)) {
        oracle <- simulate_secondary_reference(s, draws[[k]], horizon)
        upstream <- NULL
        if (against_upstream) {
          d <- s
          d$primary <- draws[[k]]$primary
          d$any_accumulate <- 0L
          d$accumulate[] <- 0L
          at <- rstan::sampling(stanmodels$estimate_secondary, data = d,
            chains = 0, refresh = 0)
          u <- rstan::unconstrain_pars(at, draws[[k]]$value[c(
            "delay_params", "delay_np_est_raw", "day_of_week_simplex",
            "params"
          )])
          set.seed(8100 + k)
          upstream <- list(
            secondary = rstan::constrain_pars(at, u)$secondary
          )
          worst <- max(worst, check(label, "secondary",
            gap(oracle$secondary, upstream$secondary)))
        }
        draws[[k]]$upstream <- upstream
        draws[[k]]$oracle <- oracle
      }
      results[[label]] <- list(
        program = "epinow2_secondary", stan_data = s, horizon = horizon,
        draws = lapply(draws, function(d) d[names(d) != "value"])
      )
      saveRDS(results, args[1])
      cat(sprintf("%-38s days %d draws %d secondary %s\n", label, s$t,
        length(draws), if (against_upstream) sprintf("%.1e", worst) else
          "oracle only"))
    }
  }
}
cat("SIMULATION_POINTS_PASS groups", length(results), "fits 0\n")
