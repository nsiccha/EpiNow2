# Independent R oracle for upstream's two simulation programs,
# simulate_infections.stan and simulate_secondary.stan (EpiNow2 main 636d4b43,
# MIT EpiForecasts): per draw, the deterministic values report_rng reads. It
# reuses the delay, growth and secondary oracles of the estimating models and
# shares no code with the RK model. No fits, chains or compilation.
source("inst/dev/rk/evidence/secondary/reference.R")

# A draw's delays: its parametric delay parameters and the nonparametric PMFs
# the simulation reads (upstream's data delay_np_pmf).
with_draw_delays <- function(s, draw) {
  d <- s
  d$delay_params <- as.numeric(draw$delay_params)
  d$delay_np_pmf <- as.numeric(draw$delay_np_pmf)
  d
}

# Upstream get_delay_rev_pmf with left truncation, as the generation time is
# read: no mass at lag zero, renormalised, reversed.
generation_rev_pmf <- function(d) {
  pmf <- compose_pmf(delay_components(d, d$delay_id_generation_time))
  rev(c(0, pmf[-1] / sum(pmf[-1])))
}

# simulate_infections.stan for one draw: generate_infections from the given R
# and initial infections (scaled by the growth rate with initial_as_scale, as
# forecast_infections() sets it; as given without, as simulate_infections()
# sets it), the reporting convolution, the day of the week effect, truncation
# over the whole series, scaling, and calculate_growth.
simulate_infections_reference <- function(s, draw, initial_as_scale) {
  d <- with_draw_delays(s, draw)
  params <- as.numeric(draw$params)
  fraction <- secondary_param(s, s$param_id_fraction_observed, params)
  dispersion <- secondary_param(s, s$param_id_reporting_overdispersion,
    params)
  pop <- secondary_param(s, s$param_id_pop, params)
  gt <- generation_rev_pmf(d)
  R <- as.numeric(draw$R)
  n <- length(R)
  seeding <- s$seeding_time
  growth <- growth_reference(R[1], gt, 1e-3, 100L)
  infections <- numeric(seeding + n)
  infections[1] <- if (initial_as_scale) {
    seed <- exp(draw$initial_infections - growth * seeding)
    if (s$obs_scale != 0) seed / fraction else seed
  } else {
    exp(draw$initial_infections)
  }
  if (seeding > 1) {
    for (t in 2:seeding) infections[t] <- infections[t - 1] * exp(growth)
  }
  # Upstream renewal_infections, with depletion on every day for use_pop 2
  # and on the last future_time days for use_pop 1.
  cumulative <- sum(infections[seq_len(seeding)])
  for (day in seq_len(n)) {
    t <- day + seeding
    inds <- seq.int(max(1, t - length(gt) + 1), t)
    infectiousness <- sum(infections[inds] * tail(gt, length(inds)))
    if (s$use_pop == 2L || (s$use_pop == 1L && day > n - s$future_time)) {
      susceptible <- max(s$pop_floor, pop - cumulative)
      infections[t] <- susceptible *
        max(0, -expm1(-R[day] * infectiousness / susceptible))
    } else {
      infections[t] <- R[day] * infectiousness
    }
    cumulative <- cumulative + infections[t]
  }
  reports <- if (s$delay_id_reporting > 0L) {
    pmf <- compose_pmf(delay_components(d, s$delay_id_reporting))
    convolve_reference(infections, pmf)[seeding + seq_len(n)]
  } else {
    infections[seeding + seq_len(n)]
  }
  if (s$week_effect > 1) {
    simplex <- as.numeric(draw$day_of_week_simplex)
    reports <- reports * (s$week_effect * simplex[s$day_of_week])
  }
  d$n_centre <- n
  d$any_accumulate <- FALSE
  reports <- truncated_reports(reports, d)
  if (s$obs_scale != 0) reports <- reports * fraction
  list(
    infections = infections, reports = reports,
    r = growth_rate_reference(infections, seeding, gt, s$growth_method),
    dispersion = dispersion
  )
}

# simulate_secondary.stan for one draw: the draw's primary, scaled and
# convolved with the reporting delay plus 1e-5, calculate_secondary from day
# predict = t - horizon + 1 on, the day of the week effect and truncation over
# the whole series; never accumulated. Upstream keeps the last horizon days,
# or all with all_dates.
simulate_secondary_reference <- function(s, draw, horizon) {
  d <- with_draw_delays(s, draw)
  params <- as.numeric(draw$params)
  fraction <- secondary_param(s, s$param_id_fraction_observed, params)
  dispersion <- secondary_param(s, s$param_id_reporting_overdispersion,
    params)
  primary <- as.numeric(draw$primary)
  scaled <- if (s$obs_scale != 0) primary * fraction else primary
  convolved <- if (s$delay_id_reporting > 0L) {
    1e-5 + convolve_reference(scaled,
      compose_pmf(delay_components(d, s$delay_id_reporting)))
  } else {
    1e-5 + scaled
  }
  secondary <- calculate_secondary_reference(scaled, convolved, s$obs, s,
    s$t - horizon + 1L)
  if (s$week_effect > 1) {
    simplex <- as.numeric(draw$day_of_week_simplex)
    secondary <- secondary * (s$week_effect * simplex[s$day_of_week])
  }
  d$n_centre <- s$t
  d$any_accumulate <- FALSE
  list(secondary = truncated_reports(secondary, d), dispersion = dispersion)
}
