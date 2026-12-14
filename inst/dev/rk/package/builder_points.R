# Capture the real estimate_infections builders immediately before fitting.
# No fitting method is entered. The installed package supplies its Stan model.
# MAPPING_R holds the earlier interface's mapping onto the R oracle's data and
# parameter order, which attribute_builders.R needs (build_check.sh writes it).
# Usage: Rscript builder_points.R OUTPUT_RDS MAPPING_R
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
suppressPackageStartupMessages(library(EpiNow2))
suppressPackageStartupMessages(library(distspec))
source(args[2])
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
cases <- data.table::data.table(
  date = as.Date("2020-03-01") + 0:34,
  confirm = rep(c(10L, 12L, 13L, 15L, 11L), 7),
  breakpoint = as.integer(seq_len(35) %in% c(12, 24))
)
plain_gt <- gt_opts(NonParametric(c(0, 0.3, 0.5, 0.2)))
plain_delay <- delay_opts(NonParametric(c(0.2, 0.5, 0.3)))
estimated_gt <- gt_opts(NonParametric(Dirichlet(
  prior = c(0, 0.3, 0.5, 0.2), concentration = 20
)))
estimated_delay <- delay_opts(NonParametric(Dirichlet(
  prior = c(0.2, 0.5, 0.3), concentration = 15
)))
mixed_gt <- gt_opts(NonParametric(c(0, 0.4, 0.6)) + LogNormal(
  meanlog = Normal(0.6, 0.08), sdlog = Normal(0.4, 0.04), max = 5
))
mixed_delay <- delay_opts(Gamma(
  shape = Normal(2, 0.1), rate = Normal(1, 0.05), max = 7
) + NonParametric(c(0.3, 0.5, 0.2)))
truncation <- trunc_opts(NonParametric(c(0.4, 0.3, 0.2, 0.1)))
gaussian_process <- function(kernel = "matern", order = 1.5,
                             alpha = Normal(0, 0.2),
                             ls = LogNormal(meanlog = log(8), sdlog = 0.3)) {
  gp_opts(
    basis_prop = 0.2, boundary_scale = 1.5, kernel = kernel,
    matern_order = order, alpha = alpha, ls = ls, w0 = 0.7
  )
}
base <- list(
  data = cases, generation_time = plain_gt, delays = plain_delay,
  truncation = trunc_opts(),
  rt = rt_opts(
    prior = LogNormal(meanlog = log(1.1), sdlog = 0.3), future = "project"
  ),
  backcalc = backcalc_opts(prior_window = 3), gp = gaussian_process(),
  obs = obs_opts(family = "poisson", week_effect = FALSE),
  forecast = forecast_opts(horizon = 4), verbose = FALSE
)
plans <- list(
  no_gp = list(
    gp = NULL, delays = delay_opts(),
    rt = rt_opts(use_breakpoints = FALSE, future = "project")
  ),
  matern32 = list(),
  se = list(
    gp = gaussian_process("se"), generation_time = estimated_gt,
    delays = estimated_delay,
    obs = obs_opts(dispersion = Fixed(0.2), scale = Fixed(0.6))
  ),
  matern12 = list(
    gp = gaussian_process(
      order = 0.5,
      alpha = Gamma(2, 10), ls = Fixed(7)
    ),
    rt = rt_opts(
      prior = Gamma(4, 3), gp_on = "R0",
      pop = Fixed(5000), pop_period = "all"
    ),
    generation_time = mixed_gt, delays = mixed_delay,
    truncation = truncation,
    obs = obs_opts(scale = Normal(0.6, 0.03, max = 1))
  ),
  matern52 = list(
    gp = gaussian_process(
      order = 2.5, alpha = Fixed(0.15),
      ls = Gamma(8, 1)
    ),
    rt = rt_opts(
      prior = Normal(1.1, 0.2, max = 3),
      pop = LogNormal(meanlog = log(5000), sdlog = 0.1),
      future = "latest", growth_method = "infectiousness"
    ),
    generation_time = mixed_gt, delays = mixed_delay,
    truncation = trunc_opts(LogNormal(
      meanlog = Normal(0.5, 0.05), sdlog = Normal(0.3, 0.03), max = 4
    ) + NonParametric(Dirichlet(
      prior = c(0.5, 0.3, 0.2), concentration = 15
    ))),
    obs = obs_opts(dispersion = Gamma(2, 10), week_length = 3)
  ),
  periodic = list(
    gp = gaussian_process("periodic",
      alpha = LogNormal(meanlog = log(0.15), sdlog = 0.2),
      ls = Normal(8, 1, max = 20)
    ),
    rt = rt_opts(gp_on = "R0", future = "latest"),
    generation_time = estimated_gt, delays = mixed_delay,
    truncation = truncation,
    obs = obs_opts(scale = Fixed(0.7), weight = 0.8)
  ),
  backcalc_reports = list(
    rt = NULL, gp = gaussian_process("periodic"),
    generation_time = mixed_gt,
    delays = estimated_delay, truncation = truncation
  ),
  backcalc_infections = list(
    rt = NULL, gp = gaussian_process("se"),
    backcalc = backcalc_opts("infections", 3, 3),
    obs = obs_opts(dispersion = Fixed(0.2))
  ),
  backcalc_none = list(
    rt = NULL, gp = NULL,
    backcalc = backcalc_opts("none", 3, 1)
  )
)
missing <- data.table::copy(cases)
missing$confirm[c(5, 6, 18)] <- NA_integer_
missing$accumulate <- TRUE
plans$periodic$data <- missing
model <- getFromNamespace("stanmodels", "EpiNow2")$estimate_infections
results <- list()
for (i in seq_along(plans)) {
  name <- names(plans)[i]
  options <- base
  options[names(plans[[i]])] <- plans[[i]]
  options$data <- data.table::copy(options$data)
  captured <- capture(options)
  s <- captured$data
  set.seed(1400 + i)
  initial <- captured$init()
  if (s$estimate_r == 1) {
    initial$R_mean <- array(1.1)
    initial$initial_infections <- array(log(12))
  }
  mapped <- .rk_stan_data(s, as.numeric(initial$delay_params))
  evaluator <- rstan::sampling(model, data = s, chains = 0, refresh = 0)
  u <- as.numeric(rstan::unconstrain_pars(evaluator, initial))
  stopifnot(length(u) == length(mapped$order))
  points <- lapply(c(0, -0.02, 0.03), function(delta) {
    at <- u + delta * sin(seq_along(u))
    # constrain_pars also evaluates generated quantities in this RStan API.
    # Only transformed parameters are retained; no chain or sampler runs.
    set.seed(2400 + i)
    transformed <- rstan::constrain_pars(evaluator, at)
    list(
      q = at[mapped$order], stan_q = at,
      stan_value = rstan::log_prob(evaluator, at, adjust_transform = TRUE),
      stan_gradient = as.numeric(rstan::grad_log_prob(
        evaluator, at,
        adjust_transform = TRUE
      )),
      trajectories = transformed[c(
        "R", "infections", "reports",
        "obs_reports"
      )]
    )
  })
  results[[name]] <- list(
    stan_data = s, data = mapped$data,
    points = points
  )
  saveRDS(results, args[1])
  cat(
    "builder", name, "parameters", length(u), "points", length(points),
    "gp", s$gp_type, "M", s$M, "\n"
  )
}
cat("BUILDER_POINTS_PASS configurations", length(results), "fits 0 chains 0\n")
