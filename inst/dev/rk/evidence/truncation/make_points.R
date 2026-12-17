# Capture estimate_truncation's real data builders immediately before fitting
# and evaluate the installed package's upstream Stan model at points around its
# initial values, checked against the R oracle (stan_points.R). No chain runs.
# Usage (from the worktree root):
#   Rscript inst/dev/rk/evidence/truncation/make_points.R OUTPUT_RDS
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 1L)
suppressPackageStartupMessages(library(EpiNow2))
suppressPackageStartupMessages(library(distspec))
source("inst/dev/rk/evidence/stan_points.R")
source("inst/dev/rk/evidence/truncation/reference.R")

snapshots <- lapply(EpiNow2::example_truncated, data.table::as.data.table)
# The newest snapshots' last days alone, fewer than the delay reaches back.
short <- lapply(snapshots[3:5], function(x) {
  data.table::copy(x)[date > max(snapshots[[3]]$date) - 6]
})
# Small counts, with zeros among them.
sparse <- lapply(snapshots, function(x) {
  data.table::copy(x)[, confirm := confirm %/% 900]
})

gamma_delay <- Gamma(shape = Normal(3, 0.3), rate = Normal(1, 0.1), max = 10)
nonparametric <- c(0.4, 0.3, 0.2, 0.1)
estimated <- function(prior) {
  NonParametric(Dirichlet(prior = prior, concentration = 20))
}
base <- list(data = snapshots, verbose = FALSE)
plans <- list(
  lognormal_negbin = list(),
  lognormal_poisson = list(obs = obs_opts(family = "poisson")),
  gamma_delay = list(truncation = trunc_opts(gamma_delay)),
  # delay_opts() refuses a Weibull, but the Stan model takes one
  # (primarycensored's dist_id 3, shape and scale).
  weibull_delay = list(
    truncation = trunc_opts(Gamma(
      shape = Normal(1.8, 0.1), rate = Normal(3, 0.3), max = 10
    )),
    stan_data = function(s) {
      s$delay_dist[] <- 3L
      s
    }
  ),
  fixed_nonparametric_delay = list(
    truncation = trunc_opts(NonParametric(nonparametric))
  ),
  estimated_nonparametric_delay = list(
    truncation = trunc_opts(estimated(nonparametric))
  ),
  composed_delay = list(
    truncation = trunc_opts(gamma_delay + estimated(c(0.3, 0.5, 0.2)))
  ),
  weighted_delay = list(
    truncation = trunc_opts(gamma_delay, weight_prior = TRUE)
  ),
  two_snapshots = list(data = snapshots[c(2, 5)]),
  uneven_snapshots = list(data = snapshots[c(1, 2, 5)]),
  windows_cut_short = list(data = short),
  sparse_counts = list(data = sparse),
  fixed_parameters = list(
    obs = obs_opts(dispersion = Fixed(0.1)), noise = Fixed(0.5)
  ),
  no_likelihood = list(obs = obs_opts(likelihood = FALSE))
)

model <- getFromNamespace("stanmodels", "EpiNow2")$estimate_truncation
results <- list()
for (i in seq_along(plans)) {
  name <- names(plans)[i]
  options <- base
  edit <- plans[[i]]$stan_data
  plans[[i]]$stan_data <- NULL
  options[names(plans[[i]])] <- plans[[i]]
  captured <- capture_fit(estimate_truncation, options)
  s <- captured$data
  if (!is.null(edit)) s <- edit(s)
  s$return_likelihood <- 1
  set.seed(5100 + i)
  initial <- captured$init()
  results[[name]] <- list(stan_data = s, points = stan_points(
    name, model, s, initial, truncation_reference,
    c("trunc_rev_cmf", "trunc_obs", "recon_obs", "log_lik"), 6100 + i
  ))
  saveRDS(results, args[1])
}
cat("TRUNCATION_POINTS_PASS configurations", length(results),
  "fits 0 chains 0\n")
