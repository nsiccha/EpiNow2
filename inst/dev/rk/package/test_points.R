# Write the points of tests/testthat/test-rk.R: one data set of each compiled
# model, as the package's own builders write them for Stan, each with two
# points in the compiled program's coordinates and Stan's log density and
# gradient there. The infections data have a bounded initial Rt prior,
# breakpoints, estimated delays, truncation and a day-of-week effect.
# The inputs come from program_points.R (build_check.sh keeps them).
# Usage:
#   Rscript test_points.R BUILDER_PROGRAM.rds SECONDARY_PROGRAM.rds \
#     TRUNCATION_PROGRAM.rds
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 3L)
keep <- function(group) {
  list(
    stan_data = group$stan_data,
    points = lapply(group$points[c(1, 3)], `[`, c(
      "unconstrained", "program_value", "program_gradient"
    ))
  )
}
points <- list(
  estimate_infections = keep(readRDS(args[[1]])$matern52),
  estimate_secondary = keep(readRDS(args[[2]])$everything),
  estimate_truncation = keep(readRDS(args[[3]])$composed_delay)
)
output <- "tests/testthat/rk/points.rds"
dir.create(dirname(output), showWarnings = FALSE)
saveRDS(points, output, version = 2L)
cat(
  "TEST_POINTS", file.size(output), "bytes, coordinates",
  vapply(points, function(g) length(g$points[[1]]$unconstrained), 0L), "\n"
)
