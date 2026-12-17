# Write make_points.R's points as TRUNCATION_GROUPS (../julia_points.R).
# Usage (from the worktree root):
#   Rscript inst/dev/rk/evidence/truncation/points_jl.R POINTS_RDS OUTPUT.jl
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
source("R/rk.R")
source("inst/dev/rk/evidence/truncation/reference.R")
source("inst/dev/rk/evidence/julia_points.R")
write_julia_points(
  args[1], args[2], "TRUNCATION_GROUPS", "truncation",
  .rk_truncation_stan_data,
  function(paths, stan_data) {
    list(
      truncation_cmf = paths$trunc_rev_cmf, trunc_obs = paths$trunc_obs,
      recon_obs = paths$recon_obs,
      # What each count adds to the density, nothing without a likelihood.
      pointwise = (stan_data$likelihood != 0) * paths$log_lik
    )
  }
)
