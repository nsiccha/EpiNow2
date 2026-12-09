# The generated reader with a named input list (as the package passes it)
# against the documented unnamed list in the entry's order, read 20,000 times
# in a C loop, seven interleaved rounds. Usage, from the worktree root:
#   Rscript read_split.R OUT_DIR/binding/bridge/rk_bench.so
suppressPackageStartupMessages(library(jsonlite))
source("inst/dev/rk/package/developer_points.R")
lib <- ".cache/rk/rkppl-ac64db57b/package-check/build-20261208T220157Z/library"
ns <- loadNamespace("EpiNow2", lib.loc = lib)
args <- commandArgs(trailingOnly = TRUE) # the bridge run_binding.sh built
bridge <- dyn.load(normalizePath(args[[1]], mustWork = TRUE))
call_entry <- function(name, inputs) get(paste0(".rk_", name), ns)(inputs)
src <- readLines("src/rk_bindings.c")
m <- regmatches(src, regexec('rk_r_input\\(inputs, ([0-9]+), 95, "([A-Za-z0-9_]+)", "epinow2_lp"\\)', src))
m <- do.call(rbind, Filter(function(x) length(x) == 3, m))
m <- unique(m[, 2:3]); order_names <- m[order(as.integer(m[, 1])), 2]
stopifnot(length(order_names) == 95)
compiled <- read_json(".cache/rk/rkppl-ac64db57b/compiled-inputs.json", simplifyVector = FALSE)
clock <- function() .Call("rk_bench_clock", PACKAGE = bridge[["name"]])
for (name in c("rep3_poisson_gp_off", "all_composed_SE_length100_basis16")) {
  g <- Filter(function(x) identical(x$name, name), compiled)[[1]]
  inputs <- developer_inputs(call_entry, g)
  inputs$unconstrained <- developer_number(g$points[[1]]$unconstrained)
  positional <- unname(inputs[order_names])
  ints <- vapply(inputs, is.integer, TRUE)
  stopifnot(identical(
    get(".rk_epinow2_lp_gradient", ns)(inputs),
    get(".rk_epinow2_lp_gradient", ns)(positional)))
  n <- 20000L
  res <- list()
  for (round in 1:7) for (form in sample(c("named", "positional"))) {
    x <- if (form == "named") inputs else positional
    t0 <- clock(); .Call("rk_bench_read", x, n, PACKAGE = bridge[["name"]]); t1 <- clock()
    res[[form]] <- c(res[[form]], 1e6 * (t1 - t0) / n)
  }
  cat(sprintf("%-38s inputs %d (integer %d)  named %.2f us  positional %.2f us\n",
    name, length(inputs), sum(ints), median(res$named), median(res$positional)))
}
