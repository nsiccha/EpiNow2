# Install missing or outdated check dependencies in a run-owned library.
# The strong dependency closure of every DESCRIPTION dependency is compared
# with the current repositories, so an older installed version cannot
# survive final setup. CmdStanR's official installation repository supplies
# its R interface only.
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
available <- available.packages()
closure <- unique(c(packages, unlist(tools::package_dependencies(
  packages,
  db = available, which = c("Depends", "Imports", "LinkingTo"),
  recursive = TRUE
), use.names = FALSE)))
# The first library on the path is the one a later library() call loads.
installed <- installed.packages(lib.loc = .libPaths())
installed <- installed[!duplicated(installed[, "Package"]), , drop = FALSE]
base <- installed[installed[, "Priority"] %in% "base", "Package"]
closure <- setdiff(closure, base)
unavailable <- setdiff(closure, rownames(available))
if (length(unavailable)) {
  stop("not available from the repositories: ",
       paste(unavailable, collapse = ", "))
}
current <- setNames(installed[, "Version"], installed[, "Package"])
missing <- setdiff(closure, names(current))
present <- intersect(closure, names(current))
outdated <- present[package_version(current[present]) <
  package_version(available[present, "Version"])]
previous <- as.list(current[outdated])
update <- c(missing, outdated)
if (length(update)) {
  install.packages(update, lib = args[1], Ncpus = 1L)
}
installed <- installed.packages(lib.loc = .libPaths())
installed <- installed[!duplicated(installed[, "Package"]), , drop = FALSE]
current <- setNames(installed[, "Version"], installed[, "Package"])
stale <- closure[vapply(closure, function(name) {
  is.na(current[name]) || package_version(current[[name]]) <
    package_version(available[name, "Version"])
}, logical(1))]
if (length(stale)) {
  stop("still missing or outdated: ", paste(stale, collapse = ", "))
}
stopifnot(all(vapply(
  packages, requireNamespace, logical(1),
  quietly = TRUE
)))
jsonlite::write_json(list(
  repositories = getOption("repos"), installed = missing,
  upgraded = previous, versions = as.list(current[sort(closure)]),
  direct = packages, libraries = .libPaths()
), args[2], auto_unbox = TRUE, pretty = TRUE)
cat("CHECK_DEPENDENCIES_READY", length(packages), "packages,",
    length(closure), "in closure,", length(missing), "installed,",
    length(outdated), "upgraded\n")
