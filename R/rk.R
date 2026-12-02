# Private marshalling for the compiled cuts. The input is the unchanged data
# list assembled for estimate_infections.stan. Unconstrained coordinates are
# permuted only; their transforms and all model mathematics stay in the model.
.rk_stan_data <- function(stan_data, delay_params_sample = numeric()) {
  s <- stan_data
  if (!is.list(s) || anyDuplicated(names(s))) {
    stop("stan_data must be a list with unique names")
  }
  required <- c(
    "t", "seeding_time", "horizon", "estimate_r", "fixed", "M", "gp_type",
    "bp_n", "week_effect", "n_params_variable", "params_fixed_lookup",
    "params_variable_lookup", "params_value", "params_lower", "params_upper",
    "prior_dist", "prior_dist_params", "delay_params_length",
    "delay_np_est_length", "n_init_priors"
  )
  if (!all(required %in% names(s))) {
    stop("stan_data is missing estimate_infections fields")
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
  alpha <- variable("alpha")
  rho <- variable("rho")
  gp <- s$fixed == 0L
  if (!gp && (alpha > 0L || rho > 0L)) {
    stop("a disabled GP cannot have variable hyperparameters")
  }
  all_params <- seq_len(s$n_params_variable)
  rest <- setdiff(all_params, c(alpha, rho))
  index <- function(name) {
    k <- variable(name)
    if (k == 0L) {
      return(0L)
    }
    match(k, rest)
  }
  if (length(s$prior_dist_params) != 2L * s$n_params_variable ||
    anyNA(s$prior_dist) || any(!s$prior_dist %in% 0:2)) {
    stop("the RK cut requires normal, gamma or lognormal parameter priors")
  }
  pair <- function(k) c(2L * k - 1L, 2L * k)
  hyper <- function(name, k, prior_names) {
    values <- list(
      estimated = k > 0L, value = fixed(name, 0),
      lower = if (k > 0L) s$params_lower[k] else 0,
      upper = if (k > 0L) s$params_upper[k] else Inf,
      prior_dist = if (k > 0L) s$prior_dist[k] else 2L
    )
    names(values) <- paste0(name, "_", names(values))
    values[prior_names] <- as.list(
      if (k > 0L) s$prior_dist_params[pair(k)] else c(0, 1)
    )
    values
  }
  # Names shared with Stan are copied without evaluating any model recipe.
  shared <- c(
    "cases", "case_times", "seeding_time", "bp_n", "breakpoints",
    "week_effect", "day_of_week", "obs_scale", "delay_np_pmf",
    "delay_np_pmf_groups", "delay_types_groups", "delay_types_id",
    "delay_id_generation_time", "delay_id_reporting", "delay_np_est_groups",
    "delay_np_est_alpha", "delay_np_est_pos", "delay_id_truncation",
    "any_accumulate", "accumulate", "delay_types_p", "delay_max",
    "delay_dist", "delay_params_lower", "delay_params_mean", "delay_params_sd",
    "delay_params_groups", "delay_weight", "use_pop", "pop_floor",
    "future_time", "estimate_r", "backcalc_prior", "shifted_cases",
    "rt_half_window", "growth_method", "gp_type", "nu", "w0"
  )
  if (!all(shared %in% names(s))) {
    stop("stan_data is missing delay, observation or trajectory fields")
  }
  data <- lapply(s[shared], as.vector)
  data <- c(
    data, list(
      n_time = s$t - s$seeding_time,
      n_centre = s$t - s$seeding_time - s$horizon,
      # Constants in estimate_infections.stan, rt_lp and generate_infections.
      initial_sd = 2, initial_window = 7L, bp_prior_sd = 0.1,
      growth_tolerance = 1e-3, growth_max_steps = 100L,
      obs_weight = if (s$likelihood != 0L) s$obs_weight else 0,
      gp_on = gp, gp_M = s$M, gp_L = s$L,
      gp_future_fixed = as.logical(s$future_fixed),
      gp_fixed_from = s$fixed_from, gp_stationary = as.logical(s$stationary),
      observation_family = s$model_type,
      reporting_overdispersion = fixed("reporting_overdispersion", 0.25),
      overdispersion_index = index("reporting_overdispersion"),
      fraction_observed = fixed("fraction_observed", 1),
      fraction_index = index("fraction_observed"),
      pop = fixed("pop", 0), pop_index = index("pop"),
      params_lower = as.vector(s$params_lower[rest]),
      params_upper = as.vector(s$params_upper[rest]),
      prior_dist = as.vector(s$prior_dist[rest]),
      prior_dist_params = as.vector(s$prior_dist_params[
        as.vector(rbind(2L * rest - 1L, 2L * rest))
      ]),
      delay_params_sample = delay_params_sample
    ), hyper("alpha", alpha, c("alpha_prior_mean", "alpha_prior_sd")),
    hyper("rho", rho, c("rho_prior_meanlog", "rho_prior_sdlog"))
  )
  if (s$estimate_r != 0L) {
    if (s$n_init_priors != 1L || s$init_param_ids[1] != s$param_id_R0 ||
      length(s$init_dist_params) != 2L || !s$init_dists[1] %in% 0:2) {
      stop(paste(
        "the RK cut requires one normal, gamma or lognormal",
        "initial Rt prior"
      ))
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
  # Stan's declaration order, then RK's HAVE q layout. No coordinate is
  # changed or dropped: the final assertion checks a complete permutation.
  cursor <- s$n_params_variable
  take <- function(n) {
    result <- cursor + seq_len(n)
    cursor <<- cursor + n
    result
  }
  eta <- take(if (gp) s$M * (if (s$gp_type == 1L) 2L else 1L) else 0L)
  rt <- take(2L * s$estimate_r)
  bp <- take(s$bp_n + as.integer(s$bp_n > 0L))
  delay <- take(s$delay_params_length)
  np <- take(s$delay_np_est_length)
  week <- take(s$week_effect - 1L)
  order <- as.integer(c(
    rt, bp, c(alpha, rho)[c(alpha, rho) > 0L],
    eta, rest, week, np, delay
  ))
  if (!identical(sort(order), seq_len(cursor))) {
    stop("inconsistent parameter layout in stan_data")
  }
  list(data = data, order = order)
}
