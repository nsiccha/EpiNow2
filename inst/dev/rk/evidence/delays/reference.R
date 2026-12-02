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
# Upstream discretised_pmf: the delay censored by a uniform primary window of
# one day, F*(d) = integral of F over [d - 1, d], truncated at delay_max + 1 and
# renormalised. The closed form is d F(d) - (d - 1) F(d - 1) - (G(d) - G(d - 1)),
# where G(t) is the partial expectation E[T; T <= t] term of each family:
# lognormal (1) E F(t; mu + sigma^2, sigma); gamma (2) E F(t; shape + 1, rate);
# Weibull (3) scale * P(1 + 1/shape, (t/scale)^shape) * Gamma(1 + 1/shape).
censored_cdf <- function(t, dist, a, b) {
  if (t <= 0) return(c(0, 0))
  term <- switch(as.character(dist),
    "1" = c(t * plnorm(t, a, b), exp(a + b^2 / 2) * plnorm(t, a + b^2, b)),
    "2" = c(t * pgamma(t, a, rate = b), a / b * pgamma(t, a + 1, rate = b)),
    "3" = c(t * pweibull(t, a, b),
      b * pgamma((t / b)^a, 1 + 1 / a) * gamma(1 + 1 / a)),
    stop("unknown delay_dist ", dist))
  term
}
parametric_pmf <- function(dist, a, b, delay_max) {
  n <- delay_max + 1L
  cdf <- vapply(0:n, function(t) {
    now <- censored_cdf(t, dist, a, b)
    before <- censored_cdf(t - 1, dist, a, b)
    if (t == 0) 0 else now[1] - before[1] - (now[2] - before[2])
  }, numeric(1))
  diff(cdf) / cdf[n + 1L]
}
# A numerical-integration cross-check of the closed form, used by
# make_reference.R: F*(d) as the integral of the family's CDF over [d - 1, d].
parametric_pmf_by_integration <- function(dist, a, b, delay_max) {
  family_cdf <- switch(as.character(dist),
    "1" = function(x) plnorm(x, a, b),
    "2" = function(x) pgamma(x, a, rate = b),
    "3" = function(x) pweibull(x, a, b))
  n <- delay_max + 1L
  censored <- vapply(seq_len(n), function(d) {
    integrate(family_cdf, max(d - 1, 0), d, rel.tol = 1e-12, abs.tol = 0)$value
  }, numeric(1))
  diff(c(0, censored)) / censored[n]
}
# Stan's lower-bound transform; an infinite lower bound is the identity.
delay_params_value <- function(d, u) {
  ifelse(is.finite(d$delay_params_lower), d$delay_params_lower + exp(u), u)
}
delay_components <- function(d, id) {
  if (id == 0L) return(list())
  members <- seq.int(d$delay_types_groups[id], d$delay_types_groups[id + 1L] - 1L)
  lapply(members, function(c) {
    k <- d$delay_types_id[c]
    if (length(d$delay_types_p) && d$delay_types_p[c] != 0L) {
      first <- d$delay_params_groups[k]
      parametric_pmf(d$delay_dist[k], d$delay_params[first], d$delay_params[first + 1L],
        d$delay_max[k])
    } else {
      d$delay_np_pmf[seq.int(d$delay_np_pmf_groups[k], d$delay_np_pmf_groups[k + 1L] - 1L)]
    }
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
  if (is.null(d$delay_types_p)) d$delay_types_p <- rep(0L, length(d$delay_types_id))
  for (name in c("delay_max", "delay_dist", "delay_weight")) {
    if (is.null(d[[name]])) d[[name]] <- integer()
  }
  for (name in c("delay_params_lower", "delay_params_mean", "delay_params_sd")) {
    if (is.null(d[[name]])) d[[name]] <- numeric()
  }
  if (is.null(d$delay_params_groups)) d$delay_params_groups <- 1L
  # Population adjustment, off: upstream rt_opts' defaults pop = Fixed(0)
  # and pop_floor = 1.
  defaults <- list(use_pop = 0L, pop = 0, pop_index = 0L, pop_floor = 1, future_time = 0L)
  for (name in names(defaults)) if (is.null(d[[name]])) d[[name]] <- defaults[[name]]
  # Back-calculation off, and the generated quantities' settings.
  defaults <- list(estimate_r = 1L, backcalc_prior = 0L, shifted_cases = numeric(),
    rt_half_window = 0L, growth_method = 0L, delay_params_sample = numeric())
  for (name in names(defaults)) if (is.null(d[[name]])) d[[name]] <- defaults[[name]]
  # GP alpha and rho as before: estimated, alpha half-normal, rho lognormal.
  h <- gp_hyper_settings(d)
  for (name in names(h)) if (is.null(d[[name]])) d[[name]] <- h[[name]]
  # The R0 prior as before: lognormal above 0.
  defaults <- list(rt_prior_dist = 0L, rt_prior_lower = 0, rt_prior_upper = Inf)
  for (name in names(defaults)) if (is.null(d[[name]])) d[[name]] <- defaults[[name]]
  # The kernel as upstream's gp_type and nu, in place of gp_squared_exponential.
  kernel <- gp_kernel(d)
  d$gp_type <- kernel$type
  d$nu <- kernel$nu
  if (is.null(d$w0)) d$w0 <- 1
  d$gp_squared_exponential <- NULL
  d
}
# Upstream calculate_Rt (Cori et al.): each day's infections over 1e-5 plus
# the infectiousness, then with smooth > 0 the mean over the days within
# smooth of it.
cori_rt_reference <- function(infections, seeding_time, gt, smooth) {
  n <- length(infections) - seeding_time
  raw <- vapply(seq_len(n), function(day) {
    t <- day + seeding_time
    inds <- seq.int(max(1, t - length(gt) + 1), t)
    infections[t] / (1e-5 + sum(infections[inds] * tail(gt, length(inds))))
  }, numeric(1))
  if (smooth == 0) return(raw)
  vapply(seq_len(n), function(s) mean(raw[max(1, s - smooth):min(n, s + smooth)]), numeric(1))
}
# Upstream calculate_growth: method 0 the log differences of the infections
# after seeding; method 1 those of 1e-5 plus the log infectiousness, shifted
# back by the mean generation time (lags counted from 1) rounded half up,
# with NaN at the end.
growth_rate_reference <- function(infections, seeding_time, gt, method) {
  n <- length(infections) - seeding_time
  if (method == 0L) return(diff(log(infections[seeding_time + seq_len(n)])))
  if (method != 1L) return(rep(NaN, n - 1L))
  shift <- floor(sum(rev(seq_along(gt)) * gt) + 0.5)
  stopifnot(n - 1 - shift >= 0)
  infectiousness <- vapply(seq_len(n), function(s) {
    t <- s + seeding_time
    inds <- seq.int(max(1, t - length(gt) + 1), t)
    1e-5 + log(sum(infections[inds] * tail(gt, length(inds))))
  }, numeric(1))
  growth <- diff(infectiousness)
  c(growth[shift + seq_len(n - 1 - shift)], rep(NaN, shift))
}
# Upstream truncate_obs on the observed window (the first n_centre days): its
# last days are multiplied by the reversed cumulative truncation PMF.
truncated_reports <- function(reports, d) {
  obs <- reports[seq_len(d$n_centre)]
  if (d$delay_id_truncation > 0L) {
    rev_cmf <- rev(cumsum(compose_pmf(delay_components(d, d$delay_id_truncation))))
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
# q ends with the estimated nonparametric delays' log raw values, then the
# parametric delays' log(delay_params - delay_params_lower).
split_delay_coordinates <- function(q, d) {
  n_est <- length(d$delay_np_est_alpha)
  n_par <- length(d$delay_params_lower)
  n_rest <- length(q) - n_est - n_par
  list(rest = q[seq_len(n_rest)], u = q[n_rest + seq_len(n_est)],
    v = q[n_rest + n_est + seq_len(n_par)])
}
# delays_lp: weight[d] * normal_lpdf for each parameter with sd > 0.
delay_params_log_prior <- function(d, params) {
  total <- 0
  for (k in seq_len(length(d$delay_params_groups) - 1L)) {
    for (s in seq.int(d$delay_params_groups[k], d$delay_params_groups[k + 1L] - 1L)) {
      if (d$delay_params_sd[s] > 0) {
        total <- total + d$delay_weight[k] *
          dnorm(params[s], d$delay_params_mean[s], d$delay_params_sd[s], log = TRUE)
      }
    }
  }
  total
}
delay_reference <- function(q, d, base = primary_rt_delay_reference) {
  d <- with_observation_defaults(with_delay_defaults(d))
  parts <- split_delay_coordinates(q, d)
  raw <- exp(parts$u)
  used <- d
  used$delay_np_pmf <- combined_np_pmf(d, raw)
  used$delay_params <- delay_params_value(d, parts$v)
  value <- observation_reference(parts$rest, with_delay_pmfs(used), base)
  delay_np_log_prior <- sum(dgamma(raw, shape = d$delay_np_est_alpha, rate = 1, log = TRUE))
  delay_np_log_jacobian <- sum(parts$u)
  value$delay_np_est_raw <- raw
  value$delay_np_pmf_use <- used$delay_np_pmf
  value$obs_reports <- truncated_reports(value$reports, used)
  # The likelihood reads the observed reports, as upstream's report_lp does.
  dispersion <- if (d$overdispersion_index > 0L) value$params[d$overdispersion_index]
    else d$reporting_overdispersion
  mu <- value$obs_reports[d$case_times]
  log_lik <- d$obs_weight * if (d$observation_family == 1L) {
    dnbinom(d$cases, size = 1 / dispersion^2, mu = mu, log = TRUE)
  } else dpois(d$cases, mu, log = TRUE)
  value$log_density <- value$log_density - sum(value$log_lik) + sum(log_lik)
  value$log_lik <- log_lik
  delay_params_prior <- delay_params_log_prior(d, used$delay_params)
  delay_params_jacobian <- sum(parts$v[is.finite(d$delay_params_lower)])
  value$delay_params <- used$delay_params
  # Generated quantities. Back-calculation rebuilds the generation time from
  # the drawn delay parameters (delay_params_sample) for gen_R and the growth
  # rate; otherwise the growth rate uses the model's generation time.
  growth_gt <- value$gt_rev_pmf
  if (identical(as.integer(d$estimate_r), 0L)) {
    sampled <- used
    sampled$delay_params <- d$delay_params_sample
    g <- compose_pmf(delay_components(sampled, d$delay_id_generation_time))
    growth_gt <- rev(c(0, g[-1] / sum(g[-1])))
    value$gen_R <- cori_rt_reference(value$infections, d$seeding_time, growth_gt,
      d$rt_half_window)
  }
  value$r <- growth_rate_reference(value$infections, d$seeding_time, growth_gt,
    d$growth_method)
  value$log_prior <- value$log_prior + delay_np_log_prior + delay_np_log_jacobian +
    delay_params_prior + delay_params_jacobian
  value$transform_log_jacobian <- value$transform_log_jacobian + delay_np_log_jacobian +
    delay_params_jacobian
  value$log_density <- value$log_density + delay_np_log_prior + delay_np_log_jacobian +
    delay_params_prior + delay_params_jacobian
  value
}
# Upstream receives the ragged components themselves and composes them.
delay_stan_data <- function(d) {
  d <- with_delay_defaults(d)
  # The composed PMFs only size fields that are replaced below, so parametric
  # components may use placeholder parameter values here.
  placeholder <- d
  placeholder$delay_params <- d$delay_params_lower + 1
  s <- observation_stan_data(with_delay_pmfs(placeholder))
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
  n_p <- length(d$delay_params_groups) - 1L
  s$delay_n_p <- n_p
  s$delay_n_np <- length(d$delay_np_pmf_groups) - 1L
  s$delay_max <- as.array(as.integer(d$delay_max))
  s$delay_dist <- as.array(as.integer(d$delay_dist))
  s$delay_params_length <- length(d$delay_params_lower)
  s$delay_params_lower <- as.array(as.numeric(d$delay_params_lower))
  s$delay_params_mean <- as.array(as.numeric(d$delay_params_mean))
  s$delay_params_sd <- as.array(as.numeric(d$delay_params_sd))
  s$delay_params_groups <- as.array(as.integer(d$delay_params_groups))
  s$delay_weight <- as.array(as.integer(d$delay_weight))
  s$delay_types_p <- as.array(as.integer(d$delay_types_p))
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
  used$delay_params <- delay_params_value(d, parts$v)
  p <- observation_stan_parameters(parts$rest, with_delay_pmfs(used))
  p$delay_params <- as.array(used$delay_params)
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
