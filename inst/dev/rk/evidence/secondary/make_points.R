# Capture estimate_secondary's real data builders immediately before fitting,
# evaluate the installed package's upstream Stan model at points around its
# initial values with zero chains, and check the R oracle against it: the
# secondary trajectory to 1e-10, Stan minus the oracle constant per
# configuration (Stan's `~` drops constants), and Stan's gradient against the
# oracle's central differences.
# Usage (from the worktree root):
#   Rscript inst/dev/rk/evidence/secondary/make_points.R OUTPUT_RDS [STAGE]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 1:2)
stage <- if (length(args) == 2L) as.integer(args[2]) else 1L
suppressPackageStartupMessages(library(EpiNow2))
suppressPackageStartupMessages(library(distspec))
source("inst/dev/rk/evidence/secondary/reference.R")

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
    tryCatch(do.call(estimate_secondary, options),
      rk_builder_capture = function(e) list(data = e$data, init = e$init)
    ),
    fit_estimate_model = intercept, .package = "EpiNow2"
  )
}

days <- 42L
primary <- round(80 + 40 * sin(seq_len(days) / 6) + 3 * seq_len(days))
incidence <- data.table::data.table(
  date = as.Date("2020-04-01") + seq_len(days) - 1L,
  primary = primary,
  secondary = as.integer(round(0.3 * c(rep(primary[1], 3),
    primary[seq_len(days - 3L)]) + c(4, -3, 1, 0, 2, -5, 3)))
)
# Prevalence: occupancy that grows with admissions and falls with departures.
prevalence <- data.table::copy(incidence)
prevalence$secondary <- as.integer(round(
  250 + cumsum(0.3 * primary - 0.25 * c(rep(primary[1], 4),
    primary[seq_len(days - 4L)]))
))
# Occupancy that dips below the expected departures, so upstream's fmax(0, .)
# clamp in calculate_secondary is active on some days and not on others.
depletion <- data.table::copy(incidence)
depletion$secondary <- as.integer(round(70 + 45 * cos(seq_len(days) / 4)))
# Weekend days reported with the following Monday: accumulated, unobserved.
accumulated <- data.table::copy(incidence)
accumulated$accumulate <- weekdays(accumulated$date) %in%
  c("Saturday", "Sunday")
accumulated$secondary[accumulated$accumulate] <- NA_integer_
with_missing <- data.table::copy(incidence)
with_missing$secondary[c(3, 11, 12, 25, 40)] <- NA_integer_

lognormal_delay <- delay_opts(LogNormal(
  meanlog = Normal(1.2, 0.1), sdlog = Normal(0.5, 0.05), max = 8
))
fixed_delay <- delay_opts(NonParametric(c(0.1, 0.3, 0.4, 0.2)))
quiet <- function(...) obs_opts(week_effect = FALSE, ...)
base <- list(
  data = incidence, secondary = secondary_opts("incidence"),
  delays = lognormal_delay, truncation = trunc_opts(),
  obs = quiet(family = "poisson"), burn_in = 7, verbose = FALSE
)
stages <- list()
stages[[1]] <- list(
  incidence_poisson = list(),
  incidence_negbin_scaled = list(obs = quiet(
    scale = Normal(mean = 0.3, sd = 0.05)
  )),
  prevalence_negbin = list(
    data = prevalence, secondary = secondary_opts("prevalence"),
    delays = fixed_delay,
    obs = quiet(scale = Normal(mean = 0.3, sd = 0.05))
  ),
  no_delay_fixed_scale = list(
    delays = delay_opts(), obs = quiet(scale = Fixed(0.3))
  ),
  depletion_clamped = list(
    data = depletion, secondary = secondary_opts("prevalence"),
    obs = quiet(scale = Normal(mean = 0.3, sd = 0.05))
  ),
  current_only = list(
    secondary = secondary_opts("incidence", historic = 0, current = 1,
      primary_current_additive = 1
    ),
    obs = quiet(scale = Normal(mean = 0.3, sd = 0.05))
  ),
  # Subtracting the current primary is valid in upstream (secondary >= 0)
  # only when the first day's convolution is the scaled primary itself, so
  # without a reporting delay.
  current_subtracted = list(
    data = prevalence, delays = delay_opts(),
    secondary = secondary_opts("prevalence",
      primary_hist_additive = 1, primary_current_additive = 0
    ),
    obs = quiet(scale = Normal(mean = 0.3, sd = 0.05))
  ),
  missing_burn_in = list(
    data = with_missing, burn_in = 10,
    obs = quiet(scale = Normal(mean = 0.3, sd = 0.05))
  ),
  no_burn_in_no_likelihood = list(
    burn_in = 0, obs = quiet(likelihood = FALSE)
  )
)
scaled <- Normal(mean = 0.3, sd = 0.05)
gamma_delay <- Gamma(shape = Normal(3, 0.3), rate = Normal(1, 0.1), max = 10)
stages[[2]] <- list(
  week_effect = list(obs = obs_opts(scale = scaled)),
  week_effect_prevalence_poisson = list(
    data = prevalence, secondary = secondary_opts("prevalence"),
    delays = fixed_delay, obs = obs_opts(family = "poisson", scale = scaled)
  ),
  truncation_estimated = list(
    truncation = trunc_opts(LogNormal(
      meanlog = Normal(0.8, 0.1), sdlog = Normal(0.4, 0.05), max = 6
    )),
    obs = quiet(scale = scaled)
  ),
  truncation_fixed = list(
    truncation = trunc_opts(NonParametric(c(0.4, 0.3, 0.2, 0.1))),
    obs = quiet(family = "poisson")
  ),
  accumulated = list(data = accumulated, obs = quiet(scale = scaled)),
  gamma_delay = list(delays = delay_opts(gamma_delay), obs = quiet()),
  # Upstream's delay_opts() refuses a Weibull, but its Stan models take one
  # (primarycensored's dist_id 3, shape and scale): the gamma's Stan data
  # with delay_dist 3, as the infections model's Weibull stage was built.
  weibull_delay = list(
    delays = delay_opts(Gamma(
      shape = Normal(1.8, 0.1), rate = Normal(3, 0.3), max = 10
    )),
    obs = quiet(scale = scaled),
    stan_data = function(s) {
      s$delay_dist[] <- 3L
      s
    }
  ),
  fixed_parametric_delay = list(
    delays = delay_opts(LogNormal(meanlog = 1.2, sdlog = 0.5, max = 8)),
    obs = quiet(scale = scaled)
  ),
  estimated_nonparametric_delay = list(
    delays = delay_opts(NonParametric(Dirichlet(
      prior = c(0.1, 0.3, 0.4, 0.2), concentration = 20
    ))),
    obs = quiet(scale = scaled)
  ),
  composed_delay_unweighted = list(
    delays = delay_opts(gamma_delay + NonParametric(c(0.3, 0.5, 0.2)),
      weight_prior = FALSE
    ),
    obs = quiet(scale = scaled)
  ),
  everything = list(
    data = accumulated, secondary = secondary_opts("prevalence"),
    delays = delay_opts(gamma_delay + NonParametric(Dirichlet(
      prior = c(0.3, 0.5, 0.2), concentration = 10
    ))),
    truncation = trunc_opts(Gamma(
      shape = Normal(2, 0.2), rate = Normal(1.5, 0.1), max = 5
    )),
    obs = obs_opts(scale = scaled)
  )
)
stopifnot(stage %in% seq_along(stages))
plans <- stages[[stage]]

central_gradient <- function(f, x, h = 1e-6) {
  vapply(seq_along(x), function(k) {
    e <- replace(numeric(length(x)), k, h)
    (f(x + e) - f(x - e)) / (2 * h)
  }, numeric(1))
}
model <- getFromNamespace("stanmodels", "EpiNow2")$estimate_secondary
results <- list()
for (i in seq_along(plans)) {
  name <- names(plans)[i]
  options <- base
  edit <- plans[[i]]$stan_data
  plans[[i]]$stan_data <- NULL
  options[names(plans[[i]])] <- plans[[i]]
  options$data <- data.table::copy(options$data)
  s <- capture(options)$data
  if (!is.null(edit)) s <- edit(s)
  set.seed(3100 + i)
  initial <- capture(options)$init()
  evaluator <- rstan::sampling(model, data = s, chains = 0, refresh = 0)
  u <- as.numeric(rstan::unconstrain_pars(evaluator, initial))
  points <- lapply(c(0, -0.04, 0.05), function(delta) {
    at <- u + delta * sin(seq_along(u))
    # constrain_pars also evaluates generated quantities in this RStan API;
    # only the transformed parameter `secondary` is kept. No chain runs.
    set.seed(4100 + i)
    secondary <- rstan::constrain_pars(evaluator, at)$secondary
    oracle <- secondary_reference(at, s)
    trajectory <- max(abs(oracle$secondary - secondary) /
      pmax(1, abs(secondary)))
    if (!(trajectory < 1e-10)) {
      stop(name, ": the oracle's secondary differs from Stan's by ",
        trajectory)
    }
    gradient <- as.numeric(rstan::grad_log_prob(evaluator, at,
      adjust_transform = TRUE))
    oracle_gradient <- central_gradient(function(x) {
      secondary_reference(x, s)$log_density
    }, at)
    gap <- max(abs(oracle_gradient - gradient) / pmax(1, abs(gradient)))
    if (!(gap < 1e-5)) {
      stop(name, ": oracle differences and Stan's gradient differ by ", gap)
    }
    list(
      stan_q = at,
      stan_value = rstan::log_prob(evaluator, at, adjust_transform = TRUE),
      stan_gradient = gradient, value = oracle$log_density,
      secondary = oracle$secondary, stan_secondary = secondary,
      fd_gap = gap
    )
  })
  offsets <- vapply(points, function(p) p$stan_value - p$value, numeric(1))
  if (!(diff(range(offsets)) < 1e-9)) {
    stop(name, ": Stan minus the oracle is not constant")
  }
  # Days on which the clamp is active at each point.
  clamped <- if (s$historic != 0 && s$primary_hist_additive == 0) {
    previous <- if (s$cumulative != 0) c(0, s$obs[-s$t]) else 0
    vapply(points, function(p) {
      sum(previous < secondary_reference(p$stan_q, s)$convolved)
    }, numeric(1))
  } else 0
  results[[name]] <- list(stan_data = s, points = points)
  saveRDS(results, args[1])
  cat(sprintf(
    "%-26s parameters %2d points %d offset %.6f spread %.1e fd %.1e clamped %s\n",
    name, length(u), length(points), offsets[1], diff(range(offsets)),
    max(vapply(points, `[[`, numeric(1), "fd_gap")),
    paste(clamped, collapse = "/")
  ))
}
cat("SECONDARY_POINTS_PASS stage", stage, "configurations", length(results),
  "fits 0 chains 0\n")
