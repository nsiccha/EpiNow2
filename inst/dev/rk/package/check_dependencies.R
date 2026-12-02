# Install missing check dependencies in a run-owned library.
# CmdStanR's official installation repository supplies its R interface only.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
dir.create(args[1], recursive = TRUE, showWarnings = FALSE)
.libPaths(c(normalizePath(args[1]), .libPaths()))
options(repos = c(
  CRAN = "https://cloud.r-project.org",
  Stan = "https://stan-dev.r-universe.dev"
), timeout = 300)
description <- read.dcf("DESCRIPTION")
fields <- c("Depends", "Imports", "LinkingTo", "Suggests")
packages <- unique(trimws(gsub(
  "\\s*\\(.*\\)", "",
  unlist(strsplit(paste(description[1, fields], collapse = ","), ","))
)))
packages <- setdiff(packages, "R")
missing <- packages[!vapply(
  packages, requireNamespace, logical(1),
  quietly = TRUE
)]
if (length(missing)) {
  install.packages(missing, lib = args[1], Ncpus = 1L)
}
stopifnot(all(vapply(
  packages, requireNamespace, logical(1),
  quietly = TRUE
)))
versions <- setNames(vapply(packages, function(name) {
  as.character(packageVersion(name))
}, character(1)), packages)
jsonlite::write_json(list(
  repositories = getOption("repos"), installed = missing,
  versions = as.list(versions), libraries = .libPaths()
), args[2], auto_unbox = TRUE, pretty = TRUE)
cat("CHECK_DEPENDENCIES_READY", length(packages), "packages\n")
