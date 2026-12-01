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
# Estimated nonparametric delays (upstream combine_np_pmf): the last
# length(delay_np_est_alpha) coordinates of q are log raw gamma values; each
# segment of them is normalised and written to delay_np_pmf at its positions.
with_delay_defaults <- function(d) {
  if (is.null(d$delay_np_est_groups)) d$delay_np_est_groups <- 1L
  if (is.null(d$delay_np_est_alpha)) d$delay_np_est_alpha <- numeric()
  if (is.null(d$delay_np_est_pos)) d$delay_np_est_pos <- integer()
  if (is.null(d$delay_id_truncation)) d$delay_id_truncation <- 0L
  if (is.null(d$any_accumulate)) d$any_accumulate <- FALSE
  if (is.null(d$accumulate)) d$accumulate <- integer()
  d
}
# Upstream truncate_obs on the observed window (the first n_centre days): its
# last days are multiplied by the reversed cumulative truncation PMF.
truncated_reports <- function(reports, d, pmf_used) {
  obs <- reports[seq_len(d$n_centre)]
  if (d$delay_id_truncation > 0L) {
    used <- d
    used$delay_np_pmf <- pmf_used
    rev_cmf <- rev(cumsum(compose_pmf(delay_components(used, d$delay_id_truncation))))
    joint <- min(length(obs), length(rev_cmf))
    at <- length(obs) - joint + seq_len(joint)
    obs[at] <- obs[at] * rev_cmf[length(rev_cmf) - joint + seq_len(joint)]
  }
  # Upstream accumulate_reports, in order, so accumulated days chain.
  if (isTRUE(as.logical(d$any_accumulate))) {
    for (i in seq_len(length(obs) - 1L)) {
      if (d$accumulate[i] != 0L) obs[i + 1L] <- obs[i + 1L] + obs[i]
    }
  }
  obs
}
combined_np_pmf <- function(d, raw) {
  pmf <- as.numeric(d$delay_np_pmf)
  groups <- d$delay_np_est_groups
  for (i in seq_len(length(groups) - 1L)) {
    members <- seq.int(groups[i], groups[i + 1L] - 1L)
    pmf[d$delay_np_est_pos[members]] <- raw[members] / sum(raw[members])
  }
  pmf
}
split_delay_coordinates <- function(q, d) {
  n_est <- length(d$delay_np_est_alpha)
  n_rest <- length(q) - n_est
  list(rest = q[seq_len(n_rest)], u = q[n_rest + seq_len(n_est)])
}
delay_reference <- function(q, d, base = primary_rt_delay_reference) {
  d <- with_observation_defaults(with_delay_defaults(d))
  parts <- split_delay_coordinates(q, d)
  raw <- exp(parts$u)
  used <- d
  used$delay_np_pmf <- combined_np_pmf(d, raw)
  value <- observation_reference(parts$rest, with_delay_pmfs(used), base)
  delay_np_log_prior <- sum(dgamma(raw, shape = d$delay_np_est_alpha, rate = 1, log = TRUE))
  delay_np_log_jacobian <- sum(parts$u)
  value$delay_np_est_raw <- raw
  value$delay_np_pmf_use <- used$delay_np_pmf
  value$obs_reports <- truncated_reports(value$reports, d, used$delay_np_pmf)
  # The likelihood reads the observed reports, as upstream's report_lp does.
  dispersion <- if (d$overdispersion_index > 0L) value$params[d$overdispersion_index]
    else d$reporting_overdispersion
  mu <- value$obs_reports[d$case_times]
  log_lik <- d$obs_weight * if (d$observation_family == 1L) {
    dnbinom(d$cases, size = 1 / dispersion^2, mu = mu, log = TRUE)
  } else dpois(d$cases, mu, log = TRUE)
  value$log_density <- value$log_density - sum(value$log_lik) + sum(log_lik)
  value$log_lik <- log_lik
  value$log_prior <- value$log_prior + delay_np_log_prior + delay_np_log_jacobian
  value$transform_log_jacobian <- value$transform_log_jacobian + delay_np_log_jacobian
  value$log_density <- value$log_density + delay_np_log_prior + delay_np_log_jacobian
  value
}
# Upstream receives the ragged components themselves and composes them.
delay_stan_data <- function(d) {
  d <- with_delay_defaults(d)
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
  s$delay_id_truncation <- as.integer(d$delay_id_truncation)
  s$any_accumulate <- as.integer(isTRUE(as.logical(d$any_accumulate)))
  s$accumulate <- as.array(as.integer(c(d$accumulate,
    rep(0L, max(0L, d$n_time - length(d$accumulate))))[seq_len(d$n_time)]))
  groups <- as.integer(d$delay_np_est_groups)
  s$delay_n_np_est <- length(groups) - 1L
  s$delay_np_est_length <- length(d$delay_np_est_alpha)
  s$delay_np_est_groups <- as.array(groups)
  s$delay_np_est_alpha <- as.array(as.numeric(d$delay_np_est_alpha))
  s$delay_np_est_pos <- as.array(as.integer(d$delay_np_est_pos))
  # The segment of delay_np_pmf that each estimated delay fills.
  s$delay_np_est_which <- as.array(vapply(seq_len(s$delay_n_np_est), function(i) {
    max(which(d$delay_np_pmf_groups <= d$delay_np_est_pos[groups[i]]))
  }, integer(1)))
  s
}
delay_stan_parameters <- function(q, d) {
  d <- with_delay_defaults(d)
  parts <- split_delay_coordinates(q, d)
  used <- d
  used$delay_np_pmf <- combined_np_pmf(d, exp(parts$u))
  p <- observation_stan_parameters(parts$rest, with_delay_pmfs(used))
  p$delay_np_est_raw <- as.array(exp(parts$u))
  p
}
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
