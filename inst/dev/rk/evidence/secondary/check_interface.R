# The package's private interface (R/rk.R: .rk_prepare, .rk_log_prob,
# .rk_trajectories) over both programs, before the entries are vendored: the
# entries it calls are bound to development libraries built by
# build_libraries.sh, and R/rk.R is sourced beside them.
#
# - estimate_secondary, at every make_points.R configuration and point:
#   Stan minus the density is constant per configuration (spread < 1e-9), the
#   gradient, in Stan's order, is within 5e-7 absolute and 2e-7 scaled of
#   Stan's, the secondary series is within 1e-10 relative of Stan's, and
#   each call repeats its bits and leaves the prepared inputs unchanged.
# - estimate_infections, at the captured builder points
#   (inst/dev/rk/package/builder_points.R): the interface returns exactly the
#   bits of the interface before it covered both programs (REFERENCE_RK_R, the
#   committed R/rk.R it replaces) on the same library: the prepared inputs,
#   values, gradients and trajectories.
# - Malformed use is refused: an unknown model, an unknown trajectory, sampled
#   delay parameters for estimate_secondary, and a point of the wrong length.
#
# Usage: Rscript check_interface.R SECONDARY_LIBRARY STAGE.rds [STAGE.rds...]
#   -- INFECTIONS_LIBRARY BUILDER_POINTS.rds REFERENCE_RK_R
args <- commandArgs(trailingOnly = TRUE)
split <- match("--", args)
stopifnot(!is.na(split), split >= 3L, length(args) == split + 3L)
load_library <- function(path, name) {
  copy <- file.path(tempdir(), paste0(name, ".so"))
  file.copy(path, copy, overwrite = TRUE)
  dyn.load(copy)[["name"]]
}
secondary_dll <- load_library(args[[1]], "secondary")
infections_dll <- load_library(args[[split + 1L]], "infections")
bind <- function(env, names, dll) {
  for (name in names) {
    assign(paste0(".rk_", name), local({
      symbol <- paste0("rk_r_", name)
      function(inputs) .Call(symbol, inputs, PACKAGE = dll)
    }), envir = env)
  }
}
interface <- function(source) {
  env <- new.env()
  bind(env, c("epinow2_secondary_lp", "epinow2_secondary_lp_gradient",
              "epinow2_secondary_data", "epinow2_secondary"), secondary_dll)
  bind(env, c("epinow2_lp", "epinow2_lp_gradient", "epinow2_data",
              "epinow2_R", "epinow2_infections", "epinow2_reports",
              "epinow2_obs_reports", "epinow2_R_adj", "epinow2_gen_R",
              "epinow2_r"), infections_dll)
  sys.source(source, env)
  env
}
env <- interface("R/rk.R")
before <- interface(args[[split + 3L]])
prepare <- env$.rk_prepare
log_prob <- env$.rk_log_prob
trajectories <- env$.rk_trajectories
bytes <- function(x) serialize(x, NULL)
scaled <- function(a, b) max(c(0, abs(a - b) / (1 + abs(b))))

worst <- c(spread = 0, gradient_abs = 0, gradient_scaled = 0, secondary = 0)
configurations <- 0L
for (path in args[2:(split - 1L)]) {
  for (name in names(groups <- readRDS(path))) {
    group <- groups[[name]]
    prepared <- prepare(group$stan_data, model = "estimate_secondary")
    kept <- bytes(prepared)
    offsets <- numeric()
    for (point in group$points) {
      result <- log_prob(prepared, point$stan_q, gradient = TRUE)
      paths <- trajectories(prepared, point$stan_q)
      stopifnot(
        identical(names(paths), "secondary"),
        identical(log_prob(prepared, point$stan_q), result$value),
        identical(log_prob(prepared, point$stan_q, gradient = TRUE), result),
        identical(trajectories(prepared, point$stan_q), paths),
        identical(bytes(prepared), kept)
      )
      offsets <- c(offsets, point$stan_value - result$value)
      residual <- abs(point$stan_gradient - result$gradient)
      worst["gradient_abs"] <- max(worst["gradient_abs"], residual)
      worst["gradient_scaled"] <- max(worst["gradient_scaled"],
        residual / (1 + abs(point$stan_gradient)))
      worst["secondary"] <- max(worst["secondary"],
        scaled(paths$secondary, as.numeric(point$stan_secondary)))
    }
    worst["spread"] <- max(worst["spread"], diff(range(offsets)))
    configurations <- configurations + 1L
  }
}
cat("estimate_secondary:", configurations, "configurations\n")
print(signif(worst, 3))
stopifnot(worst["spread"] < 1e-9, worst["gradient_abs"] < 5e-7,
          worst["gradient_scaled"] < 2e-7, worst["secondary"] <= 1e-10)

builders <- readRDS(args[[split + 2L]])
points <- 0L
for (name in names(builders)) {
  group <- builders[[name]]
  sample <- group$data$delay_params_sample
  if (is.null(sample)) sample <- numeric()
  prepared <- prepare(group$stan_data, sample)
  reference <- before$.rk_prepare(group$stan_data, sample)
  stopifnot(
    identical(prepared$inputs, reference$inputs),
    identical(prepared$order, reference$order)
  )
  for (point in group$points) {
    stopifnot(
      identical(log_prob(prepared, point$q, gradient = TRUE),
                before$.rk_log_prob(reference, point$q, gradient = TRUE)),
      identical(log_prob(prepared, point$q),
                before$.rk_log_prob(reference, point$q)),
      identical(trajectories(prepared, point$q),
                before$.rk_trajectories(reference, point$q))
    )
    points <- points + 1L
  }
}
cat("estimate_infections:", length(builders), "configurations,", points,
    "points identical\n")

refused <- function(expr) {
  inherits(tryCatch(force(expr), error = function(e) e), "error")
}
secondary <- prepare(groups[[1]]$stan_data, model = "estimate_secondary")
q <- groups[[1]]$points[[1]]$stan_q
stopifnot(
  refused(prepare(groups[[1]]$stan_data, model = "estimate_truncation")),
  refused(prepare(groups[[1]]$stan_data, 1, model = "estimate_secondary")),
  refused(trajectories(secondary, q, which = "R")),
  refused(log_prob(secondary, q[-1]))
)
cat("INTERFACE_PASS\n")
