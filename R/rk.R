# Private interface to the compiled entries of the ReactiveKernelsPPL models
# (src/rk_*, generated from inst/dev/rk/generated/primary.jl by
# inst/dev/rk/package/vendor.sh). The input is the data list EpiNow2 assembles
# for estimate_infections.stan or estimate_secondary.stan. This file only
# validates it, renames fields and permutes unconstrained coordinates: the
# transforms, every model equation and the gradient are in the generated code.

# Stan data fields both models read under upstream's names: the delays, the
# estimated parameters and the observation model.
.rk_shared_fields <- c(
  "week_effect", "day_of_week", "obs_scale", "delay_np_pmf",
  "delay_np_pmf_groups", "delay_types_groups", "delay_types_id",
  "delay_id_reporting", "delay_np_est_groups", "delay_np_est_alpha",
  "delay_np_est_pos", "delay_id_truncation", "any_accumulate", "accumulate",
  "delay_types_p", "delay_max", "delay_dist", "delay_params_lower",
  "delay_params_mean", "delay_params_sd", "delay_params_groups",
  "delay_weight", "params_lower", "params_upper", "prior_dist",
  "prior_dist_params"
)

#' Check Stan data for the compiled models and look up its parameters
#'
#' @param s Stan data.
#' @param required The fields the model needs.
#' @param model The Stan model's name, for messages.
#' @return A list of two functions of a parameter's name: `variable`, its
#'   position among the estimated parameters, or 0, and `fixed(name,
#'   unused)`, its fixed value, or `unused`.
#' @keywords internal
#' @noRd
.rk_parameters <- function(s, required, model) {
  if (!is.list(s) || is.null(names(s)) || anyDuplicated(names(s))) {
    stop("stan_data must be a list with unique names")
  }
  missing <- setdiff(c(required, .rk_shared_fields), names(s))
  if (length(missing) > 0) {
    stop("stan_data is missing ", model, " fields: ", toString(missing))
  }
  if (length(s$prior_dist_params) != 2L * s$n_params_variable ||
    anyNA(s$prior_dist) || any(!s$prior_dist %in% 0:2)) {
    stop("the compiled model requires normal, gamma or lognormal priors")
  }
  variable <- function(name) {
    id <- s[[paste0("param_id_", name)]]
    if (is.null(id) || id == 0L) {
      return(0L)
    }
    as.integer(s$params_variable_lookup[id])
  }
  fixed <- function(name, unused) {
    id <- s[[paste0("param_id_", name)]]
    if (is.null(id) || id == 0L || variable(name) > 0L) {
      return(unused)
    }
    as.numeric(s$params_value[s$params_fixed_lookup[id]])
  }
  list(variable = variable, fixed = fixed)
}

#' Map estimate_infections Stan data onto the compiled model's data
#'
#' @param stan_data The list `create_stan_data()` returns for
#'   `estimate_infections`.
#' @param delay_params_sample Sampled delay parameters, empty when the delays
#'   are estimated.
#' @return A list: `data`, the model's data by name, and `order`, for each of
#'   the model's unconstrained coordinates, its position in Stan's.
#' @keywords internal
#' @noRd
.rk_stan_data <- function(stan_data, delay_params_sample = numeric()) {
  s <- stan_data
  lookup <- .rk_parameters(s, c(
    "t", "seeding_time", "horizon", "estimate_r", "fixed", "M", "L",
    "gp_type", "nu", "w0", "stationary", "future_fixed", "fixed_from",
    "bp_n", "model_type", "likelihood", "obs_weight", "n_params_variable",
    "params_fixed_lookup", "params_variable_lookup", "params_value",
    "delay_params_length", "delay_np_est_length", "n_init_priors", "cases",
    "case_times", "breakpoints", "use_pop", "pop_floor", "future_time",
    "backcalc_prior", "shifted_cases", "rt_half_window", "growth_method",
    "delay_id_generation_time"
  ), "estimate_infections")
  variable <- lookup$variable
  fixed <- lookup$fixed
  gp <- s$fixed == 0L
  if (!gp && (variable("alpha") > 0L || variable("rho") > 0L)) {
    stop("a disabled GP cannot have estimated hyperparameters")
  }
  # Names shared with Stan are copied unchanged.
  shared <- c(
    .rk_shared_fields, "cases", "case_times", "seeding_time", "bp_n",
    "breakpoints", "delay_id_generation_time", "use_pop", "pop_floor",
    "future_time", "estimate_r", "backcalc_prior", "shifted_cases",
    "rt_half_window", "growth_method", "gp_type", "nu", "w0"
  )
  data <- lapply(s[shared], as.vector)
  data <- c(data, list(
    n_time = s$t - s$seeding_time,
    n_centre = s$t - s$seeding_time - s$horizon,
    # Constants of estimate_infections.stan, rt_lp and generate_infections.
    initial_sd = 2, initial_window = 7L, bp_prior_sd = 0.1,
    initial_as_scale = TRUE,
    growth_tolerance = 1e-3, growth_max_steps = 100L,
    obs_weight = if (s$likelihood != 0L) s$obs_weight else 0,
    gp_on = gp, gp_M = s$M, gp_L = s$L,
    gp_future_fixed = as.logical(s$future_fixed),
    gp_fixed_from = s$fixed_from, gp_stationary = as.logical(s$stationary),
    observation_family = s$model_type,
    param_id_alpha = variable("alpha"), param_id_rho = variable("rho"),
    param_id_dispersion = variable("reporting_overdispersion"),
    param_id_fraction = variable("fraction_observed"),
    param_id_pop = variable("pop"),
    alpha_value = if (gp) fixed("alpha", 0) else 0,
    rho_value = if (gp) fixed("rho", 0) else 1,
    reporting_overdispersion = fixed("reporting_overdispersion", 0.25),
    fraction_observed = fixed("fraction_observed", 1),
    pop = fixed("pop", 0),
    delay_params_sample = as.numeric(delay_params_sample)
  ))
  if (s$estimate_r != 0L) {
    if (s$n_init_priors != 1L || s$init_param_ids[1] != s$param_id_R0 ||
      length(s$init_dist_params) != 2L || !s$init_dists[1] %in% 0:2) {
      stop(
        "the compiled model requires one normal, gamma or lognormal ",
        "initial Rt prior"
      )
    }
    data <- c(data, list(
      rt_prior_dist = s$init_dists[1], rt_prior_lower = s$init_lower[1],
      rt_prior_upper = s$init_upper[1], rt_meanlog = s$init_dist_params[1],
      rt_sdlog = s$init_dist_params[2]
    ))
  } else {
    data <- c(data, list(
      rt_prior_dist = 0L, rt_prior_lower = 0, rt_prior_upper = Inf,
      rt_meanlog = 0, rt_sdlog = 1
    ))
  }
  # Stan declares the day-of-week simplex last; the model lays it out first.
  # Every other coordinate keeps Stan's order.
  n <- s$n_params_variable +
    (if (gp) s$M * (if (s$gp_type == 1L) 2L else 1L) else 0L) +
    2L * s$estimate_r + s$bp_n + as.integer(s$bp_n > 0L) +
    s$delay_params_length + s$delay_np_est_length + s$week_effect - 1L
  week <- n - s$week_effect + 1L + seq_len(s$week_effect - 1L)
  order <- c(week, setdiff(seq_len(n), week))
  list(data = data, order = as.integer(order))
}

#' Map estimate_secondary Stan data onto the compiled model's data
#'
#' @param stan_data The list `estimate_secondary()` assembles for
#'   `estimate_secondary`.
#' @return A list: `data`, the model's data by name, and `order`, for each of
#'   the model's unconstrained coordinates, its position in Stan's.
#' @keywords internal
#' @noRd
.rk_secondary_stan_data <- function(stan_data) {
  s <- stan_data
  flags <- c(
    "cumulative", "historic", "primary_hist_additive", "current",
    "primary_current_additive"
  )
  lookup <- .rk_parameters(s, c(
    "t", "obs", "obs_time", "primary", "burn_in", flags, "model_type",
    "likelihood", "n_params_variable", "params_fixed_lookup",
    "params_variable_lookup", "params_value", "delay_params_length",
    "delay_np_est_length"
  ), "estimate_secondary")
  # Upstream scores the observations after the burn-in at obs_time, with
  # weight 1 whatever obs_weight is.
  times <- s$burn_in + as.integer(s$obs_time)
  data <- lapply(s[.rk_shared_fields], as.vector)
  data <- c(data, lapply(s[flags], function(x) x != 0), list(
    primary = as.numeric(s$primary), obs = as.integer(s$obs),
    n_time = s$t, predict = s$t,
    cases = as.integer(s$obs[times]), case_times = times,
    observation_family = s$model_type,
    obs_weight = if (s$likelihood != 0L) 1 else 0,
    param_id_dispersion = lookup$variable("reporting_overdispersion"),
    param_id_fraction = lookup$variable("fraction_observed"),
    reporting_overdispersion = lookup$fixed("reporting_overdispersion", 0.25),
    fraction_observed = lookup$fixed("fraction_observed", 1)
  ))
  # Stan declares the delays, the day-of-week simplex, then the parameters;
  # the model lays the simplex out first.
  n <- s$delay_params_length + s$delay_np_est_length + s$week_effect - 1L +
    s$n_params_variable
  week <- s$delay_params_length + s$delay_np_est_length +
    seq_len(s$week_effect - 1L)
  order <- c(week, setdiff(seq_len(n), week))
  list(data = data, order = as.integer(order))
}

#' Prepare the compiled model for one data set
#'
#' Maps the Stan data and runs the model's data entry once, so that no later
#' call rebuilds data-only work.
#'
#' @inheritParams .rk_stan_data
#' @param model The Stan model the data are for: `"estimate_infections"` or
#'   `"estimate_secondary"`.
#' @return A list: `inputs`, every entry's inputs but the unconstrained point,
#'   `order` (see `.rk_stan_data()`) and `model`.
#' @keywords internal
#' @noRd
.rk_prepare <- function(stan_data, delay_params_sample = numeric(),
                        model = "estimate_infections") {
  program <- .rk_program(model)
  mapped <- program$map(stan_data, delay_params_sample)
  list(
    inputs = c(mapped$data, program$data(mapped$data)),
    order = mapped$order,
    model = model
  )
}

#' The compiled program of one Stan model
#'
#' @inheritParams .rk_prepare
#' @return A list: `map`, the Stan data mapping; `data`, `lp` and
#'   `lp_gradient`, the data, density and gradient entries; and
#'   `trajectories`, the trajectory entries by name.
#' @keywords internal
#' @noRd
.rk_program <- function(model) {
  switch(model,
    estimate_infections = list(
      map = .rk_stan_data, data = .rk_epinow2_data, lp = .rk_epinow2_lp,
      lp_gradient = .rk_epinow2_lp_gradient,
      trajectories = list(
        R = .rk_epinow2_R, infections = .rk_epinow2_infections,
        reports = .rk_epinow2_reports, obs_reports = .rk_epinow2_obs_reports,
        R_adj = .rk_epinow2_R_adj, gen_R = .rk_epinow2_gen_R,
        r = .rk_epinow2_r
      )
    ),
    estimate_secondary = list(
      map = function(stan_data, delay_params_sample) {
        if (length(delay_params_sample) > 0) {
          stop("estimate_secondary takes no sampled delay parameters")
        }
        .rk_secondary_stan_data(stan_data)
      },
      data = .rk_epinow2_secondary_data, lp = .rk_epinow2_secondary_lp,
      lp_gradient = .rk_epinow2_secondary_lp_gradient,
      trajectories = list(secondary = .rk_epinow2_secondary)
    ),
    stop("no compiled program for ", model)
  )
}

#' The prepared inputs at an unconstrained point in Stan's order
#' @keywords internal
#' @noRd
.rk_at <- function(prepared, upars) {
  if (!is.numeric(upars) || length(upars) != length(prepared$order)) {
    stop(
      "upars must be a numeric vector of length ",
      length(prepared$order)
    )
  }
  inputs <- prepared$inputs
  inputs$unconstrained <- as.numeric(upars)[prepared$order]
  inputs
}

#' Log density, and optionally its gradient, of the compiled model
#'
#' @param prepared The result of `.rk_prepare()`.
#' @param upars Unconstrained parameters in the order of Stan's
#'   `log_prob()`.
#' @param gradient Whether to return the gradient as well.
#' @return The log density, or with `gradient = TRUE` a list of `value` and
#'   `gradient`, the gradient in Stan's order.
#' @keywords internal
#' @noRd
.rk_log_prob <- function(prepared, upars, gradient = FALSE) {
  program <- .rk_program(prepared$model)
  inputs <- .rk_at(prepared, upars)
  if (!gradient) {
    return(program$lp(inputs))
  }
  result <- program$lp_gradient(inputs)
  out <- numeric(length(upars))
  out[prepared$order] <- result$gradient$unconstrained
  list(value = result$value, gradient = out)
}

#' Trajectories of the compiled model at one point
#'
#' @inheritParams .rk_log_prob
#' @param which The trajectories to return, by default all of the model's:
#'   `R`, `infections`, `reports`, `obs_reports`, `R_adj`, `gen_R` and `r` for
#'   `estimate_infections`, `secondary` for `estimate_secondary`.
#' @return A named list of the trajectories.
#' @keywords internal
#' @noRd
.rk_trajectories <- function(prepared, upars, which = NULL) {
  entries <- .rk_program(prepared$model)$trajectories
  if (is.null(which)) {
    which <- names(entries)
  }
  unknown <- setdiff(which, names(entries))
  if (length(unknown) > 0) {
    stop(
      prepared$model, " has no trajectory ",
      paste(unknown, collapse = ", ")
    )
  }
  inputs <- .rk_at(prepared, upars)
  lapply(entries[which], function(entry) entry(inputs))
}
