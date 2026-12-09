# EpiNow2's model of London's first t days, for each t in FIRST..LAST: the
# Stan data estimate_infections writes for the series cut to its first t days
# (captured before fitting, as package/builder_points.R does), Stan's log
# density and gradient at a few of EpiNow2's initial points (the reference
# model's log_prob; no sampling), and the installed package's compiled model
# at the same points. One compiled library serves every day: the days differ
# only in their data. The values must differ from Stan's by one constant per
# day, spread below 1e-9 + 1e-12 |value| (the densities reach 1e5 in
# magnitude). The gradient must agree with five-point central differences
# of the compiled value within 1e-6 relative to 1 + |gradient|, at the better
# of two steps per coordinate: 1e-4 resolves the smallest prior scales (bp_sd
# near 8e-4 at some of Stan's initial points), 1e-3 keeps rounding below
# 1e-6 when the density reaches 7e5 (day 203); a wrong gradient misses at both;
# its largest difference from Stan's is reported, not gated. That difference
# is Stan's implicit growth-rate derivative against the model's finite Newton
# iterations, which delays/reference.R's attribution predicts, but that
# oracle does not cover the random walk.
#
# The options are those of the London retrospective configuration that the
# daily-update research used: rt_opts(rw = 7), gp_opts(basis_prop = 1), the
# example generation time, incubation period and reporting delay, reporting
# scale Normal(0.4, 0.1), no truncation and no forecast.
#
# Writes OUTPUT_DIR/london-days.jl (each day's model data, as
# secondary/julia_literals.R types it, with the Stan points in the model's
# order) and OUTPUT_DIR/london-days.json (the comparison per day).
# Usage (from the worktree root, with the package installed in LIBRARY):
#   Rscript inst/dev/rk/evidence/daily/london_days.R LIBRARY CASES.csv \
#     REFERENCE_MODEL.rds FIRST LAST OUTPUT_DIR [POINTS]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 6:7)
.libPaths(c(args[1], .libPaths()))
suppressPackageStartupMessages({
  library(EpiNow2)
  library(data.table)
})
first <- as.integer(args[4])
last <- as.integer(args[5])
out_dir <- args[6]
n_points <- if (length(args) == 7) as.integer(args[7]) else 4L
dir.create(out_dir, showWarnings = FALSE, recursive = TRUE)
source("inst/dev/rk/evidence/secondary/julia_literals.R")
rk_prepare <- getFromNamespace(".rk_prepare", "EpiNow2")
rk_log_prob <- getFromNamespace(".rk_log_prob", "EpiNow2")
rk_stan_data <- getFromNamespace(".rk_stan_data", "EpiNow2")
reference <- readRDS(args[3])

all_cases <- fread(args[2])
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
  u <- rstan::unconstrain_pars(fit, init)
  list(
    u = as.vector(u),
    value = rstan::log_prob(fit, u, adjust_transform = TRUE),
    gradient = as.vector(rstan::grad_log_prob(fit, u,
      adjust_transform = TRUE
    ))
  )
}

set.seed(20261209)
literals <- character()
summary <- list()
for (t in first:last) {
  cases <- all_cases[seq_len(t)]
  captured <- capture(cases)
  s <- captured$data
  fit <- suppressWarnings(suppressMessages(
    rstan::sampling(reference, data = s, chains = 0)
  ))
  points <- list()
  while (length(points) < n_points) {
    p <- try(stan_point(fit, captured$init()), silent = TRUE)
    if (!inherits(p, "try-error") && is.finite(p$value) &&
      all(is.finite(p$gradient))) {
      points[[length(points) + 1]] <- p
    }
  }
  prepared <- rk_prepare(s)
  mapped <- rk_stan_data(s)
  compared <- lapply(points, function(p) {
    rk <- rk_log_prob(prepared, p$u, gradient = TRUE)
    central <- vapply(seq_along(p$u), function(j) {
      at <- function(step) {
        u <- p$u
        u[j] <- u[j] + step
        rk_log_prob(prepared, u)
      }
      estimates <- vapply(c(1e-3, 1e-4), function(h) {
        (-at(2 * h) + 8 * at(h) - 8 * at(-h) + at(-2 * h)) / (12 * h)
      }, 0)
      estimates[which.min(abs(estimates - rk$gradient[j]))]
    }, 0)
    list(
      difference = p$value - rk$value, magnitude = abs(p$value),
      central = max(abs(rk$gradient - central) / (1 + abs(rk$gradient))),
      stan = max(abs(p$gradient - rk$gradient) / (1 + abs(p$gradient)))
    )
  })
  differences <- vapply(compared, `[[`, 0, "difference")
  magnitude <- max(vapply(compared, `[[`, 0, "magnitude"))
  centrals <- vapply(compared, `[[`, 0, "central")
  stans <- vapply(compared, `[[`, 0, "stan")
  summary[[length(summary) + 1]] <- list(
    t = t, last_date = as.character(max(cases$date)), stan_t = s$t,
    M = s$M, L = s$L, bp_n = s$bp_n,
    coordinates = length(prepared$order),
    constant_spread = diff(range(differences)),
    gradient_central = max(centrals), gradient_stan = max(stans),
    magnitude = magnitude,
    pass = diff(range(differences)) < 1e-9 + 1e-12 * magnitude &&
      max(centrals) < 1e-6
  )
  cat(sprintf(
    paste(
      "day %d: M %d, bp_n %d, %d coordinates, spread %.2e,",
      "gradient against central differences %.2e, against Stan %.2e\n"
    ),
    t, s$M, s$bp_n, length(prepared$order), diff(range(differences)),
    max(centrals), max(stans)
  ))
  order <- prepared$order
  data <- mapped$data
  point_text <- vapply(points, function(p) {
    paste0(
      "(; q = ", floats_text(p$u[order]), ", stan_value = ",
      float_text(p$value), ", stan_gradient = ",
      floats_text(p$gradient[order]), ")"
    )
  }, character(1))
  literals <- c(
    literals,
    paste0("(; t = ", t, ", last_date = \"", max(cases$date), "\","),
    paste0(
      "data = (; ",
      paste(mapply(field, names(data), data), collapse = ",\n"), "),"
    ),
    paste0("points = [", paste(point_text, collapse = ",\n"), "]),")
  )
}
writeLines(c(
  "# Generated by inst/dev/rk/evidence/daily/london_days.R; do not edit.",
  "LONDON_DAYS = [", literals, "]"
), file.path(out_dir, "london-days.jl"))
jsonlite::write_json(
  list(
    library = normalizePath(args[1]), cases = normalizePath(args[2]),
    reference = normalizePath(args[3]),
    version = as.character(packageVersion("EpiNow2")), days = summary
  ),
  file.path(out_dir, "london-days.json"),
  auto_unbox = TRUE, digits = NA, pretty = TRUE
)
passed <- vapply(summary, `[[`, TRUE, "pass")
cat("LONDON_DAYS", first, last, "pass", sum(passed), "of", length(passed), "\n")
