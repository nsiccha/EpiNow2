# Prepare the browser page's inputs from EpiNow2's own documented
# estimate_infections example (man/estimate_infections.Rd): the data list the
# package assembles for its Stan model, mapped to the compiled model's inputs
# by .rk_stan_data, and parameter vectors from EpiNow2's own initial values,
# unconstrained by Stan. No fit or sampler runs: estimate_infections is
# stopped where it would start fitting, and Stan only unconstrains.
#
# Usage: Rscript prepare_inputs.R EPINOW2_SOURCE OUTPUT_JSON STAN_CACHE [DRAWS]
#   EPINOW2_SOURCE  package source tree (R/, data/, inst/stan/)
#   STAN_CACHE      directory for the compiled estimate_infections model
#   DRAWS           number of initial-value draws (default 12)
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 3:4)
source_dir <- normalizePath(args[1])
output <- args[2]
cache <- args[3]
draws <- if (length(args) == 4L) as.integer(args[4]) else 12L

# Use an installed EpiNow2 that has the RK adapter; otherwise load the R code
# from the source tree. Loading the source needs its compiled Stan modules,
# so a copy without their registration is loaded: the data preparation used
# here stops before any Stan model is needed.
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

# The example of man/estimate_infections.Rd, unchanged.
reported_cases <- example_confirmed[1:40]
generation_time <- Gamma(
  shape = Normal(1.3, 0.3), rate = Normal(0.37, 0.09), max = 14
)
incubation_period <- LogNormal(
  meanlog = Normal(1.6, 0.06), sdlog = Normal(0.4, 0.07), max = 14
)
reporting_delay <- LogNormal(mean = 2, sd = 1, max = 10)
options <- list(
  data = reported_cases,
  generation_time = gt_opts(generation_time),
  delays = delay_opts(incubation_period + reporting_delay),
  rt = rt_opts(prior = LogNormal(mean = 2, sd = 0.1)),
  verbose = FALSE
)
captured <- capture(options)
s <- captured$data

# The full upstream model, compiled as inst/dev/rk/check_reference.R does it
# (its three C++ functions come from inst/include/epinow2.hpp), and cached by
# the hash of every Stan and C++ source file.
stan_dir <- file.path(source_dir, "inst", "stan")
sources <- sort(c(
  list.files(stan_dir, recursive = TRUE, full.names = TRUE),
  list.files(file.path(source_dir, "inst", "include"),
    recursive = TRUE, full.names = TRUE
  )
))
key <- substr(digest::digest(unname(tools::md5sum(sources))), 1, 16)
dir.create(cache, showWarnings = FALSE, recursive = TRUE)
cached <- file.path(cache, paste0("estimate_infections-", key, ".rds"))
model <- if (file.exists(cached)) {
  readRDS(cached)
} else {
  compile_reference <- local({
    owd <- setwd(source_dir)
    on.exit(setwd(owd))
    env <- new.env()
    sys.source(file.path("inst", "dev", "rk", "check_reference.R"),
      envir = env, toplevel.env = env
    )
    env$compile_reference
  })
  owd <- setwd(source_dir)
  compiled <- compile_reference()
  setwd(owd)
  saveRDS(compiled, cached)
  compiled
}
evaluator <- rstan::sampling(model, data = s, chains = 0, refresh = 0)

parameter_draws <- lapply(seq_len(draws), function(k) {
  set.seed(5000 + k)
  initial <- captured$init()
  mapped <- .rk_stan_data(s, as.numeric(initial$delay_params))
  u <- as.numeric(rstan::unconstrain_pars(evaluator, initial))
  stopifnot(length(u) == length(mapped$order))
  # Stan's own trajectories at the same values, for the page's check.
  # constrain_pars also evaluates generated quantities in this RStan API;
  # only transformed parameters are kept and no chain or sampler runs.
  set.seed(6000 + k)
  stan <- rstan::constrain_pars(evaluator, u)
  list(
    q = u[mapped$order],
    delay_params_sample = as.numeric(initial$delay_params),
    stan = lapply(
      stan[c("R", "infections", "reports", "obs_reports")], as.numeric
    )
  )
})
mapped <- .rk_stan_data(s, numeric())

# The model's time axis starts after the seeding days and its observations
# end at the last reported date; the horizon follows it.
last <- max(reported_cases$date)
observed_days <- s$t - s$seeding_time - s$horizon
result <- list(
  description = paste(
    "EpiNow2's documented estimate_infections example",
    "(example_confirmed[1:40], its generation time, incubation period and",
    "reporting delay), prepared by the package and mapped by .rk_stan_data;",
    "parameter vectors are EpiNow2's own initial values, unconstrained by",
    "Stan. No fit."
  ),
  epinow2_version = as.character(utils::packageDescription(
    "EpiNow2",
    lib.loc = dirname(getNamespaceInfo(ns, "path"))
  )$Version),
  first_date = format(last - observed_days + 1),
  observed_days = observed_days,
  horizon = s$horizon,
  seeding_time = s$seeding_time,
  inputs = mapped$data,
  draws = parameter_draws
)
jsonlite::write_json(result, output,
  auto_unbox = TRUE, digits = I(17), na = "string", pretty = FALSE
)
cat(
  "wrote", output, "with", draws, "draws of", length(mapped$order),
  "parameters and", length(mapped$data), "inputs\n"
)
