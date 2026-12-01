# Write rkgpeval's observation-model test data from the accepted records.
#
#   Rscript make_observation_fixtures.R REFERENCE_JSON SCHEMA_JSON ACCEPTED_RESULTS_JSON OUTPUT_R
#
# Inputs: the observation reference points (data, q, the independent oracle's
# density and finite differences), the cut's input schema, and the accepted
# compiled values and gradients (libEnzyme 6290f193, bit-identical to the
# landed stage 3 results). The oracle also supplies each point's R, infections
# and expected reports. Run from the EpiNow2 repository root; nothing is
# compiled, fitted or sampled.
suppressPackageStartupMessages(library(jsonlite))
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 4L)
source("inst/dev/rk/evidence/observation-params/reference.R")
reference <- read_json(args[[1]], simplifyVector = FALSE)
schema <- read_json(args[[2]], simplifyVector = FALSE)
types <- setNames(vapply(schema, `[[`, "", 2), vapply(schema, `[[`, "", 1))
accepted <- read_json(args[[3]], simplifyVector = FALSE)

as_number <- function(x) {
  if (is.null(x)) return(Inf)
  if (is.character(x)) return(switch(x, `Inf` = Inf, `-Inf` = -Inf, stop("unexpected ", x)))
  as.numeric(x)
}
typed <- function(value, type) {
  items <- if (is.list(value)) value else list(value)
  switch(type,
    `Vector{Float64}` = vapply(items, as_number, 0),
    `Vector{Int64}` = vapply(items, function(x) as.integer(x), 0L),
    Float64 = as_number(value),
    Int64 = as.integer(value),
    Bool = as.logical(value))
}
hex <- function(x) as.numeric(unlist(x))
groups <- list()
for (k in seq_along(reference$groups)) {
  g <- reference$groups[[k]]
  a <- accepted$results[[k]]
  stopifnot(identical(g$name, a$name))
  data <- list()
  for (name in names(g$data)) data[[name]] <- typed(g$data[[name]], types[[name]])
  points <- list()
  for (j in seq_along(g$points)) {
    p <- g$points[[j]]
    s <- a$points[[j]]
    q <- vapply(p$q, as_number, 0)
    value <- as.numeric(s$value_bits)
    gradient <- hex(s$gradient_bits)
    stopifnot(identical(value, as.numeric(s$value)), identical(gradient, hex(s$gradient)))
    oracle <- observation_reference(q, data)
    stopifnot(abs(oracle$log_density - p$oracle_log_density) < 1e-12)
    points[[j]] <- list(point = p$point, q = q, value = value, gradient = gradient,
      oracle_value = p$oracle_log_density, oracle_fd = hex(p$oracle_fd_gradient),
      oracle_R = oracle$R, oracle_infections = oracle$infections,
      oracle_reports = oracle$reports)
  }
  groups[[k]] <- list(name = g$name, data = data, points = points)
}
con <- file(args[[4]], "w")
writeLines(c("# Observation-model points: saved compiled values and gradients (libEnzyme",
  "# 6290f193, bit-identical to EpiNow2's accepted stage 3 results), the independent",
  "# oracle's density, finite differences and trajectories.",
  "# Generated from EpiNow2 inst/dev/rk/evidence/observation-params/."), con)
cat("observation <- ", file = con)
dput(groups, con, control = c("keepInteger", "niceNames", "digits17"))
close(con)
cat("wrote", length(groups), "groups,", sum(lengths(lapply(groups, `[[`, "points"))), "points\n")
