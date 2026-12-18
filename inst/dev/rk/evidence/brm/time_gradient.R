# Warm time per gradient of two builds of the package's compiled kernel, and of
# Stan through rstan, on the same data: each group of POINTS.rds (as
# package/program_points.R writes them) at its first point. No fits or chains.
#
# Each build is a shared library of one commit's src/rk_kernel.c and
# src/rk_bindings.c, driven by the same commit's R/rk.R, so each reads the data
# in its own form. An R call returns one gradient, the form R callers use. The
# backends take turns in random order, in batches of about 50 ms; the medians
# over the rounds are reported in microseconds per gradient.
# Usage: Rscript time_gradient.R OLD.so OLD_RK.R NEW.so NEW_RK.R POINTS.rds \
#   OUTPUT.json [ROUNDS]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 6:7)
rounds <- if (length(args) == 7L) as.integer(args[[7]]) else 7L
suppressPackageStartupMessages(library(EpiNow2))
model <- getFromNamespace("stanmodels", "EpiNow2")$estimate_infections

# One commit's R/rk.R, its entries bound to that commit's library.
interface <- function(library, source, name) {
  copy <- file.path(tempdir(), paste0(name, ".so"))
  file.copy(library, copy)
  dll <- dyn.load(copy)
  env <- new.env(parent = asNamespace("EpiNow2"))
  sys.source(source, env)
  used <- unique(unlist(regmatches(
    readLines(source), gregexpr("\\.rk_epinow2[A-Za-z0-9_]*", readLines(source))
  )))
  for (entry in used) {
    symbol <- sub("^\\.rk_", "rk_r_", entry)
    if (is.loaded(symbol, PACKAGE = dll[["name"]])) {
      assign(entry, local({
        address <- getNativeSymbolInfo(symbol, dll)
        function(inputs) .Call(address, inputs)
      }), envir = env)
    }
  }
  env
}
builds <- list(
  old = interface(args[[1]], args[[2]], "old"),
  new = interface(args[[3]], args[[4]], "new")
)

groups <- readRDS(args[[5]])
set.seed(1)
results <- lapply(setNames(names(groups), names(groups)), function(name) {
  group <- groups[[name]]
  s <- group$stan_data
  point <- group$points[[1]]
  sampled <- group$data$delay_params_sample
  if (is.null(sampled)) sampled <- numeric()
  old <- builds$old$.rk_prepare(s, sampled)
  old_inputs <- old$inputs
  # The hand-written kernel takes Stan's coordinates in the order its
  # `.rk_prepare` gives, and a generated kernel the program's.
  old_point <- if (is.null(old$order)) {
    list(q = point$unconstrained, gradient = point$program_gradient)
  } else {
    list(q = point$stan_q[old$order], gradient = point$stan_gradient[old$order])
  }
  old_inputs$unconstrained <- old_point$q
  new <- builds$new$.rk_prepare(s, sampled)
  new_inputs <- new$inputs
  new_inputs$unconstrained <- point$unconstrained
  evaluator <- rstan::sampling(model, data = s, chains = 0, refresh = 0)
  calls <- list(
    old = function() builds$old$.rk_epinow2_lp_gradient(old_inputs),
    new = function() builds$new$.rk_epinow2_lp_gradient(new_inputs),
    stan = function() {
      rstan::grad_log_prob(evaluator, point$stan_q, adjust_transform = TRUE)
    }
  )
  # Every backend is at the same point of the same density.
  stopifnot(
    max(abs(calls$new()$gradient$unconstrained - point$program_gradient)) <
      5e-7,
    max(abs(calls$old()$gradient$unconstrained - old_point$gradient)) < 5e-7
  )
  batch <- function(call, count) {
    started <- proc.time()[["elapsed"]]
    for (i in seq_len(count)) call()
    proc.time()[["elapsed"]] - started
  }
  counts <- vapply(calls, function(call) {
    batch(call, 200L)
    ceiling(0.05 / (max(batch(call, 1000L), 1e-3) / 1000))
  }, 0)
  times <- replicate(rounds, {
    turns <- sample(names(calls))
    taken <- vapply(turns, function(b) {
      1e6 * batch(calls[[b]], counts[[b]]) / counts[[b]]
    }, 0)
    taken[names(calls)]
  })
  medians <- apply(times, 1, median)
  cat(sprintf(
    paste(
      "%-20s days %3d coordinates %3d: old %7.1f, new %7.1f, Stan %7.1f us;",
      "new/old %.2f\n"
    ),
    name, s$t, length(point$unconstrained), medians[["old"]],
    medians[["new"]], medians[["stan"]], medians[["new"]] / medians[["old"]]
  ))
  list(
    days = s$t, coordinates = length(point$unconstrained),
    median_us = as.list(medians), times_us = times
  )
})
jsonlite::write_json(results, args[[6]],
  auto_unbox = TRUE, digits = NA, pretty = TRUE
)
