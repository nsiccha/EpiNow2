# Interleaved current-model comparison of the staged cut: RK 0.1.486 IR, RK 0.1.525 and RK 0.1.532, all with Enzyme 9b12ed29.
# The four reference configurations and cached native Stan control are
# unchanged from the GP-coefficient experiment. No fits or chains.
suppressPackageStartupMessages(library(Rcpp))
suppressPackageStartupMessages(library(rstan)) # loads RcppParallel's TBB for the Stan harness
suppressPackageStartupMessages(library(jsonlite))
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 6L)
out <- normalizePath(args[[1]])
source("inst/dev/rk/evidence/delays/reference.R")
source(args[[5]]) # native_stan_open / _gradient / _batch around the cached upstream model
dyn.load(args[[2]])
clock <- function() .Call("obs_bench_clock")
schema <- read_json(args[[3]], simplifyVector = TRUE)$inputs
reference <- read_json(args[[4]], simplifyVector = FALSE)
specs <- strsplit(args[-(1:5)], "=", fixed = TRUE)
rk <- lapply(specs, function(x) {
  parts <- strsplit(x[[2]], ":", fixed = TRUE)[[1]]
  stopifnot(length(parts) == 4L, parts[[1]] %in% c("full", "staged", "prepared"), parts[[2]] %in% c("exact", "tolerance"))
  list(label = x[[1]], cut = parts[[1]], mode = parts[[2]], library = normalizePath(parts[[3]]),
    accepted = normalizePath(parts[[4]]))
})
names(rk) <- vapply(rk, `[[`, "", "label")
accepted_files <- lapply(rk, function(b) read_json(b$accepted, simplifyVector = FALSE))
value_tolerance <- 1e-13
gradient_tolerance <- 1e-12
stan_tolerance <- 1e-9

typed <- function(value, type) {
  v <- unlist(value, use.names = FALSE)
  if (is.null(v)) v <- if (grepl("Float64", type)) numeric() else integer()
  if (type %in% c("Bool")) return(as.logical(v))
  if (grepl("Int64", type)) return(as.integer(v))
  as.numeric(v) # "Inf" / "-Inf" strings become infinities
}
# Inputs a group omits take the model fixture's off values
# (delays/check_compiled.py with_defaults).
off_values <- list(params_lower = numeric(), params_upper = numeric(), prior_dist = integer(),
  prior_dist_params = numeric(), overdispersion_index = 0L, week_effect = 1L,
  obs_scale = FALSE, fraction_observed = 1, fraction_index = 0L,
  delay_np_est_groups = 1L, delay_np_est_alpha = numeric(), delay_np_est_pos = integer(),
  delay_id_truncation = 0L, any_accumulate = FALSE, accumulate = integer())
selected <- c("rep3_poisson_gp_off", "gt2_rep2_nb2_matern32",
  "all_composed_SE_length100_basis16", "all_accumulated_SE_length100_basis16")
find <- function(groups, name) Filter(function(g) identical(g$name, name), groups)[[1]]
scaled <- function(x, y) max(abs(x - y) / (1 + abs(y)))

contexts <- list()
parity <- list()
for (name in selected) {
  group <- find(reference$groups, name)
  raw <- group$data
  filled <- character()
  for (k in names(off_values)) if (is.null(raw[[k]])) { raw[k] <- list(off_values[[k]]); filled <- c(filled, k) }
  if (is.null(raw$day_of_week)) { raw$day_of_week <- rep(1L, raw$n_time); filled <- c(filled, "day_of_week") }
  d <- lapply(setNames(schema[-1, 2], schema[-1, 1]), function(type) NULL)
  stopifnot(all(names(d) %in% names(raw)))
  for (k in names(d)) d[[k]] <- typed(raw[[k]], schema[schema[, 1] == k, 2])
  rk_points <- sapply(group$points, function(p) as.numeric(unlist(p$q)))
  permutation <- as.integer(unlist(group$rk_to_stan))
  stan_points <- matrix(0, nrow(rk_points), ncol(rk_points))
  stan_points[permutation, ] <- rk_points
  handles <- lapply(rk, function(b) .Call("obs_bench_open", b$library, d, b$cut))
  basis_lengths <- vapply(handles, function(h) length(.Call("obs_bench_basis", h)), 0)
  d$gp_squared_exponential <- raw$gp_squared_exponential
  stan_data <- delay_stan_data(d)
  stan <- native_stan_open(stan_data)
  rk_gradients <- lapply(rk, function(b) list())
  stan_gradients <- list()
  errors <- list()
  for (j in seq_len(ncol(rk_points))) {
    gs <- lapply(handles, function(handle) .Call("obs_bench_gradient", handle, rk_points[, j]))
    s <- native_stan_gradient(stan, stan_points[, j])
    reference_stan <- as.numeric(unlist(group$points[[j]]$stan_gradient))
    saved <- lapply(names(rk), function(label) find(accepted_files[[label]]$results, name)$points[[j]])
    names(saved) <- names(rk)
    rk_gradient_errors <- vapply(names(rk), function(l) scaled(as.numeric(gs[[l]]), as.numeric(unlist(saved[[l]]$gradient))), 0)
    rk_value_errors <- vapply(names(rk), function(l) scaled(attr(gs[[l]], "value"), as.numeric(saved[[l]]$value)), 0)
    errors[[j]] <- c(
      setNames(rk_gradient_errors, paste0("gradient_", names(rk))),
      setNames(rk_value_errors, paste0("value_", names(rk))),
      stan_vs_rstan_gradient_scaled = scaled(as.numeric(s)[permutation], reference_stan),
      stan_vs_rstan_gradient_abs = max(abs(as.numeric(s)[permutation] - reference_stan)),
      stan_vs_rstan_value = abs(attr(s, "log_prob") - group$points[[j]]$stan_value)
    )
    for (label in names(rk)) {
      g <- gs[[label]]
      stopifnot(identical(saved[[label]]$point, group$points[[j]]$point))
      if (rk[[label]]$mode == "exact") {
        stopifnot(identical(as.numeric(g), as.numeric(unlist(saved[[label]]$gradient))),
          identical(attr(g, "value"), as.numeric(saved[[label]]$value)))
      } else {
        stopifnot(rk_gradient_errors[[label]] < gradient_tolerance, rk_value_errors[[label]] < value_tolerance)
      }
      rk_gradients[[label]][[j]] <- as.numeric(g)
    }
    stopifnot(errors[[j]][["stan_vs_rstan_gradient_scaled"]] < stan_tolerance,
      errors[[j]][["stan_vs_rstan_value"]] < stan_tolerance)
    stan_gradients[[j]] <- as.numeric(s)
  }
  contexts[[name]] <- list(rk = handles, stan = stan, rk_points = rk_points, stan_points = stan_points,
    rk_gradients = rk_gradients, stan_gradients = stan_gradients)
  parity[[name]] <- list(name = name, n_time = d$n_time, parameters = nrow(rk_points),
    gp_on = d$gp_on, gp_M = d$gp_M, gp_squared_exponential = d$gp_squared_exponential,
    week_effect = d$week_effect, estimated_params = length(d$params_lower),
    observation_family = d$observation_family, delay_id_truncation = d$delay_id_truncation,
    any_accumulate = d$any_accumulate, estimated_delays = length(d$delay_np_est_alpha),
    filled_inputs = filled, basis_length = as.list(basis_lengths),
    max_errors = as.list(apply(do.call(rbind, errors), 2, max)))
  cat(sprintf("checked %-38s Stan value |diff| %.3g, gradient scaled %.3g (abs %.3g)\n", name,
    parity[[name]]$max_errors$stan_vs_rstan_value, parity[[name]]$max_errors$stan_vs_rstan_gradient_scaled,
    parity[[name]]$max_errors$stan_vs_rstan_gradient_abs))
}
cat("checks passed: every RK gradient against its accepted results, Stan against rstan\n")

backends <- c(paste0("RK_", names(rk)), "Stan_cached_native")
call_batch <- function(context, backend, count) {
  if (backend == "Stan_cached_native") native_stan_batch(context$stan, context$stan_points, count)
  else .Call("obs_bench_batch", context$rk[[sub("^RK_", "", backend)]], context$rk_points, as.integer(count))
}
expected_checksum <- function(context, backend, count) {
  gradients <- if (backend == "Stan_cached_native") context$stan_gradients else context$rk_gradients[[sub("^RK_", "", backend)]]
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
round_load <- list()
schedule <- expand.grid(name = selected, backend = backends, stringsAsFactors = FALSE)
for (round in seq_len(5L)) {
  round_load[[round]] <- readLines("/proc/loadavg", warn = FALSE)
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
load_after <- readLines("/proc/loadavg", warn = FALSE)
per_round <- function(name, backend) {
  vapply(seq_len(5L), function(round) {
    x <- Filter(function(x) x$fixture == name && x$backend == backend && x$round == round, timing)[[1]]
    x$elapsed / x$iterations
  }, 0)
}
pairs <- list(full = c(before = "before_full", after = "after_full"),
  staged = c(before = "before_staged", after = "after_staged"))
pairs <- Filter(function(p) all(p %in% names(rk)), pairs)
summaries <- lapply(selected, function(name) {
  per <- lapply(setNames(backends, backends), function(backend) {
    hits <- Filter(function(x) x$fixture == name && x$backend == backend, timing)
    wall <- vapply(hits, function(x) 1e6 * x$elapsed / x$iterations, numeric(1))
    cpu <- vapply(hits, function(x) 1e6 * x$cpu / x$iterations, numeric(1))
    list(median_us = median(wall), range_us = range(wall), median_cpu_us = median(cpu))
  })
  stan_rounds <- per_round(name, "Stan_cached_native")
  ratios <- lapply(setNames(names(rk), names(rk)), function(label) per_round(name, paste0("RK_", label)) / stan_rounds)
  after_before <- lapply(pairs, function(p) {
    rounds <- per_round(name, paste0("RK_", p[["after"]])) / per_round(name, paste0("RK_", p[["before"]]))
    list(median_ratio = per[[paste0("RK_", p[["after"]])]]$median_us / per[[paste0("RK_", p[["before"]])]]$median_us,
      per_round = rounds, per_round_range = range(rounds),
      median_difference_us = per[[paste0("RK_", p[["after"]])]]$median_us - per[[paste0("RK_", p[["before"]])]]$median_us)
  })
  c(list(fixture = name,
    rk_over_stan = lapply(setNames(names(rk), names(rk)), function(label) per[[paste0("RK_", label)]]$median_us / per$Stan_cached_native$median_us),
    rk_over_stan_per_round = ratios,
    rk_over_stan_per_round_range = lapply(ratios, range),
    after_over_before = after_before),
    per, parity[[name]][c("n_time", "parameters", "gp_on", "gp_M", "gp_squared_exponential",
      "week_effect", "estimated_params", "delay_id_truncation", "any_accumulate",
      "estimated_delays", "basis_length")])
})
result <- list(
  status = "PASS", seed = 20261201, sampler_chains = 0L, fits = 0L, compilations = 0L,
  method = paste("Five randomized interleaved rounds of calibrated ~20 ms batches per configuration and",
    "backend; median warm wall-clock microseconds per gradient. Every backend runs in a",
    "compiled loop over the configuration's three reference points; data (and, for the staged",
    "cut, the GP basis from gp_basis; for the prepared cut, also the weighted count normaliser",
    "from count_log_normaliser) are bound once."),
  scope = paste("RK 0.1.532 21238e52 with native Enzyme 9b12ed29 through the shared exporter,",
    "default settings, native LLVM 21, in three package layouts: model 39277c1c with the full",
    "cut (staged density timed), the basis-input layout (model 39277c1c, no full cut) and the",
    "prepared-normaliser layout (model a8c18613). Cached native Stan and four configurations",
    "retained from the earlier GP-coefficient experiment. No end-to-end fits."),
  backends = rk, libraries = lapply(rk, `[[`, "library"),
  library_md5 = as.list(tools::md5sum(vapply(rk, `[[`, "", "library"))),
  load_before = load_before, load_per_round = round_load, load_after = load_after,
  parity = parity, summaries = summaries, timings = timing,
  session = capture.output(sessionInfo())
)
write_json(result, file.path(out, "results.json"), pretty = TRUE, auto_unbox = TRUE, digits = 17)
cat("\nmedian us per gradient (RK/Stan median; per-round range)\n")
for (x in summaries) {
  cat(sprintf("%s (T=%d, params=%d, GP=%s M=%d SE=%s, week=%d, est=%d, trunc=%d, acc=%s, est_delays=%d)\n",
    x$fixture, x$n_time, x$parameters, x$gp_on, x$gp_M, x$gp_squared_exponential, x$week_effect,
    x$estimated_params, x$delay_id_truncation, x$any_accumulate, x$estimated_delays))
  for (label in names(rk)) cat(sprintf("  %-14s %9.2f us  RK/Stan %.3f (%.3f-%.3f)\n", label,
    x[[paste0("RK_", label)]]$median_us, x$rk_over_stan[[label]],
    x$rk_over_stan_per_round_range[[label]][1], x$rk_over_stan_per_round_range[[label]][2]))
  cat(sprintf("  %-14s %9.2f us\n", "Stan", x$Stan_cached_native$median_us))
  for (cut in names(x$after_over_before)) {
    a <- x$after_over_before[[cut]]
    cat(sprintf("  after/before %-6s %.3f (rounds %.3f-%.3f), median difference %+.2f us\n", cut,
      a$median_ratio, a$per_round_range[1], a$per_round_range[2], a$median_difference_us))
  }
}
cat("load before:", load_before, "\nload after:", load_after, "\n")
