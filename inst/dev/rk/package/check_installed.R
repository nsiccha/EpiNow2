# Installed-package checks; no compilation, sampler, chain or fitting call.
# Usage: Rscript check_installed.R DEVELOPER_JSON BUILDER_ATTRIBUTED_RDS
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
suppressPackageStartupMessages(library(EpiNow2))
evaluate <- getFromNamespace(".rk_evaluate", "EpiNow2")
basis_cut <- getFromNamespace(".rk_basis", "EpiNow2")
trajectory_cut <- getFromNamespace(".rk_trajectories", "EpiNow2")
map_data <- getFromNamespace(".rk_stan_data", "EpiNow2")
stopifnot(!any(grepl("^\\.rk_", getNamespaceExports("EpiNow2"))))
bytes <- function(x) serialize(x, NULL, version = 3L)
bits <- function(x) {
  paste(format(writeBin(as.numeric(x), raw(), size = 8, endian = "little")),
    collapse = ""
  )
}
scaled <- function(x, y) {
  stopifnot(length(x) == length(y), identical(is.nan(x), is.nan(y)))
  defined <- !is.nan(y)
  max(c(0, abs(x[defined] - y[defined]) / (1 + abs(y[defined]))))
}
reference <- jsonlite::fromJSON(args[1], simplifyVector = FALSE)
schema <- reference$schema
restore <- function(point) {
  data <- point$data
  for (field in schema) {
    name <- field[[1]]
    if (name == "q") next
    value <- unlist(data[[name]], use.names = FALSE)
    data[[name]] <- if (field[[2]] == "Bool") {
      as.logical(value)
    } else {
      as.numeric(value)
    }
  }
  list(q = as.numeric(unlist(point$q)), data = data)
}
for (point in reference$points) {
  x <- restore(point)
  before <- bytes(x)
  basis <- basis_cut(x$data)
  saved_basis <- bytes(basis)
  for (mode in c("full", "staged")) {
    result <- evaluate(x$q, x$data, mode, basis)
    stopifnot(
      bits(result$value) == point$value_bits,
      bits(result$gradient) == point$gradient_bits
    )
    for (repeat_id in 1:3) {
      stopifnot(
        identical(evaluate(x$q, x$data, mode, basis), result),
        identical(bytes(x), before),
        identical(bytes(basis), saved_basis)
      )
    }
  }
}
cat("DEVELOPER_BIT_IDENTITY_PASS", length(reference$points), "points\n")

builders <- readRDS(args[2])
for (name in names(builders)) {
  group <- builders[[name]]
  mapping <- map_data(group$stan_data, group$data$delay_params_sample)
  stopifnot(
    identical(mapping$order, group$order),
    identical(mapping$data, group$data)
  )
  basis <- basis_cut(mapping$data)
  offsets <- numeric()
  for (point in group$points) {
    before <- bytes(list(point$q, mapping$data, basis))
    full <- evaluate(point$q, mapping$data, "full", NULL)
    staged <- evaluate(point$q, mapping$data, "staged", basis)
    stopifnot(identical(full, staged))
    offsets <- c(offsets, point$value - full$value)
    residual <- point$gradient - full$gradient - point$growth_attribution
    stopifnot(
      max(c(0, abs(residual))) <= 5e-7,
      scaled(residual, numeric(length(residual))) <= 5e-7,
      max(c(0, abs(residual) / (1 + abs(point$gradient)))) <= 2e-7
    )
    trajectories <- trajectory_cut(point$q, mapping$data)
    stopifnot(identical(
      names(trajectories),
      c(
        "R", "infections", "reports", "obs_reports",
        "R_adj", "gen_R", "r"
      )
    ))
    for (port in names(point$trajectories)) {
      stopifnot(
        length(trajectories[[port]]) ==
          length(point$trajectories[[port]]),
        scaled(
          trajectories[[port]],
          as.numeric(point$trajectories[[port]])
        ) <= 1e-10
      )
    }
    stopifnot(identical(
      names(point$oracle_trajectories), c("R_adj", "gen_R", "r")
    ))
    for (port in names(point$oracle_trajectories)) {
      stopifnot(scaled(
        trajectories[[port]], point$oracle_trajectories[[port]]
      ) <= 1e-10)
    }
    stopifnot(
      identical(trajectory_cut(point$q, mapping$data), trajectories),
      identical(evaluate(point$q, mapping$data, "full", NULL), full),
      identical(bytes(list(point$q, mapping$data, basis)), before)
    )
  }
  stopifnot(diff(range(offsets)) <= 1e-9)
  cat("BUILDER_PACKAGE_PASS", name, length(group$points), "points\n")
}

# These malformed fields are all active at the selected point. Unused fields
# remain model inputs; their contents do not become extra boundary constraints.
group <- builders$matern32
q <- group$points[[1]]$q
data <- group$data
basis <- basis_cut(data)
expected <- evaluate(q, data, "full", NULL)
bad <- function(expr) {
  caught <- tryCatch(
    {
      force(expr)
      FALSE
    },
    error = function(e) TRUE
  )
  stopifnot(caught, identical(evaluate(q, data, "full", NULL), expected))
}
bad(evaluate(q, data, "unknown", NULL))
bad(evaluate("wrong type", data, "full", NULL))
bad(evaluate(q[-length(q)], data, "full", NULL))
bad(evaluate(q, NULL, "full", NULL))
bad(evaluate(q, within(data, case_times <- integer()), "full", NULL))
bad(evaluate(q, within(data, week_effect <- NA_integer_), "full", NULL))
bad(evaluate(q, within(data, gp_on <- 2), "full", NULL))
bad(evaluate(q, data, "staged", numeric()))
bad(basis_cut(within(data, gp_M <- -1)))
bad(trajectory_cut(q[-length(q)], data))
cat("BOUNDARY_RECOVERY_PASS 10 cases; fits 0 chains 0\n")
