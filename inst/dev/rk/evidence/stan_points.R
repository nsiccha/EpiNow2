# Points at which a compiled program is compared with upstream's Stan model:
# EpiNow2's own data builders are stopped before they fit, and the installed
# package's Stan model is evaluated around its initial values. No chain runs.

# The Stan data and the initial-value function `fit_function` would fit with.
capture_fit <- function(fit_function, options) {
  intercept <- function(stan, data, init, ...) {
    stop(structure(
      list(
        message = "captured before fitting", call = NULL,
        data = data, init = init
      ),
      class = c("rk_builder_capture", "error", "condition")
    ))
  }
  testthat::with_mocked_bindings(
    tryCatch(do.call(fit_function, options),
      rk_builder_capture = function(e) list(data = e$data, init = e$init)
    ),
    fit_estimate_model = intercept, .package = "EpiNow2"
  )
}

central_gradient <- function(f, x, h = 1e-6) {
  vapply(seq_along(x), function(k) {
    e <- replace(numeric(length(x)), k, h)
    (f(x + e) - f(x - e)) / (2 * h)
  }, numeric(1))
}

# Stan's log density, gradient and `paths` at three points around `initial`,
# each checked against the R oracle `reference(u, stan_data)`, a list of
# `log_density` and the paths: the paths to 1e-10, Stan minus the oracle
# constant (Stan's `~` drops constants), and Stan's gradient against the
# oracle's central differences.
stan_points <- function(name, model, stan_data, initial, reference, paths,
                        seed) {
  evaluator <- rstan::sampling(model,
    data = stan_data, chains = 0, refresh = 0
  )
  u <- as.numeric(rstan::unconstrain_pars(evaluator, initial))
  points <- lapply(c(0, -0.04, 0.05), function(delta) {
    at <- u + delta * sin(seq_along(u))
    # constrain_pars also evaluates generated quantities, which draw.
    set.seed(seed)
    stan <- rstan::constrain_pars(evaluator, at)[paths]
    oracle <- reference(at, stan_data)
    for (path in paths) {
      gap <- max(0, abs(oracle[[path]] - stan[[path]]) /
        pmax(1, abs(stan[[path]])))
      if (!(gap < 1e-10)) {
        stop(name, ": the oracle's ", path, " differs from Stan's by ", gap)
      }
    }
    gradient <- as.numeric(rstan::grad_log_prob(evaluator, at,
      adjust_transform = TRUE
    ))
    oracle_gradient <- central_gradient(function(x) {
      reference(x, stan_data)$log_density
    }, at)
    gap <- max(abs(oracle_gradient - gradient) / pmax(1, abs(gradient)))
    if (!(gap < 1e-5)) {
      stop(name, ": oracle differences and Stan's gradient differ by ", gap)
    }
    list(
      stan_q = at,
      stan_value = rstan::log_prob(evaluator, at, adjust_transform = TRUE),
      stan_gradient = gradient, value = oracle$log_density,
      paths = oracle[paths], stan_paths = stan, fd_gap = gap
    )
  })
  offsets <- vapply(points, function(p) p$stan_value - p$value, numeric(1))
  if (!(diff(range(offsets)) < 1e-9)) {
    stop(name, ": Stan minus the oracle is not constant")
  }
  cat(sprintf(
    "%-26s parameters %2d points %d offset %.6f spread %.1e fd %.1e\n",
    name, length(u), length(points), offsets[1], diff(range(offsets)),
    max(vapply(points, `[[`, numeric(1), "fd_gap"))
  ))
  points
}
