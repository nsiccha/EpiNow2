# Tiny-infection and population-floor points for the existing R oracle.
# Run from the repository root, with the output JSON path as the argument.
source("inst/dev/rk/evidence/delays/reference.R")
saved <- jsonlite::fromJSON(
  "inst/dev/rk/evidence/delays/combined1/reference.json",
  simplifyVector = FALSE
)
templates <- setNames(saved$groups, vapply(saved$groups, `[[`, "", "name"))
schema <- jsonlite::fromJSON(
  "inst/dev/rk/evidence/delays/combined1/schema.json"
)

make_group <- function(template, name, seed, mode, population, floor) {
  d <- lapply(template$data, function(x) {
    if (length(x)) unlist(x, use.names = FALSE) else numeric()
  })
  for (field in schema[grepl("Float64", schema[, 2]), 1]) {
    d[[field]] <- as.numeric(d[[field]])
  }
  d$use_pop <- as.integer(mode)
  d$pop <- population
  d$pop_floor <- floor
  d$future_time <- as.integer(d$n_time %/% 2)
  q <- unlist(template$points[[1]]$q)
  q[2] <- log(seed)
  if (d$pop_index > 0) {
    q[base_coordinates(d) + d$pop_index] <- log(population)
  }
  value <- delay_reference(q, d)
  gradient <- vapply(seq_along(q), function(j) {
    at <- function(step) {
      shifted <- q
      shifted[j] <- shifted[j] + step
      delay_reference(shifted, d)$log_density
    }
    h <- 1e-4
    (at(-2 * h) - 8 * at(-h) + 8 * at(h) - at(2 * h)) / (12 * h)
  }, numeric(1))
  list(name = name, data = d, points = list(list(
    point = "base", q = q, oracle_log_density = value$log_density,
    oracle_fd_gradient = gradient, oracle_infections = value$infections
  )))
}

groups <- list()
for (seed in c(1e-12, 10)) {
  for (mode in 0:2) {
    for (population in c(0, 1e6)) {
      name <- paste("seed", seed, "mode", mode, "pop", population, sep = "_")
      groups[[length(groups) + 1L]] <- make_group(
        templates$pop_all_poisson_gp_off, name, seed, mode, population, 1e6
      )
    }
  }
}
for (name in c("pop_estimated_nb2_SE", "pop_all_SE_length100_basis16")) {
  groups[[length(groups) + 1L]] <- make_group(
    templates[[name]], name, 1e-12, 2, 1e6, 1
  )
}
jsonlite::write_json(list(groups = groups), commandArgs(TRUE)[[1]],
  auto_unbox = TRUE, digits = 17, pretty = TRUE
)
