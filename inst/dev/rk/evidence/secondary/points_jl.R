# Write make_points.R's points as SECONDARY_GROUPS (../julia_points.R).
# Usage (from the worktree root):
#   Rscript inst/dev/rk/evidence/secondary/points_jl.R POINTS_RDS OUTPUT.jl
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
source("R/rk.R")
source("inst/dev/rk/evidence/secondary/reference.R")
source("inst/dev/rk/evidence/julia_points.R")
write_julia_points(
  args[1], args[2], "SECONDARY_GROUPS", "secondary", .rk_secondary_stan_data,
  function(paths, stan_data) paths
)
