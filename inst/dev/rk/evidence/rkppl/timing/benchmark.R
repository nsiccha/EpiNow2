# Warm gradient timing of the package's compiled density against cached
# native Stan, at the four configurations every earlier timing used. No fits,
# chains or compilation.
#
# Backends, interleaved in randomised rounds of calibrated ~20 ms batches:
# - RK_package: the installed package's epinow2_lp_gradient, in a C loop over
#   the configuration's three points (bench_bridge.c; the input record is
#   read once per batch by the package's own generated reader);
# - RK_package_call: the same entry through the package's own R binding
#   (`.rk_epinow2_lp_gradient`), one R call per gradient, as an R caller
#   would use it;
# - RK_earlier: the earlier generated kernel's last build (model a8c18613,
#   RK 0.1.541, Enzyme d446e665, prepared cut) through its own timing bridge,
#   so the change is measured in the same rounds;
# - Stan_native: the cached native Stan harness, in a C++ loop;
# - Stan_call: the same harness, one R call per gradient.
#
# Mode `binding` attributes RK_package_call's cost per call instead, timing
# RK_package and RK_package_call beside two parts of a call:
# - RK_read: the package's generated input reader alone, in a C loop, one
#   read per gradient as the binding does;
# - R_call_floor: an R call that takes the same input list and returns a
#   result shaped like the binding's but does no work.
#
# Usage, from the worktree root, through run_timing.sh:
#   Rscript benchmark.R time|alloc|binding OUT_DIR ...
suppressPackageStartupMessages(library(Rcpp))
suppressPackageStartupMessages(library(rstan)) # loads RcppParallel's TBB
suppressPackageStartupMessages(library(jsonlite))
args <- commandArgs(trailingOnly = TRUE)
stopifnot(
  length(args) == 11L,
  args[[1]] %in% c("time", "alloc", "binding")
)
mode <- args[[1]]
out <- normalizePath(args[[2]], mustWork = TRUE)
paths <- list(
  package_lib = args[[3]], bridge_so = args[[4]], earlier_bridge_so = args[[5]],
  earlier_library = args[[6]], compiled_inputs = args[[7]],
  developer_bits = args[[8]], reference = args[[9]], schema = args[[10]],
  stan_harness = args[[11]]
)
paths <- lapply(paths, normalizePath, mustWork = TRUE)
source("inst/dev/rk/evidence/delays/reference.R") # delay_stan_data
source("inst/dev/rk/package/developer_points.R") # developer_inputs, _bits
source(paths$stan_harness) # native_stan_open / _gradient / _batch

# The installed package first: the bridge links against its shared library,
# so the dynamic loader binds the bridge to this already-loaded copy.
ns <- loadNamespace("EpiNow2", lib.loc = paths$package_lib)
stopifnot(startsWith(getNamespaceInfo(ns, "path"), paths$package_lib))
paths$package_so <- normalizePath(
  file.path(getNamespaceInfo(ns, "path"), "libs", "EpiNow2.so")
)
bridge_dll <- dyn.load(paths$bridge_so)
earlier_dll <- dyn.load(paths$earlier_bridge_so)
call_entry <- function(name, inputs) get(paste0(".rk_", name), ns)(inputs)
lp_gradient <- get(".rk_epinow2_lp_gradient", ns)
clock <- function() .Call("rk_bench_clock", PACKAGE = bridge_dll[["name"]])
floor_symbol <- getNativeSymbolInfo("rk_bench_floor", bridge_dll)

selected <- c(
  "rep3_poisson_gp_off", "gt2_rep2_nb2_matern32",
  "all_composed_SE_length100_basis16", "all_accumulated_SE_length100_basis16"
)
find <- function(groups, name) {
  Filter(function(g) identical(g$name, name), groups)[[1]]
}
scaled <- function(x, y) max(abs(x - y) / (1 + abs(y)))

# The earlier kernel's inputs: its schema's types, with the off values a
# group omits (as in evidence/normaliser-input/timing/benchmark.R, whose
# reference groups and accepted results these are).
schema <- read_json(paths$schema, simplifyVector = TRUE)$inputs
typed <- function(value, type) {
  v <- unlist(value, use.names = FALSE)
  if (is.null(v)) v <- if (grepl("Float64", type)) numeric() else integer()
  if (type %in% c("Bool")) return(as.logical(v))
  if (grepl("Int64", type)) return(as.integer(v))
  as.numeric(v)
}
off_values <- list(
  params_lower = numeric(), params_upper = numeric(), prior_dist = integer(),
  prior_dist_params = numeric(), overdispersion_index = 0L, week_effect = 1L,
  obs_scale = FALSE, fraction_observed = 1, fraction_index = 0L,
  delay_np_est_groups = 1L, delay_np_est_alpha = numeric(),
  delay_np_est_pos = integer(), delay_id_truncation = 0L,
  any_accumulate = FALSE, accumulate = integer()
)
earlier_data <- function(raw) {
  for (k in names(off_values)) {
    if (is.null(raw[[k]])) raw[k] <- list(off_values[[k]])
  }
  if (is.null(raw$day_of_week)) raw$day_of_week <- rep(1L, raw$n_time)
  d <- lapply(setNames(schema[-1, 2], schema[-1, 1]), function(type) NULL)
  stopifnot(all(names(d) %in% names(raw)))
  for (k in names(d)) d[[k]] <- typed(raw[[k]], schema[schema[, 1] == k, 2])
  d
}

compiled <- read_json(paths$compiled_inputs, simplifyVector = FALSE)
bits <- read_json(paths$developer_bits, simplifyVector = FALSE)
reference <- read_json(paths$reference, simplifyVector = FALSE)

# Per configuration: every backend's gradients at the three points, each held
# to its record before any timing.
contexts <- list()
parity <- list()
for (name in selected) {
  program <- find(compiled, name)
  record <- find(bits$groups, name)
  earlier <- find(reference$groups, name)
  inputs <- developer_inputs(call_entry, program)
  u <- sapply(program$points, function(p) developer_number(p$unconstrained))
  q <- sapply(earlier$points, function(p) as.numeric(unlist(p$q)))
  to_program <- as.integer(unlist(program$old_to_program))
  stopifnot(identical(u[to_program, , drop = FALSE], q))
  to_stan <- as.integer(unlist(earlier$rk_to_stan))
  s <- matrix(0, nrow(q), ncol(q))
  s[to_stan, ] <- q
  per_point <- lapply(seq_len(ncol(u)), function(j) {
    x <- inputs
    x$unconstrained <- u[, j]
    x
  })
  inputs <- per_point[[1]] # the batch replaces the point in its loop
  d <- earlier_data(earlier$data)
  earlier_handle <- .Call("obs_bench_open", paths$earlier_library, d,
    "prepared",
    PACKAGE = earlier_dll[["name"]]
  )
  d$gp_squared_exponential <- earlier$data$gp_squared_exponential
  stan <- native_stan_open(delay_stan_data(d))
  gradients <- list(RK_package = list(), RK_earlier = list(), Stan = list())
  errors <- list()
  for (j in seq_len(ncol(u))) {
    point <- record$points[[j]]
    stopifnot(identical(point$point, program$points[[j]]$point))
    g <- lp_gradient(per_point[[j]])
    stopifnot(
      identical(developer_bits(g$value), point$value),
      identical(developer_bits(g$gradient$unconstrained), point$gradient)
    )
    e <- .Call("obs_bench_gradient", earlier_handle, q[, j],
      PACKAGE = earlier_dll[["name"]]
    )
    st <- native_stan_gradient(stan, s[, j])
    stan_reference <- as.numeric(unlist(earlier$points[[j]]$stan_gradient))
    errors[[j]] <- c(
      stan_vs_rstan_gradient_scaled = scaled(as.numeric(st)[to_stan],
        stan_reference),
      stan_vs_rstan_value = abs(attr(st, "log_prob") -
        earlier$points[[j]]$stan_value),
      earlier_vs_package_value = abs(attr(e, "value") - g$value),
      earlier_vs_package_gradient_scaled = scaled(as.numeric(e),
        g$gradient$unconstrained[to_program])
    )
    stopifnot(
      errors[[j]][["stan_vs_rstan_gradient_scaled"]] < 1e-9,
      errors[[j]][["stan_vs_rstan_value"]] < 1e-9
    )
    gradients$RK_package[[j]] <- g$gradient$unconstrained
    gradients$RK_earlier[[j]] <- as.numeric(e)
    gradients$Stan[[j]] <- as.numeric(st)
  }
  contexts[[name]] <- list(
    inputs = inputs, per_point = per_point, u = u, q = q, s = s,
    earlier = earlier_handle, stan = stan, gradients = gradients
  )
  parity[[name]] <- list(
    name = name, n_time = d$n_time, parameters = nrow(u), gp_on = d$gp_on,
    gp_M = d$gp_M, week_effect = d$week_effect,
    observation_family = d$observation_family,
    any_accumulate = d$any_accumulate,
    max_errors = as.list(apply(do.call(rbind, errors), 2, max))
  )
  cat(sprintf(
    "checked %-38s package bit-identical to its record; Stan vs rstan %.3g; earlier vs package %.3g scaled\n",
    name, parity[[name]]$max_errors$stan_vs_rstan_gradient_scaled,
    parity[[name]]$max_errors$earlier_vs_package_gradient_scaled
  ))
}

# A batch's checksum, the harnesses' own: the sum over i of
# gradient_{i mod points}[i mod parameters].
expected_checksum <- function(gradients, count) {
  p <- length(gradients[[1]])
  m <- length(gradients)
  total <- 0
  for (i in 0:(count - 1L)) total <- total + gradients[[i %% m + 1L]][i %% p + 1L]
  total
}
call_loop <- function(context, count, call) {
  m <- length(context$per_point)
  p <- nrow(context$u)
  total <- 0
  for (i in 0:(count - 1L)) total <- total + call(i %% m + 1L)[i %% p + 1L]
  total
}
backends <- if (mode == "binding") {
  c("RK_package", "RK_package_call", "RK_read", "R_call_floor")
} else {
  c("RK_package", "RK_package_call", "RK_earlier", "Stan_native", "Stan_call")
}
reference_gradients <- function(context, backend) {
  switch(backend,
    RK_package = , RK_package_call = context$gradients$RK_package,
    RK_earlier = context$gradients$RK_earlier,
    context$gradients$Stan
  )
}
call_batch <- function(context, backend, count) {
  switch(backend,
    RK_package = .Call("rk_bench_batch", context$inputs, context$u,
      as.integer(count),
      PACKAGE = bridge_dll[["name"]]
    ),
    RK_package_call = call_loop(context, count, function(j) {
      lp_gradient(context$per_point[[j]])$gradient$unconstrained
    }),
    RK_earlier = .Call("obs_bench_batch", context$earlier, context$q,
      as.integer(count),
      PACKAGE = earlier_dll[["name"]]
    ),
    Stan_native = native_stan_batch(context$stan, context$s, count),
    Stan_call = call_loop(context, count, function(j) {
      as.numeric(native_stan_gradient(context$stan, context$s[, j]))
    }),
    RK_read = .Call("rk_bench_read", context$inputs, as.integer(count),
      PACKAGE = bridge_dll[["name"]]
    ),
    R_call_floor = {
      n <- nrow(context$u)
      total <- 0
      for (i in 0:(count - 1L)) {
        total <- total + length(.Call(floor_symbol,
          context$per_point[[i %% length(context$per_point) + 1L]], n
        )$gradient$unconstrained)
      }
      total
    }
  )
}
check_batch <- function(context, backend, count, checksum) {
  if (backend %in% c("RK_read", "R_call_floor")) {
    stopifnot(checksum == count * nrow(context$u))
    return(invisible())
  }
  expected <- expected_checksum(reference_gradients(context, backend), count)
  stopifnot(is.finite(checksum),
    abs(checksum - expected) <= 1e-9 * (1 + abs(expected)))
}

if (mode == "alloc") {
  # Allocation calls per gradient of the compiled loops, counted by an
  # LD_PRELOADed interposer between begin/end hooks.
  stopifnot(nzchar(Sys.getenv("LD_PRELOAD")))
  fields <- c(
    "malloc", "calloc", "realloc", "free", "malloc_bytes", "realloc_bytes",
    "aligned", "calloc_bytes"
  )
  count <- 3000L
  rows <- list()
  for (name in selected) {
    context <- contexts[[name]]
    runs <- list(
      RK_package = function() {
        .Call("rk_bench_alloc", context$inputs, context$u, count,
          PACKAGE = bridge_dll[["name"]]
        )
      },
      RK_earlier = function() {
        .Call("obs_bench_alloc", context$earlier, context$q, count,
          PACKAGE = earlier_dll[["name"]]
        )
      }
    )
    for (backend in names(runs)) {
      invisible(call_batch(context, backend, 30L))
      a <- runs[[backend]]()
      b <- runs[[backend]]()
      stopifnot(identical(a[1:8], b[1:8]))
      check_batch(context, backend, count, a[[9]])
      per <- as.list(setNames(a[1:8] / count, fields))
      rows[[length(rows) + 1L]] <- c(
        list(fixture = name, backend = backend, gradients = count), per
      )
      cat(sprintf(
        "%-38s %-11s malloc %7.2f calloc %5.2f realloc %7.2f free %7.2f\n",
        name, backend, per$malloc, per$calloc, per$realloc, per$free
      ))
    }
  }
  write_json(list(
    method = paste(
      "Calls per gradient, counted by an LD_PRELOAD interposer between",
      "begin/end hooks around a compiled loop of", count, "gradients cycling",
      "over the configuration's three reference points (after 30 warm-up",
      "gradients); two repeats must agree exactly."
    ),
    fits = 0L, chains = 0L, rows = rows
  ), file.path(out, "alloc.json"), pretty = TRUE, auto_unbox = TRUE, digits = 17)
  quit(save = "no")
}

# Calibrate each batch to about 20 ms.
counts <- list()
for (name in selected) {
  for (backend in backends) {
    context <- contexts[[name]]
    invisible(call_batch(context, backend, 15L))
    start <- clock()
    invisible(call_batch(context, backend, 150L))
    elapsed <- clock() - start
    n <- min(1e5, max(30, 0.02 * 150 / max(elapsed, 1e-5)))
    counts[[paste(name, backend)]] <- as.integer(3L * ceiling(n / 3))
  }
}
set.seed(20261209)
load_before <- readLines("/proc/loadavg", warn = FALSE)
timing <- list()
round_load <- list()
rounds <- 5L
schedule <- expand.grid(name = selected, backend = backends,
  stringsAsFactors = FALSE)
for (round in seq_len(rounds)) {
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
    check_batch(context, backend, count, checksum)
    timing[[length(timing) + 1L]] <- list(
      fixture = name, backend = backend, round = round, iterations = count,
      elapsed = elapsed, cpu = unname(cpu[["user.self"]] + cpu[["sys.self"]]),
      checksum = checksum
    )
  }
}
load_after <- readLines("/proc/loadavg", warn = FALSE)

per_round <- function(name, backend) {
  vapply(seq_len(rounds), function(round) {
    x <- Filter(function(x) {
      x$fixture == name && x$backend == backend && x$round == round
    }, timing)[[1]]
    1e6 * x$elapsed / x$iterations
  }, 0)
}

if (mode == "binding") {
  # Per call, within each round: the gradient, the reader, the empty call,
  # and what is left of RK_package_call beyond those three.
  summaries <- lapply(selected, function(name) {
    us <- lapply(setNames(backends, backends), function(b) per_round(name, b))
    rest <- us$RK_package_call - us$RK_package - us$RK_read - us$R_call_floor
    c(
      list(fixture = name),
      parity[[name]][c("n_time", "parameters")],
      list(
        median_us = lapply(us, median), per_round_us = us,
        remainder_us = list(median = median(rest), per_round = rest)
      )
    )
  })
  write_json(list(
    status = "PASS", seed = 20261209, rounds = rounds, fits = 0L,
    sampler_chains = 0L, compilations = 0L,
    method = paste(
      "Randomised interleaved rounds of calibrated ~20 ms batches; ",
      "microseconds per call. remainder = RK_package_call - RK_package -",
      "RK_read - R_call_floor, within each round."
    ),
    counts = counts, load_before = load_before, load_per_round = round_load,
    load_after = load_after, summaries = summaries, timings = timing
  ), file.path(out, "binding.json"),
  pretty = TRUE, auto_unbox = TRUE, digits = 17
  )
  for (x in summaries) {
    cat(sprintf("%s (T=%d, %d parameters)\n", x$fixture, x$n_time,
      x$parameters))
    for (b in backends) {
      cat(sprintf("  %-16s %9.2f us\n", b, x$median_us[[b]]))
    }
    cat(sprintf("  remainder        %9.2f us\n", x$remainder_us$median))
  }
  cat("load before:", load_before, "\nload after:", load_after, "\n")
  quit(save = "no")
}
ratios <- list(
  package_over_stan = c("RK_package", "Stan_native"),
  earlier_over_stan = c("RK_earlier", "Stan_native"),
  package_over_earlier = c("RK_package", "RK_earlier"),
  package_call_over_stan_call = c("RK_package_call", "Stan_call")
)
summaries <- lapply(selected, function(name) {
  us <- lapply(setNames(backends, backends), function(b) per_round(name, b))
  paired <- lapply(ratios, function(r) {
    x <- us[[r[[1]]]] / us[[r[[2]]]]
    list(median = median(x), per_round = x, range = range(x))
  })
  binding <- us$RK_package_call - us$RK_package
  c(
    list(fixture = name),
    parity[[name]][c("n_time", "parameters", "gp_on", "gp_M", "week_effect")],
    list(
      median_us = lapply(us, median), per_round_us = us, ratios = paired,
      binding_overhead_us = list(median = median(binding), per_round = binding)
    )
  )
})
result <- list(
  status = "PASS", seed = 20261209, rounds = rounds, fits = 0L,
  sampler_chains = 0L, compilations = 0L,
  method = paste(
    "Randomised interleaved rounds of calibrated ~20 ms batches per",
    "configuration and backend; microseconds per warm gradient. Ratios are",
    "paired within a round, then the median over rounds is reported. Every",
    "batch's checksum is checked against the recorded gradients."
  ),
  libraries = list(
    package = paths$package_so, earlier = paths$earlier_library,
    stan = paths$stan_harness
  ),
  library_sha256 = as.list(tools::sha256sum(c(
    paths$package_so, paths$earlier_library
  ))),
  counts = counts, load_before = load_before, load_per_round = round_load,
  load_after = load_after, parity = parity, summaries = summaries,
  timings = timing, session = capture.output(sessionInfo())
)
write_json(result, file.path(out, "results.json"),
  pretty = TRUE, auto_unbox = TRUE, digits = 17
)
cat("\nmedian us per gradient; paired ratios (median over rounds, range)\n")
for (x in summaries) {
  cat(sprintf("%s (T=%d, %d parameters)\n", x$fixture, x$n_time,
    x$parameters))
  for (b in backends) cat(sprintf("  %-16s %9.2f us\n", b, x$median_us[[b]]))
  for (r in names(ratios)) {
    cat(sprintf("  %-28s %.3f (%.3f-%.3f)\n", r, x$ratios[[r]]$median,
      x$ratios[[r]]$range[1], x$ratios[[r]]$range[2]))
  }
  cat(sprintf("  binding overhead %.2f us per call\n",
    x$binding_overhead_us$median))
}
cat("load before:", load_before, "\nload after:", load_after, "\n")
