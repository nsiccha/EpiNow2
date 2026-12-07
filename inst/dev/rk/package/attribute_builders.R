# Reuse the established independent diagnostic for Stan's implicit growth
# derivative versus differentiation of the model's finite Newton iterations.
# This is reference evidence only, never a package derivative implementation.
# Usage: Rscript attribute_builders.R BUILDER_POINTS_RDS OUTPUT_RDS
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
source("inst/dev/rk/evidence/delays/reference.R")
definitions <- parse("inst/dev/rk/evidence/delays/make_reference.R")
for (definition in definitions) {
  if (is.call(definition) && identical(definition[[1]], as.name("<-")) &&
    identical(
      definition[[2]],
      as.name("predicted_stan_minus_finite_newton")
    )) {
    eval(definition)
  }
}
stopifnot(exists("predicted_stan_minus_finite_newton"))
groups <- readRDS(args[1])
for (name in names(groups)) {
  group <- groups[[name]]
  for (j in seq_along(group$points)) {
    q <- group$points[[j]]$q
    oracle <- delay_reference(q, group$data)
    group$points[[j]]$oracle_value <- oracle$log_density
    group$points[[j]]$growth_attribution <-
      predicted_stan_minus_finite_newton(q, group$data)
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
