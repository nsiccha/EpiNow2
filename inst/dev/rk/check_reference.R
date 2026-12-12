# Run from the repository root:
# Rscript inst/dev/rk/check_reference.R OUTPUT_DIRECTORY [FIXTURE_JSON]
# This compiles the full upstream Stan model, not a reduced model transcription.

compile_reference <- function() {
  stanc <- rstan::stanc(
    "inst/stan/estimate_infections.stan",
    allow_undefined = TRUE, isystem = "inst/stan"
  )
  code <- strsplit(stanc$cppcode, "\n", fixed = TRUE)[[1]]
  anchor <- match("#include <stan/model/model_header.hpp>", trimws(code))
  stopifnot(!is.na(anchor))
  header <- normalizePath("inst/include/epinow2.hpp")
  stanc$cppcode <- paste(
    append(code, paste0('#include "', header, '"'), anchor),
    collapse = "\n"
  )
  rstan::stan_model(stanc_ret = stanc)
}

check_reference <- function(model, fixture_path =
                              "inst/dev/rk/fixed_rt_fixture.json") {
  source("inst/dev/rk/fixed_rt_stan_data.R", local = TRUE)
  fixture <- jsonlite::read_json(
    fixture_path,
    simplifyVector = TRUE
  )
  data <- primary_fixed_rt_stan_data(fixture$data)
  fit <- rstan::sampling(model, data = data, chains = 0)
  points <- fixture$points
  results <- lapply(seq_len(nrow(points)), function(i) {
    q <- points$q[[i]]
    parameters <- primary_fixed_rt_stan_parameters(q)
    unconstrained <- rstan::unconstrain_pars(fit, parameters)
    value <- rstan::log_prob(fit, unconstrained, adjust_transform = TRUE)
    gradient <- as.vector(rstan::grad_log_prob(
      fit, unconstrained,
      adjust_transform = TRUE
    ))
    oracle_gradient <- points$finite_difference_gradient[[i]]
    stopifnot(length(gradient) == length(oracle_gradient))
    difference <- gradient - oracle_gradient
    stopifnot(
      all(abs(difference) <= 5e-7),
      all(abs(difference) / (1 + abs(gradient)) <= 2e-7)
    )
    expected <- lapply(points$expected, function(x) x[[i]])
    list(
      q = q, unconstrained = unconstrained, log_density = value,
      oracle_log_density = expected$log_density, gradient = gradient,
      oracle_fd_gradient = oracle_gradient, gradient_difference = difference
    )
  })
  offsets <- vapply(results, function(x) {
    x$log_density - x$oracle_log_density
  }, numeric(1))
  # rstan omits parameter-independent constants from the density.
  stopifnot(max(abs(offsets - offsets[1])) < 1e-10)
  list(
    fixture_commit = fixture$source_commit,
    sampler_chains = 0L,
    rstan = as.character(utils::packageVersion("rstan")),
    StanHeaders = as.character(utils::packageVersion("StanHeaders")),
    density_difference_max_error = max(abs(offsets - offsets[1])),
    gradient_comparison = "Stan and the oracle use the finite Newton steps.",
    points = results
  )
}

if (sys.nframe() == 0L) {
  args <- commandArgs(trailingOnly = TRUE)
  stopifnot(length(args) %in% c(1L, 2L), !dir.exists(args[[1]]))
  dir.create(args[[1]], recursive = TRUE)
  model <- compile_reference()
  saveRDS(model, file.path(args[[1]], "reference-model.rds"))
  results <- if (length(args) == 2L) {
    check_reference(model, args[[2]])
  } else {
    check_reference(model)
  }
  jsonlite::write_json(
    results, file.path(args[[1]], "reference-results.json"),
    pretty = TRUE, auto_unbox = TRUE, digits = 17
  )
  print(results)
}
