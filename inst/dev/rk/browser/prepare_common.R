# Shared by prepare_inputs.R and prepare_accumulated.R: load EpiNow2, capture
# the Stan data estimate_infections assembles without fitting, and the options
# of EpiNow2's documented estimate_infections example (man/estimate_infections.Rd).

# Use an installed EpiNow2 that has the RK adapter; otherwise load the R code
# from the source tree. Loading the source needs its compiled Stan modules,
# so a copy without their registration is loaded: the data preparation used
# here stops before any Stan model is needed. The namespace is attached and
# returned.
load_epinow2 <- function(source_dir) {
  ns <- if (requireNamespace("EpiNow2", quietly = TRUE) &&
    exists(".rk_stan_data", envir = asNamespace("EpiNow2"))) {
    asNamespace("EpiNow2")
  } else {
    copy <- file.path(tempfile("epinow2-r-"), "EpiNow2")
    dir.create(copy, recursive = TRUE)
    file.copy(file.path(source_dir, c("DESCRIPTION", "R", "data")), copy,
      recursive = TRUE
    )
    file.remove(file.path(copy, "R", "stanmodels.R"))
    namespace <- readLines(file.path(source_dir, "NAMESPACE"))
    writeLines(
      grep("^useDynLib", namespace, value = TRUE, invert = TRUE),
      file.path(copy, "NAMESPACE")
    )
    suppressMessages(pkgload::load_all(copy, compile = FALSE, quiet = TRUE))
    asNamespace("EpiNow2")
  }
  attach(ns, name = "EpiNow2-for-browser", warn.conflicts = FALSE)
  ns
}

capture <- function(options) {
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
    tryCatch(do.call(estimate_infections, options),
      rk_builder_capture = function(e) list(data = e$data, init = e$init)
    ),
    fit_estimate_model = intercept, .package = "EpiNow2"
  )
}

# The example's options, unchanged, for the observations `data`.
example_options <- function(data) {
  generation_time <- Gamma(
    shape = Normal(1.3, 0.3), rate = Normal(0.37, 0.09), max = 14
  )
  incubation_period <- LogNormal(
    meanlog = Normal(1.6, 0.06), sdlog = Normal(0.4, 0.07), max = 14
  )
  reporting_delay <- LogNormal(mean = 2, sd = 1, max = 10)
  list(
    data = data,
    generation_time = gt_opts(generation_time),
    delays = delay_opts(incubation_period + reporting_delay),
    rt = rt_opts(prior = LogNormal(mean = 2, sd = 0.1)),
    verbose = FALSE
  )
}
