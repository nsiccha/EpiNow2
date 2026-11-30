# Run from this directory with the cached full-model RDS as the first argument.
# The numerical model is extracted from that reference, not copied or edited.
library(Rcpp)
library(rstan)
args <- commandArgs(trailingOnly = TRUE)
path <- if (length(args)) args[[1]] else
  "../../../../.cache/rk/reference-model.rds"
model <- readRDS(path)
source <- paste0(sub("\n$", "", model@model_cpp$model_cppcode), "\n")
header <- gsub("#include <rstan/rstaninc.hpp>\n", "", source, fixed = TRUE)
provenance <- list(
  source = normalizePath(path),
  source_sha256 = digest::digest(source, algo = "sha256", serialize = FALSE),
  header_sha256 = digest::digest(header, algo = "sha256", serialize = FALSE),
  change = "Remove only the RStan services include; numerical code unchanged"
)
writeBin(charToRaw(header), "stan_model.hpp")
jsonlite::write_json(provenance, "stan-header-reproduction.json",
                     pretty = TRUE, auto_unbox = TRUE)
if (!"--generate-only" %in% args) {
  sourceCpp("stan_native.cpp", cacheDir = "stan-native-cache",
            rebuild = FALSE, verbose = FALSE)
}
