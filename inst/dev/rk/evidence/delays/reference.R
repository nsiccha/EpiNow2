# Independent R oracle and upstream Stan data mapping for the delay layout of
# estimate_infections: nonparametric delay components in a ragged vector,
# composed per delay type by convolution (upstream get_delay_rev_pmf), then
# used as the generation time and the reporting delay. EpiNow2 main 5f089a4d,
# MIT EpiForecasts. Builds on the observation oracle; no fits or compilation.
source("inst/dev/rk/evidence/observation-params/reference.R")

# The convolution of the components in order, written as a full outer sum.
compose_pmf <- function(parts) {
  Reduce(function(a, b) {
    out <- numeric(length(a) + length(b) - 1L)
    for (i in seq_along(a)) {
      at <- i + seq_along(b) - 1L
      out[at] <- out[at] + a[i] * b
    }
    out
  }, parts)
}
delay_components <- function(d, id) {
  if (id == 0L) return(list())
  members <- seq.int(d$delay_types_groups[id], d$delay_types_groups[id + 1L] - 1L)
  lapply(d$delay_types_id[members], function(np) {
    d$delay_np_pmf[seq.int(d$delay_np_pmf_groups[np], d$delay_np_pmf_groups[np + 1L] - 1L)]
  })
}
# The composed generation-time and reporting PMFs under the names the
# observation oracle reads.
with_delay_pmfs <- function(d) {
  d$generation_pmf <- compose_pmf(delay_components(d, d$delay_id_generation_time))
  d$reporting_pmf <- if (d$delay_id_reporting > 0L) {
    compose_pmf(delay_components(d, d$delay_id_reporting))
  } else numeric()
  d
}
delay_reference <- function(q, d, base = primary_rt_delay_reference) {
  observation_reference(q, with_delay_pmfs(d), base)
}
# Upstream receives the ragged components themselves and composes them.
delay_stan_data <- function(d) {
  s <- observation_stan_data(with_delay_pmfs(d))
  n_components <- length(d$delay_types_id)
  s$delay_n <- n_components
  s$delay_n_np <- length(d$delay_np_pmf_groups) - 1L
  s$delay_np_pmf <- as.array(as.numeric(d$delay_np_pmf))
  s$delay_np_pmf_length <- length(d$delay_np_pmf)
  s$delay_np_pmf_groups <- as.array(as.integer(d$delay_np_pmf_groups))
  s$delay_types <- length(d$delay_types_groups) - 1L
  s$delay_types_p <- as.array(rep(0L, n_components))
  s$delay_types_id <- as.array(as.integer(d$delay_types_id))
  s$delay_types_groups <- as.array(as.integer(d$delay_types_groups))
  s$delay_id_generation_time <- as.integer(d$delay_id_generation_time)
  s$delay_id_reporting <- as.integer(d$delay_id_reporting)
  s
}
delay_stan_parameters <- function(q, d) observation_stan_parameters(q, with_delay_pmfs(d))
# The layout with one component per delay type for data that give the two
# composed PMFs directly (no reporting delay when reporting_pmf is empty).
one_component_layout <- function(d) {
  g <- as.numeric(d$generation_pmf)
  r <- as.numeric(d$reporting_pmf)
  d$generation_pmf <- NULL
  d$reporting_pmf <- NULL
  if (length(r)) {
    d$delay_np_pmf <- c(g, r)
    d$delay_np_pmf_groups <- c(1L, length(g) + 1L, length(g) + length(r) + 1L)
    d$delay_types_groups <- c(1L, 2L, 3L)
    d$delay_types_id <- c(1L, 2L)
    d$delay_id_reporting <- 2L
  } else {
    d$delay_np_pmf <- g
    d$delay_np_pmf_groups <- c(1L, length(g) + 1L)
    d$delay_types_groups <- c(1L, 2L)
    d$delay_types_id <- 1L
    d$delay_id_reporting <- 0L
  }
  d$delay_id_generation_time <- 1L
  d
}
