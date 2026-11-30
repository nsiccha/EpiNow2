# Maintainer-side source assembly, run from the EpiNow2 repository root:
# Rscript inst/dev/rk/assemble_stan_package.R OUTPUT_DIRECTORY GENERATED_C ...
# The output is an experiment, not the EpiNow2 public backend or a CRAN release.
# Generated C must define the ABI in stan_bridge.hpp with Enzyme derivatives.
# No compiler binaries, LLVM IR or shared objects are accepted as source inputs.

args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 2L)
destination <- args[[1]]
sources <- normalizePath(args[-1], mustWork = TRUE)
stopifnot(
  !file.exists(destination), !dir.exists(destination),
  all(grepl("\\.(c|cpp|h)$", sources)), !anyDuplicated(basename(sources))
)
prediction_sources <- paste0(
  "epinow2_", c("R", "infections", "reports"), ".cpp"
)
has_predictions <- all(prediction_sources %in% basename(sources))
rk_density <- "epinow2_rk_adapter.c" %in% basename(sources)
stopifnot(has_predictions || !any(prediction_sources %in% basename(sources)))
for (directory in c("R", "src", "inst/stan", "inst/include", "man")) {
  dir.create(file.path(destination, directory), recursive = TRUE)
}
description <- c(
  "Package: epinow2rkbridge",
  "Title: Experimental Compiled EpiNow2 Gradient Bridge",
  if (rk_density) "Version: 0.0.2" else "Version: 0.0.1",
  "Authors@R: person(\"Bridge\", \"Experiment\", role = c(\"aut\", \"cre\"),",
  "    email = \"maintainer@example.org\")",
  "Description: Maintainer proof of ahead-of-time model and Enzyme gradient",
  "    compilation with the existing Stan sampler. Includes only the initial",
  "    fixed reproduction number and Poisson observation model experiment.",
  "License: GPL (>= 3)",
  "Encoding: UTF-8",
  "Depends: R (>= 4.3.0)",
  paste0(
    "Config/EpiNow2/DensitySource: ",
    if (rk_density) "ReactiveKernels" else "manual"
  )
)
writeLines(description, file.path(destination, "DESCRIPTION"))
writeLines(c(
  "import(Rcpp)", "import(methods)",
  "importFrom(rstan, sampling)",
  "importFrom(RcppParallel, RcppParallelLibs)",
  "useDynLib(epinow2rkbridge, .registration = TRUE)",
  "export(fit_model)"
), file.path(destination, "NAMESPACE"))
stopifnot(
  file.copy(
    "inst/dev/rk/stan_bridge.stan", file.path(destination, "inst/stan")
  ),
  file.copy(
    "inst/dev/rk/stan_bridge.hpp", file.path(destination, "inst/include")
  ),
  file.copy("inst/dev/rk/package_api.R", file.path(destination, "R")),
  all(file.copy(sources, file.path(destination, "src")))
)
if (has_predictions) {
  stopifnot(
    file.copy(
      "inst/dev/rk/prediction_bindings.cpp", file.path(destination, "src")
    ),
    file.copy("inst/dev/rk/package_predictions.R", file.path(destination, "R")),
    file.copy(
      "inst/dev/rk/generated/ReactiveKernels-LICENSE.txt",
      file.path(destination, "inst")
    )
  )
  cat("export(predict_model)\n",
    file = file.path(destination, "NAMESPACE"),
    append = TRUE
  )
}
rstantools::use_rstan(destination, license = FALSE, auto_config = FALSE)
# use_rstan sets SystemRequirements, so add the C standard after scaffolding.
description_path <- file.path(destination, "DESCRIPTION")
description <- read.dcf(description_path)
description[1, "SystemRequirements"] <- paste(
  description[1, "SystemRequirements"], "USE_C17",
  sep = ", "
)
write.dcf(description, description_path)
rstantools::rstan_config(destination)
headers <- list.files(
  file.path(destination, "src"), "^stanExports_.*\\.h$",
  full.names = TRUE
)
for (header in headers) {
  code <- readLines(header)
  anchor <- match("#include <stan/model/model_header.hpp>", trimws(code))
  stopifnot(!is.na(anchor))
  writeLines(append(code, "#include <stan_bridge.hpp>", anchor), header)
}
writeLines(c(
  "\\name{fit_model}", "\\alias{fit_model}",
  "\\title{Fit the experimental compiled model}",
  "\\usage{fit_model(data, initial, chains = 4L, iter = 1000L,",
  "  warmup = 500L, seed = 20261130L, ...)}",
  "\\arguments{",
  "\\item{data}{Packed numeric data for the fixed-Rt proof model.}",
  "\\item{initial}{Two initial unconstrained parameter values.}",
  "\\item{chains}{Number of chains.}",
  "\\item{iter}{Iterations per chain, including warmup.}",
  "\\item{warmup}{Warmup iterations per chain.}",
  "\\item{seed}{Random seed.}",
  "\\item{...}{Additional arguments to \\code{rstan::sampling()}.}}",
  "\\description{Calls the installed model using the Stan sampler and",
  "the supplied Enzyme gradient. This is a maintainer experiment.}",
  "\\value{A genuine \\code{stanfit} object.}"
), file.path(destination, "man/fit_model.Rd"))
if (has_predictions) {
  writeLines(c(
    "\\name{predict_model}", "\\alias{predict_model}",
    "\\title{Transform posterior draws with the compiled RK model}",
    "\\usage{predict_model(fit, data)}",
    "\\arguments{\\item{fit}{A fit from \\code{fit_model()}.}",
    "\\item{data}{Packed numeric data for the fixed-Rt model.}}",
    "\\description{Evaluates the RK primal outputs for joint posterior draws.",
    "Reports are expected values, without additional observation noise.}",
    "\\value{A list of matrices with draws in rows: q (paired parameters),",
    "R, infections (including seeds first) and reports. Time runs across",
    "columns in the latter three matrices.}"
  ), file.path(destination, "man/predict_model.Rd"))
}
writeLines(c(
  "Experimental source assembly; not a submission or publication candidate.",
  "Model reference: EpiNow2 5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c.",
  if (rk_density) {
    paste(
      "Density: ReactiveKernels portable C++ plus ordinary Enzyme with runtime",
      "activity, optimised LLVM and LLVM-CBE; see rk-provenance."
    )
  } else {
    "Density: manual C++ transcription plus ordinary Enzyme and LLVM-CBE."
  },
  "EpiNow2: copyright 2020 EpiForecasts, MIT; see EpiNow2-LICENSE.md.",
  "R_to_r attribution: CDCgov/Rt-without-renewal, Apache-2.0,",
  "d6344cc6e451e3e6c4188e4984247f890ae60795,",
  "EpiAware/test/predictive_checking/fast_approx_for_r.jl.",
  "rstantools-generated bindings: GPL >= 3.",
  if (has_predictions) {
    paste(
      "RK primal runtime: MIT, copyright 2026 Niko Siccha and contributors;",
      "see ReactiveKernels-LICENSE.txt."
    )
  },
  "Generated input MD5 checksums:",
  paste(basename(sources), unname(tools::md5sum(sources)))
), file.path(destination, "inst/PROVENANCE"))
stopifnot(
  file.copy("LICENSE.md", file.path(destination, "inst/EpiNow2-LICENSE.md")),
  file.copy(
    "inst/dev/rk/manual/Apache-2.0-LICENSE.txt",
    file.path(destination, "inst")
  )
)
if (rk_density) {
  provenance_dir <- file.path(destination, "inst/rk-provenance")
  dir.create(provenance_dir)
  provenance <- file.path("inst/dev/rk/generated/density", c(
    "primal.cpp", "enzyme-wrapper.cpp", "generation.json",
    "export-manifest.json", "provenance.json", "llvm-cbe-compat.patch"
  ))
  stopifnot(all(file.copy(provenance, provenance_dir)))
  # This package uses the historical Poisson C artifact. Its source provenance
  # must be the matching model snapshot, independently of the working graph.
  snapshot <- system2(
    "git", c("show", paste0(
      "c1c5cae70c304be005f3cac641765a8411d1e47d:",
      "inst/dev/rk/generated/primary_fixed_rt.jl"
    )), stdout = TRUE
  )
  stopifnot(is.null(attr(snapshot, "status")))
  writeLines(snapshot, file.path(provenance_dir, "primary_fixed_rt.jl"))
}
cat("Assembled source package:", normalizePath(destination), "\n")
