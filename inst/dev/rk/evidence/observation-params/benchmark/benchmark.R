# Warm gradient timing: one or more native LLVM builds of the emitted
# observation cut (static Enzyme) against the cached upstream Stan model built
# natively, at accepted reference points, interleaved in one run. All are
# called in compiled loops; no fits, chains or compilation happen here.
#
# Rscript benchmark.R OUTPUT_DIRECTORY BRIDGE_SO SCHEMA_JSON REFERENCE_JSON \
#   SAVED_RESULTS_JSON STAN_NATIVE_R LABEL=RK_LIBRARY [LABEL=RK_LIBRARY ...]
#
# Every RK library's gradients must equal SAVED_RESULTS_JSON bit for bit.
#
# Run from the EpiNow2 repository root.
suppressPackageStartupMessages(library(Rcpp))
suppressPackageStartupMessages(library(rstan)) # loads RcppParallel's TBB for the Stan harness
suppressPackageStartupMessages(library(jsonlite))
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 7L)
out <- normalizePath(args[[1]])
source("inst/dev/rk/evidence/observation-params/reference.R")
source(args[[6]]) # native_stan_open / _gradient / _batch around the cached upstream model
dyn.load(args[[2]])
clock <- function() .Call("obs_bench_clock")
schema <- read_json(args[[3]], simplifyVector = TRUE)
reference <- read_json(args[[4]], simplifyVector = FALSE)
saved <- read_json(args[[5]], simplifyVector = FALSE)
rk_libraries <- vapply(strsplit(args[-(1:6)], "=", fixed = TRUE), function(x) normalizePath(x[[2]]), "")
names(rk_libraries) <- vapply(strsplit(args[-(1:6)], "=", fixed = TRUE), `[[`, "", 1)

typed <- function(value, type) {
  v <- unlist(value, use.names = FALSE)
  if (is.null(v)) v <- if (grepl("Float64", type)) numeric() else integer()
  if (type %in% c("Bool")) return(as.logical(v))
  if (grepl("Int64", type)) return(as.integer(v))
  as.numeric(v) # "Inf" / "-Inf" strings become infinities
}
selected <- c("od_upper_only_gp_off", "week3_poisson_gp_off", "od_halfnormal_matern32",
  "week7_nb2_matern32", "scale_estimated_nb2_SE", "all_matern32", "all_SE_length100_basis16")
find <- function(groups, name) Filter(function(g) identical(g$name, name), groups)[[1]]
scaled <- function(x, y) max(abs(x - y) / (1 + abs(y)))

contexts <- list()
parity <- list()
for (name in selected) {
  group <- find(reference$groups, name)
  accepted <- find(saved$results, name)
  d <- lapply(setNames(schema[-1, 2], schema[-1, 1]), function(type) NULL)
  for (k in names(d)) d[[k]] <- typed(group$data[[k]], schema[schema[, 1] == k, 2])
  rk_points <- sapply(group$points, function(p) as.numeric(unlist(p$q)))
  permutation <- as.integer(unlist(group$rk_to_stan))
  stan_points <- matrix(0, nrow(rk_points), ncol(rk_points))
  stan_points[permutation, ] <- rk_points
  rk <- lapply(rk_libraries, function(path) .Call("obs_bench_open", path, d))
  stan_data <- observation_stan_data(d)
  stan <- native_stan_open(stan_data)
  rk_gradients <- list()
  stan_gradients <- list()
  errors <- list()
  for (j in seq_len(ncol(rk_points))) {
    gs <- lapply(rk, function(handle) .Call("obs_bench_gradient", handle, rk_points[, j]))
    s <- native_stan_gradient(stan, stan_points[, j])
    reference_stan <- as.numeric(unlist(group$points[[j]]$stan_gradient))
    accepted_gradient <- as.numeric(unlist(accepted$points[[j]]$gradient))
    errors[[j]] <- c(
      rk_vs_accepted = max(vapply(gs, function(g) scaled(as.numeric(g), accepted_gradient), 0)),
      stan_vs_rstan_gradient = scaled(as.numeric(s)[permutation], reference_stan),
      stan_vs_rstan_value = abs(attr(s, "log_prob") - group$points[[j]]$stan_value)
    )
    stopifnot(all(vapply(gs, function(g) identical(as.numeric(g), accepted_gradient), TRUE)),
      errors[[j]][["stan_vs_rstan_gradient"]] < 1e-9, errors[[j]][["stan_vs_rstan_value"]] < 1e-9)
    rk_gradients[[j]] <- as.numeric(gs[[1]])
    stan_gradients[[j]] <- as.numeric(s)
  }
  contexts[[name]] <- list(rk = rk, stan = stan, rk_points = rk_points, stan_points = stan_points,
    rk_gradients = rk_gradients, stan_gradients = stan_gradients)
  parity[[name]] <- list(name = name, n_time = d$n_time, parameters = nrow(rk_points),
    gp_on = d$gp_on, gp_M = d$gp_M, week_effect = d$week_effect,
    estimated_params = length(d$params_lower), observation_family = d$observation_family,
    obs_scale = d$obs_scale, max_errors = as.list(apply(do.call(rbind, errors), 2, max)))
}

backends <- c(paste0("RK_", names(rk_libraries)), "Stan_cached_native")
call_batch <- function(context, backend, count) {
  if (backend == "Stan_cached_native") native_stan_batch(context$stan, context$stan_points, count)
  else .Call("obs_bench_batch", context$rk[[sub("^RK_", "", backend)]], context$rk_points, as.integer(count))
}
expected_checksum <- function(context, backend, count) {
  gradients <- if (backend == "Stan_cached_native") context$stan_gradients else context$rk_gradients
  p <- length(gradients[[1]])
  m <- length(gradients)
  gcd <- function(a, b) { while (b != 0L) { r <- a %% b; a <- b; b <- r }; a }
  period <- p * m / gcd(p, m)
  cycle <- vapply(0:(period - 1), function(i) gradients[[i %% m + 1]][i %% p + 1], numeric(1))
  count %/% period * sum(cycle) + sum(head(cycle, count %% period))
}
counts <- list()
set.seed(20261201)
for (name in selected) for (backend in backends) {
  context <- contexts[[name]]
  invisible(call_batch(context, backend, 15L))
  start <- clock()
  invisible(call_batch(context, backend, 150L))
  elapsed <- clock() - start
  counts[[paste(name, backend)]] <- as.integer(3L * ceiling(min(1e5, max(30, 0.02 * 150 / max(elapsed, 1e-5))) / 3))
}
load_before <- readLines("/proc/loadavg", warn = FALSE)
timing <- list()
schedule <- expand.grid(name = selected, backend = backends, stringsAsFactors = FALSE)
for (round in seq_len(5L)) {
  for (index in sample(seq_len(nrow(schedule)))) {
    name <- schedule$name[index]
    backend <- schedule$backend[index]
    context <- contexts[[name]]
    count <- counts[[paste(name, backend)]]
    cpu_start <- proc.time()
    start <- clock()
    checksum <- call_batch(context, backend, count)
    elapsed <- clock() - start
    cpu <- proc.time() - cpu_start
    expected <- expected_checksum(context, backend, count)
    stopifnot(is.finite(checksum), abs(checksum - expected) < 1e-9 * (1 + abs(expected)))
    timing[[length(timing) + 1L]] <- list(fixture = name, backend = backend, round = round,
      iterations = count, elapsed = elapsed,
      cpu = unname(cpu[["user.self"]] + cpu[["sys.self"]]), checksum = checksum)
  }
}
summaries <- lapply(selected, function(name) {
  per <- lapply(setNames(backends, backends), function(backend) {
    hits <- Filter(function(x) x$fixture == name && x$backend == backend, timing)
    wall <- vapply(hits, function(x) 1e6 * x$elapsed / x$iterations, numeric(1))
    list(median_us = median(wall), range_us = range(wall))
  })
  ratios <- lapply(setNames(names(rk_libraries), names(rk_libraries)), function(label) {
    vapply(seq_len(5L), function(round) {
      hit <- function(backend) Filter(function(x) x$fixture == name && x$backend == backend && x$round == round, timing)[[1]]
      rk <- hit(paste0("RK_", label)); stan <- hit("Stan_cached_native")
      (rk$elapsed / rk$iterations) / (stan$elapsed / stan$iterations)
    }, 0)
  })
  c(list(fixture = name,
    rk_over_stan = lapply(names(rk_libraries), function(label) per[[paste0("RK_", label)]]$median_us / per$Stan_cached_native$median_us) |> setNames(names(rk_libraries)),
    rk_over_stan_per_round = ratios),
    per, parity[[name]][c("n_time", "parameters", "gp_on", "gp_M", "week_effect", "estimated_params")])
})
result <- list(
  status = "PASS", seed = 20261201, sampler_chains = 0L, fits = 0L, compilations = 0L,
  method = paste("Five randomized rounds of calibrated ~20 ms batches per fixture and backend;",
    "median warm microseconds per gradient. Both backends run in compiled loops over the",
    "fixture's three accepted points; data are bound once."),
  scope = paste("RK: the emitted original log-density cut, which recomputes the GP basis on",
    "every gradient (no staged basis cut is emitted in this increment), with static Enzyme",
    "and native LLVM. Stan: the cached upstream estimate_infections model,",
    "log_prob_grad<true,true>, which builds the GP basis once in transformed data."),
  libraries = as.list(rk_libraries), library_md5 = as.list(tools::md5sum(rk_libraries)),
  load_before = load_before, load_after = readLines("/proc/loadavg", warn = FALSE),
  parity = parity, summaries = summaries, timings = timing,
  session = capture.output(sessionInfo())
)
write_json(result, file.path(out, "results.json"), pretty = TRUE, auto_unbox = TRUE, digits = 17)
for (x in summaries) {
  rk <- paste(vapply(names(rk_libraries), function(label) sprintf("%s %8.2f us (%.2f)", label,
    x[[paste0("RK_", label)]]$median_us, x$rk_over_stan[[label]]), ""), collapse = "  ")
  cat(sprintf("%-28s %s  Stan %8.2f us  (T=%d, params=%d, GP=%s M=%d, week=%d, est=%d)\n",
    x$fixture, rk, x$Stan_cached_native$median_us,
    x$n_time, x$parameters, x$gp_on, x$gp_M, x$week_effect, x$estimated_params))
}
cat("load before:", load_before, "\nload after:", result$load_after, "\n")
