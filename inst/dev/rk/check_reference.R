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
    simulated <- rstan::sampling(
      model,
      data = data, chains = 1, iter = 1, warmup = 0,
      algorithm = "Fixed_param", init = list(parameters), refresh = 0,
      seed = 42
    )
    arrays <- rstan::extract(simulated, pars = c("R", "infections", "reports"))
    expected <- lapply(points$expected, function(x) x[[i]])
    output_error <- lapply(names(arrays), function(name) {
      max(abs(as.vector(arrays[[name]]) - expected[[name]]))
    })
    names(output_error) <- names(arrays)
    stopifnot(all(unlist(output_error) < 1e-10))
    list(
      q = q, unconstrained = unconstrained, log_density = value,
      oracle_log_density = expected$log_density, gradient = gradient,
      oracle_fd_gradient = points$finite_difference_gradient[[i]],
      gradient_difference = gradient - points$finite_difference_gradient[[i]],
      output_max_error = output_error
    )
  })
  offsets <- vapply(results, function(x) {
    x$log_density - x$oracle_log_density
  }, numeric(1))
  # rstan omits parameter-independent constants from the density.
  stopifnot(max(abs(offsets - offsets[1])) < 1e-10)
  list(
    reference_commit = fixture$source_commit,
    rstan = as.character(utils::packageVersion("rstan")),
    StanHeaders = as.character(utils::packageVersion("StanHeaders")),
    density_difference_max_error = max(abs(offsets - offsets[1])),
    gradient_comparison = paste(
      "Reported separately: upstream uses an implicit-root derivative;",
      "the oracle differentiates the finite Newton iteration."
    ),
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
