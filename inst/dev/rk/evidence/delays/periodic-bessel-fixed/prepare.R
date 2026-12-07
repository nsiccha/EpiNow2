# Export the existing full-model C++ and reference inputs without compiling.
# Run from the repository root with: OUTPUT CACHED_MODEL REFERENCE_JSON.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 3L)
out <- normalizePath(args[[1]], mustWork = TRUE)
suppressPackageStartupMessages(library(rstan))
source("inst/dev/rk/evidence/delays/reference.R")
model <- readRDS(args[[2]])
original <- model@model_cpp$model_cppcode
header <- gsub("#include <rstan/rstaninc.hpp>\n", "", original, fixed = TRUE)
external <- normalizePath("inst/include/epinow2.hpp")
stopifnot(grepl(external, header, fixed = TRUE))
header <- gsub(external, "epinow2.hpp", header, fixed = TRUE)
writeLines(header, file.path(out, "stan_model.hpp"))
reference <- jsonlite::read_json(args[[3]], simplifyVector = FALSE)
for (i in seq_along(reference$groups)) {
  group <- reference$groups[[i]]
  data <- lapply(group$data, function(x) {
    value <- unlist(x, use.names = FALSE)
    # JSON spells infinite bounds as strings, including inside vectors.
    if (is.character(value)) as.numeric(value) else value
  })
  data$rho_upper <- as.numeric(data$rho_upper)
  data$rho_lower <- as.numeric(data$rho_lower)
  jsonlite::write_json(delay_stan_data(data),
    file.path(out, paste0(group$name, ".json")),
    auto_unbox = TRUE, pretty = TRUE, digits = 17
  )
}
jsonlite::write_json(list(
  reference_model = normalizePath(args[[2]]),
  reference_model_sha256 = digest::digest(file = args[[2]], algo = "sha256"),
  source_cpp_sha256 = digest::digest(original,
    algo = "sha256", serialize = FALSE),
  changes = c("Remove the RStan services include",
    "Relocate the EpiNow2 external header include"),
  model_equations_changed = FALSE, chains = 0L,
  R = as.character(getRversion()),
  packages = lapply(c("rstan", "StanHeaders", "BH", "RcppEigen",
    "RcppParallel"), function(name) list(name = name,
      version = as.character(packageVersion(name))))
), file.path(out, "preparation.json"),
auto_unbox = TRUE, pretty = TRUE, digits = 17)
cat("PREPARED", length(reference$groups), "groups\n")
