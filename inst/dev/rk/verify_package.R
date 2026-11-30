# Rscript inst/dev/rk/verify_package.R LIBRARY FIXTURE_R OUTPUT_JSON [ORACLE_R]
# Run in a fresh process with compilers disabled and networking unavailable.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% c(3L, 4L))
.libPaths(c(normalizePath(args[[1]]), .libPaths()))

# Binary users must not invoke a model generator, compiler or downloader.
for (function_name in c("stanc", "stanc_builder", "stan_model")) {
  trace(
    function_name,
    where = asNamespace("rstan"), print = FALSE,
    tracer = quote(stop("Model generation was called during binary use"))
  )
}
trace(
  "download.file",
  where = asNamespace("utils"), print = FALSE,
  tracer = quote(stop("A download was requested during binary use"))
)
library(epinow2rkbridge)
trace(
  "fit_model",
  where = asNamespace("epinow2rkbridge"), print = FALSE,
  tracer = quote(stop("Sampler calls are disabled in point comparisons"))
)
has_predictions <- "predict_model" %in% getNamespaceExports("epinow2rkbridge")
if (has_predictions) {
  stopifnot(length(args) == 4L)
  oracle <- new.env()
  sys.source(args[[4]], envir = oracle)
}
fixture <- new.env(parent = baseenv())
sys.source(args[[2]], envir = fixture)
stopifnot(length(fixture$cases) > 0L)
extra_fixture_path <- NULL
if (length(args) == 4L) {
  extra_fixture_path <- file.path(
    dirname(args[[4]]), "..", "runtime_stan_fixture.json"
  )
  extra_fixture <- jsonlite::read_json(extra_fixture_path)
  data <- extra_fixture$data
  packed <- unlist(c(
    data[c("n_time", "n_observed", "seeding_time")],
    length(data$generation_pmf), length(data$cases),
    data[c(
      "initial_window", "growth_max_steps", "growth_tolerance",
      "rt_meanlog", "rt_sdlog", "initial_sd", "obs_weight"
    )],
    data$generation_pmf, data$cases, data$case_times
  ), use.names = FALSE)
  extra_cases <- lapply(extra_fixture$points, function(point) {
    list(
      theta = unlist(point$q), data = packed,
      value = point$expected$log_density,
      gradient = unlist(point$finite_difference_gradient)
    )
  })
  fixture$cases <- c(fixture$cases, extra_cases)
}
points <- lapply(fixture$cases, function(case) {
  before <- serialize(case, NULL)
  # Zero chains constructs the point evaluator without running a sampler.
  model <- get("stanmodels", asNamespace("epinow2rkbridge"))$stan_bridge
  evaluator <- rstan::sampling(
    model,
    chains = 0,
    data = list(
      n_parameters = length(case$theta), n_data = length(case$data),
      packed_data = case$data
    )
  )
  value <- rstan::log_prob(evaluator, case$theta)
  gradient <- as.vector(rstan::grad_log_prob(evaluator, case$theta))
  stopifnot(
    abs(value - case$value) < 1e-10,
    max(abs(gradient - case$gradient)) < 1e-5,
    identical(before, serialize(case, NULL))
  )
  prediction_error <- NULL
  if (has_predictions) {
    data <- case$data
    g <- data[4]
    n <- data[5]
    unpacked <- list(
      n_time = data[1], n_observed = data[2], seeding_time = data[3],
      generation_pmf = data[12 + seq_len(g)],
      cases = data[12 + g + seq_len(n)],
      case_times = data[12 + g + n + seq_len(n)],
      initial_window = data[6], growth_max_steps = data[7],
      growth_tolerance = data[8], rt_meanlog = data[9], rt_sdlog = data[10],
      initial_sd = data[11], obs_weight = data[12]
    )
    expected <- oracle$primary_fixed_rt_reference(case$theta, unpacked)
    stopifnot(abs(expected$log_density - case$value) < 1e-10)
    predict_draws <- get("rk_predict_draws", asNamespace("epinow2rkbridge"))
    predicted <- predict_draws(matrix(case$theta, nrow = 1), data)
    prediction_error <- vapply(c("R", "infections", "reports"), function(key) {
      stopifnot(identical(
        dim(predicted[[key]]), c(1L, length(expected[[key]]))
      ))
      max(abs(as.vector(predicted[[key]]) - expected[[key]]))
    }, numeric(1))
    stopifnot(max(prediction_error) < 1e-10)
  }
  stopifnot(identical(before, serialize(case, NULL)))
  list(value = value, gradient = gradient, prediction_error = prediction_error)
})
if (has_predictions) {
  predict_draws <- get("rk_predict_draws", asNamespace("epinow2rkbridge"))
  fails <- function(expr) inherits(try(force(expr), silent = TRUE), "try-error")
  data <- fixture$cases[[1]]$data
  stopifnot(
    fails(predict_draws(matrix(0, 1, 2), data[-1])),
    fails(predict_draws(matrix(0, 1, 3), data)),
    fails(predict_draws(matrix(0, 0, 2), data)),
    fails(predict_draws(matrix(Inf, 1, 2), data))
  )
}
result <- list(
  kind = "Installed Enzyme density/gradient and deterministic RK transforms",
  sampler_chains = 0L,
  density_source = utils::packageDescription("epinow2rkbridge")[[
    "Config/EpiNow2/DensitySource"
  ]],
  package = as.character(utils::packageVersion("epinow2rkbridge")),
  fixture_md5 = unname(tools::md5sum(args[[2]])),
  extra_fixture_md5 = if (is.null(extra_fixture_path)) {
    NULL
  } else {
    unname(tools::md5sum(extra_fixture_path))
  },
  points = points
)
jsonlite::write_json(
  result, args[[3]],
  pretty = TRUE, auto_unbox = TRUE, digits = 17
)
print(result)
