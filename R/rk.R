# Private interface to the compiled entries of the @brm models (src/rk_*,
# generated from inst/dev/rk/generated/brm_models.jl by
# inst/dev/rk/package/vendor.sh). The input is the data list EpiNow2 assembles
# for estimate_infections.stan, estimate_secondary.stan or
# estimate_truncation.stan. This file only validates it and renames fields: the
# models' own data, the transforms, every model equation and the gradient are in
# the generated code. Unconstrained points are in the compiled programs'
# coordinates, which differ from Stan's: the infections program samples the
# initial reproduction number where Stan samples the mean of log R, and
# standardised weekly steps.

# Stan data fields every model reads under upstream's names: the delays and the
# estimated parameters.
.rk_delay_fields <- c(
  "delay_np_pmf", "delay_np_pmf_groups", "delay_types_groups",
  "delay_types_id", "delay_np_est_groups", "delay_np_est_alpha",
  "delay_np_est_pos", "delay_id_truncation", "delay_types_p", "delay_max",
  "delay_dist", "delay_params_lower", "delay_params_mean", "delay_params_sd",
  "delay_params_groups", "delay_weight", "params_lower", "params_upper",
  "prior_dist", "prior_dist_params"
)

# Those the models of a reported series read as well: how it is reported.
.rk_shared_fields <- c(
  .rk_delay_fields, "week_effect", "day_of_week", "obs_scale",
  "delay_id_reporting", "any_accumulate", "accumulate"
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
  missing <- setdiff(required, names(s))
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

# Optional runtime delay extensions (empty = upstream Stan defaults):
# integer per-delay shift (BRM censored_pmf convention), Form-2 log-scale
# flag (0 = upstream independent normals, nonzero = bivariate normal on
# (log a, log b)), and Form-2 log correlation.
.rk_delay_extension <- function(s) {
  list(
    delay_shift = if (is.null(s$delay_shift)) {
      integer()
    } else {
      as.integer(s$delay_shift)
    },
    delay_prior_log = if (is.null(s$delay_prior_log)) {
      integer()
    } else {
      as.integer(s$delay_prior_log)
    },
    delay_prior_corr = if (is.null(s$delay_prior_corr)) {
      numeric()
    } else {
      as.numeric(s$delay_prior_corr)
    }
  )
}

#' Rename estimate_infections Stan data to the compiled entries' fields
#'
#' @param stan_data The list `create_stan_data()` returns for
#'   `estimate_infections`.
#' @param delay_params_sample Sampled delay parameters, empty when the delays
#'   are estimated.
#' @return The fields by name.
#' @keywords internal
#' @noRd
.rk_stan_data <- function(stan_data, delay_params_sample = numeric()) {
  s <- stan_data
  lookup <- .rk_parameters(s, c(
    "t", "seeding_time", "horizon", "estimate_r", "fixed", "M", "L",
    "gp_type", "nu", "w0", "stationary", "future_fixed", "fixed_from",
    "bp_n", "model_type", "likelihood", "obs_weight", "n_params_variable",
    "params_fixed_lookup", "params_variable_lookup", "params_value",
    "n_init_priors", "cases", "case_times", "breakpoints", "use_pop",
    "pop_floor", "future_time", "backcalc_prior", "shifted_cases",
    "rt_half_window", "growth_method", "delay_id_generation_time",
    .rk_shared_fields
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
  ), .rk_delay_extension(s))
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
  data
}

#' Rename estimate_secondary Stan data to the compiled entries' fields
#'
#' @param stan_data The list `estimate_secondary()` assembles for
#'   `estimate_secondary`.
#' @return The fields by name.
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
    "params_variable_lookup", "params_value", .rk_shared_fields
  ), "estimate_secondary")
  # Upstream scores the observations after the burn-in at obs_time, with
  # weight 1 whatever obs_weight is.
  times <- s$burn_in + as.integer(s$obs_time)
  data <- lapply(s[.rk_shared_fields], as.vector)
  c(data, lapply(s[flags], function(x) x != 0), list(
    primary = as.numeric(s$primary), obs = as.integer(s$obs),
    n_time = s$t, predict = s$t,
    cases = as.integer(s$obs[times]), case_times = times,
    observation_family = s$model_type,
    obs_weight = if (s$likelihood != 0L) 1 else 0,
    param_id_dispersion = lookup$variable("reporting_overdispersion"),
    param_id_fraction = lookup$variable("fraction_observed"),
    reporting_overdispersion = lookup$fixed("reporting_overdispersion", 0.25),
    fraction_observed = lookup$fixed("fraction_observed", 1)
  ), .rk_delay_extension(s))
}

#' Rename estimate_truncation Stan data to the compiled entries' fields
#'
#' @param stan_data The list `estimate_truncation()` assembles for
#'   `estimate_truncation`.
#' @return The fields by name.
#' @keywords internal
#' @noRd
.rk_truncation_stan_data <- function(stan_data) {
  s <- stan_data
  lookup <- .rk_parameters(s, c(
    "t", "obs_sets", "obs", "obs_dist", "model_type", "likelihood",
    "n_params_variable", "params_fixed_lookup", "params_variable_lookup",
    "params_value", .rk_delay_fields
  ), "estimate_truncation")
  if (!identical(dim(s$obs), as.integer(c(s$t, s$obs_sets)))) {
    stop("obs must have a row for each day and a column for each snapshot")
  }
  c(lapply(s[.rk_delay_fields], as.vector), list(
    snapshots = as.integer(s$obs), obs_dist = as.integer(s$obs_dist),
    n_time = s$t, observation_family = s$model_type,
    # Upstream's weight is 1 whatever obs_weight is.
    obs_weight = if (s$likelihood != 0L) 1 else 0,
    param_id_dispersion = lookup$variable("reporting_overdispersion"),
    param_id_sigma = lookup$variable("sigma"),
    reporting_overdispersion = lookup$fixed("reporting_overdispersion", 0.25),
    sigma = lookup$fixed("sigma", 0)
  ), .rk_delay_extension(s))
}

#' Add named values to a list of inputs, replacing those of the same name
#' @keywords internal
#' @noRd
.rk_join <- function(inputs, values) {
  inputs[names(values)] <- values
  inputs
}

#' Prepare the compiled model for one data set
#'
#' Renames the Stan data's fields and runs the model's two data entries once,
#' so that no later call rebuilds data-only work: the first derives the model's
#' own data from upstream's, the second what the density needs of them.
#'
#' @inheritParams .rk_stan_data
#' @param model The Stan model the data are for: `"estimate_infections"`,
#'   `"estimate_secondary"` or `"estimate_truncation"`.
#' @return A list: `inputs`, every entry's inputs but the unconstrained point,
#'   and `model`.
#' @keywords internal
#' @noRd
.rk_prepare <- function(stan_data, delay_params_sample = numeric(),
                        model = "estimate_infections") {
  program <- .rk_program(model)
  inputs <- program$map(stan_data, delay_params_sample)
  inputs <- .rk_join(inputs, program$inputs(inputs))
  list(inputs = .rk_join(inputs, program$data(inputs)), model = model)
}

#' The compiled program of one Stan model
#'
#' @inheritParams .rk_prepare
#' @return A list: `map`, the renaming of Stan's data; `inputs` and `data`, the
#'   data entries; `lp` and `lp_gradient`, the density and its gradient; and
#'   `paths`, the trajectories by name.
#' @keywords internal
#' @noRd
.rk_program <- function(model) {
  without_sample <- function(map) {
    function(stan_data, delay_params_sample) {
      if (length(delay_params_sample) > 0) {
        stop(model, " takes no sampled delay parameters")
      }
      map(stan_data)
    }
  }
  switch(model,
    estimate_infections = list(
      map = .rk_stan_data, inputs = .rk_epinow2_inputs,
      data = .rk_epinow2_data, lp = .rk_epinow2_lp,
      lp_gradient = .rk_epinow2_lp_gradient, paths = .rk_epinow2_paths
    ),
    estimate_secondary = list(
      map = without_sample(.rk_secondary_stan_data),
      inputs = .rk_epinow2_secondary_inputs,
      data = .rk_epinow2_secondary_data,
      lp = .rk_epinow2_secondary_lp,
      lp_gradient = .rk_epinow2_secondary_lp_gradient,
      # An entry of one value returns it without its name.
      paths = function(inputs) {
        list(secondary = .rk_epinow2_secondary_paths(inputs))
      }
    ),
    estimate_truncation = list(
      map = without_sample(.rk_truncation_stan_data),
      inputs = .rk_epinow2_truncation_inputs,
      data = .rk_epinow2_truncation_data,
      lp = .rk_epinow2_truncation_lp,
      lp_gradient = .rk_epinow2_truncation_lp_gradient,
      # The program keys each count's log likelihood by observed site, and
      # this model observes `cases` alone.
      paths = function(inputs) {
        paths <- .rk_epinow2_truncation_paths(inputs)
        paths[["pointwise"]] <- paths[["pointwise"]][["cases"]]
        paths
      }
    ),
    stop("no compiled program for ", model)
  )
}

#' The prepared inputs at an unconstrained point
#' @keywords internal
#' @noRd
.rk_at <- function(prepared, unconstrained) {
  if (!is.numeric(unconstrained)) {
    stop("the unconstrained point must be a numeric vector")
  }
  .rk_join(
    prepared$inputs, list(unconstrained = as.numeric(unconstrained))
  )
}

#' Log density, and optionally its gradient, of the compiled model
#'
#' @param prepared The result of `.rk_prepare()`.
#' @param unconstrained A point in the compiled program's coordinates.
#' @param gradient Whether to return the gradient as well.
#' @return The log density, or with `gradient = TRUE` a list of `value` and
#'   `gradient`.
#' @keywords internal
#' @noRd
.rk_log_prob <- function(prepared, unconstrained, gradient = FALSE) {
  program <- .rk_program(prepared$model)
  inputs <- .rk_at(prepared, unconstrained)
  if (!gradient) {
    return(program$lp(inputs))
  }
  result <- program$lp_gradient(inputs)
  list(value = result$value, gradient = result$gradient$unconstrained)
}

#' Trajectories of the compiled model at one point
#'
#' @inheritParams .rk_log_prob
#' @param which The trajectories to return, by default all of the model's:
#'   `R`, `infections`, `reports`, `obs_reports`, `R_adj`, `gen_R` and `r` for
#'   `estimate_infections`, `secondary` for `estimate_secondary`, and for
#'   `estimate_truncation` the expected counts of the earlier snapshots
#'   `trunc_obs`, every snapshot reconstructed `recon_obs`, the reversed
#'   cumulative delay `truncation_cmf` and each count's log likelihood
#'   `pointwise`.
#' @return A named list of the trajectories.
#' @keywords internal
#' @noRd
.rk_trajectories <- function(prepared, unconstrained, which = NULL) {
  paths <- .rk_program(prepared$model)$paths(.rk_at(prepared, unconstrained))
  if (is.null(which)) {
    return(paths)
  }
  unknown <- setdiff(which, names(paths))
  if (length(unknown) > 0) {
    stop(
      prepared$model, " has no trajectory ",
      paste(unknown, collapse = ", ")
    )
  }
  paths[which]
}

# Coordinate block names of the compiled estimate_infections program, in the
# order of its unconstrained points (COORDINATE_BLOCKS in
# inst/dev/rk/generated/daily.jl).
.rk_coordinate_blocks <- c(
  "day_of_week_simplex", "delay_params_free", "delay_params_pos",
  "delay_params_flat", "delay_params_bvn_z", "delay_np_est_raw", "params",
  "R0", "initial_infections", "bp_sd", "gp_noise", "bp_raw"
)

# Fields that must agree between the source and destination days of a daily
# carry (the same as inst/dev/rk/browser/daily_carry.mjs checks).
.rk_carry_shared_fields <- c(
  "week_effect", "gp_on", "gp_type", "estimate_r", "gp_stationary",
  "gp_future_fixed", "seeding_time", "gp_fixed_from", "bp_prior_sd",
  "rt_prior_lower", "rt_prior_upper", "params_lower", "params_upper",
  "delay_params_lower", "delay_np_est_alpha"
)

#' Coordinate layout of a prepared compiled estimate_infections model
#'
#' @param prepared The result of `.rk_prepare()` for `"estimate_infections"`.
#' @return A list with `blocks`, the named lengths of the coordinate blocks in
#'   the program's order, and `n`, the number of coordinates.
#' @keywords internal
#' @noRd
.rk_coordinate_layout <- function(prepared) {
  if (!identical(prepared$model, "estimate_infections")) {
    stop("coordinate layout is only defined for estimate_infections")
  }
  blocks <- as.integer(.rk_epinow2_coordinate_layout(prepared$inputs))
  names(blocks) <- .rk_coordinate_blocks
  list(blocks = blocks, n = sum(blocks))
}

#' Number of new coordinates added by carrying from one day to a later day
#'
#' @param src,dst Prepared `"estimate_infections"` models from `.rk_prepare()`.
#' @return Non-negative integer count of standard normal draws required by
#'   `.rk_daily_carry()`.
#' @keywords internal
#' @noRd
.rk_daily_carry_n_new <- function(src, dst) {
  n_new <- .rk_coordinate_layout(dst)$n - .rk_coordinate_layout(src)$n
  if (n_new < 0L) {
    stop("destination day has fewer coordinates than source day")
  }
  n_new
}

#' Carry an unconstrained draw from an earlier day's model to a later day's
#'
#' Executes the daily carry compiled from `inst/dev/rk/generated/daily.jl`:
#' FFT basis rotation and prior draws for added coordinates
#' (`daily_carry_rotation`), `R` evaluation on both days, and log-R re-centring
#' (`daily_carry_recentre`).
#'
#' @param src,dst Prepared `"estimate_infections"` models from `.rk_prepare()`.
#' @param unconstrained A draw of `src` in the program's coordinates.
#' @param new_normals Optional standard normal vector of length
#'   `.rk_daily_carry_n_new(src, dst)`; drawn via `stats::rnorm()` if `NULL`.
#' @param lp_src Optional log density of `src` at `unconstrained`; computed via
#'   `.rk_log_prob()` when `NULL`.
#' @param max_terms Maximum Taylor terms for the matrix-free `exp(G)` rotation.
#' @return A list with `unconstrained` (the carried point of `dst`), `log_new`
#'   (log prior density of the added coordinates), `log_jacobian` (of the
#'   carry, zero unless the initial Rt prior is bounded), `p0` (exact proposal
#'   log density `lp_src + log_new - log_jacobian`), `lp_src`, and
#'   `new_normals`. When re-centring moves the initial Rt outside its prior's
#'   bounds, where `dst` has no density, its coordinate, `log_jacobian` and
#'   `p0` are `NaN`.
#' @keywords internal
#' @noRd
.rk_daily_carry <- function(src, dst, unconstrained, new_normals = NULL,
                            lp_src = NULL, max_terms = 400L) {
  if (!identical(src$model, "estimate_infections") ||
    !identical(dst$model, "estimate_infections")) {
    stop("daily carry is only defined for estimate_infections")
  }
  s <- src$inputs
  d <- dst$inputs
  for (field in .rk_carry_shared_fields) {
    if (!identical(s[[field]], d[[field]])) {
      stop("source and destination days differ in ", field)
    }
  }
  n_new <- .rk_daily_carry_n_new(src, dst)
  if (is.null(new_normals)) {
    new_normals <- stats::rnorm(n_new)
  } else if (!is.numeric(new_normals) || length(new_normals) != n_new ||
    !all(is.finite(new_normals))) {
    stop("new_normals must be a finite numeric vector of length ", n_new)
  }
  if (is.null(lp_src)) {
    lp_src <- .rk_log_prob(src, unconstrained)
  } else if (!is.numeric(lp_src) || length(lp_src) != 1L ||
    !is.finite(lp_src)) {
    stop("lp_src must be a single finite number")
  }
  src_layout <- .rk_coordinate_layout(src)$blocks
  dst_layout <- .rk_coordinate_layout(dst)$blocks
  rotated <- .rk_epinow2_daily_carry_rotation(list(
    unconstrained = as.numeric(unconstrained),
    new_normals = as.numeric(new_normals),
    src_layout = src_layout, dst_layout = dst_layout,
    gp_on = s$gp_on, gp_type = s$gp_type, bp_prior_sd = s$bp_prior_sd,
    max_terms = as.integer(max_terms),
    src_gp_dim = s$gp_dim, src_gp_L = s$gp_L,
    dst_gp_dim = d$gp_dim, dst_gp_L = d$gp_L
  ))
  if (anyNA(rotated$carried) || is.nan(rotated$log_new)) {
    stop(
      "daily carry failed: incompatible days, unsupported model ",
      "(periodic GP or estimate_r == 0), or rotation did not converge"
    )
  }
  recentred <- .rk_epinow2_daily_carry_recentre(list(
    carried = rotated$carried,
    src_R = .rk_trajectories(src, unconstrained, "R")$R,
    dst_R = .rk_trajectories(dst, rotated$carried, "R")$R,
    src_n_centre = s$n_centre, dst_layout = dst_layout,
    rt_prior_lower = s$rt_prior_lower, rt_prior_upper = s$rt_prior_upper
  ))
  list(
    unconstrained = recentred$recentred,
    log_new = rotated$log_new,
    log_jacobian = recentred$log_jacobian,
    p0 = lp_src + rotated$log_new - recentred$log_jacobian,
    lp_src = lp_src,
    new_normals = new_normals
  )
}
