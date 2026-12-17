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

here <- dirname(normalizePath(
  sub("^--file=", "", grep("^--file=", commandArgs(FALSE), value = TRUE))
))
source(file.path(here, "prepare_common.R"))
ns <- load_epinow2(source_dir)

# The example of man/estimate_infections.Rd, unchanged.
reported_cases <- EpiNow2::example_confirmed[1:40]
captured <- capture(example_options(reported_cases))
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

week <- s$week_effect - 1L
parameter_draws <- lapply(seq_len(draws), function(k) {
  set.seed(5000 + k)
  initial <- captured$init()
  u <- as.numeric(rstan::unconstrain_pars(evaluator, initial))
  # Stan's own trajectories at the same values, for the page's check.
  # constrain_pars also evaluates generated quantities in this RStan API;
  # only transformed parameters are kept and no chain or sampler runs.
  set.seed(6000 + k)
  stan <- rstan::constrain_pars(evaluator, u)
  list(
    # The page's model has the day-of-week coordinates, Stan's last, first.
    q = c(tail(u, week), head(u, length(u) - week)),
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
  # R/rk.R decides which fields `inputs` has; test_prepare_data.mjs refuses
  # this file once R/rk.R no longer has this hash.
  sources = list("R/rk.R" = digest::digest(
    file = file.path(source_dir, "R", "rk.R"), algo = "sha256"
  )),
  first_date = format(last - observed_days + 1),
  observed_days = observed_days,
  horizon = s$horizon,
  seeding_time = s$seeding_time,
  inputs = mapped,
  draws = parameter_draws
)
jsonlite::write_json(result, output,
  auto_unbox = TRUE, digits = I(17), na = "string", pretty = FALSE
)
cat(
  "wrote", output, "with", draws, "draws of",
  length(parameter_draws[[1]]$q), "parameters and", length(mapped), "inputs\n"
)
