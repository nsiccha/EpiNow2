# Add the independent R oracle's density and trajectories to the Stan points.
# Usage: Rscript attribute_builders.R BUILDER_POINTS_RDS OUTPUT_RDS
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
source("inst/dev/rk/evidence/delays/reference.R")
groups <- readRDS(args[1])
for (name in names(groups)) {
  group <- groups[[name]]
  week <- group$stan_data$week_effect - 1L
  for (j in seq_along(group$points)) {
    # The oracle takes the day-of-week coordinates, Stan's last, first.
    q <- group$points[[j]]$stan_q
    q <- c(tail(q, week), head(q, length(q) - week))
    oracle <- delay_reference(q, group$data)
    group$points[[j]]$oracle_value <- oracle$log_density
    # Back-calculation's generation-time draw is an explicit kernel input.
    # Its deterministic cuts use the independent oracle at that same input.
    group$points[[j]]$oracle_trajectories <- list(
      R_adj = as.numeric(oracle$R_adj),
      gen_R = as.numeric(oracle$gen_R),
      r = as.numeric(oracle$r)
    )
    for (port in c("R", "infections", "reports", "obs_reports")) {
      observed <- as.numeric(group$points[[j]]$trajectories[[port]])
      expected <- as.numeric(oracle[[port]])
      stopifnot(
        length(observed) == length(expected),
        all(abs(observed - expected) <= 1e-9 * (1 + abs(observed)))
      )
    }
  }
  groups[[name]] <- group
  saveRDS(groups, args[2])
  cat("attributed", name, "\n")
}
