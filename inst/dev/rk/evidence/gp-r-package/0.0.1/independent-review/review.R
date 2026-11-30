# Independent R boundary checks against already accepted fixture values.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
package <- args[[1L]]
source(file.path(args[[2L]], "fixtures.R"), local = TRUE)
evaluate <- getExportedValue(package, "gp_evaluate")
prepare <- getExportedValue(package, "gp_basis")
bits <- function(x) serialize(x, NULL, version = 3L)
checks <- 0L
same <- function(x, y) {
  stopifnot(identical(bits(x), bits(y)))
  checks <<- checks + 1L
}
bad <- function(expr) {
  failed <- tryCatch({force(expr); FALSE}, error = function(e) TRUE)
  stopifnot(failed)
  checks <<- checks + 1L
}
basis <- prepare(base$data)
before <- bits(base)
for (mode in c("original", "full", "staged")) {
  expected <- evaluate(base$q, base$data, mode = mode, basis = basis)
  same(bits(base), before)
  # R's two ordinary representations of exactly integral input data agree.
  integers <- base$data
  for (name in c("cases", "case_times", "breakpoints")) {
    integers[[name]] <- as.integer(integers[[name]])
  }
  same(evaluate(base$q, integers, mode = mode, basis = basis), expected)
  # Malformed ABI inputs must fail before entering an unsafe native call.
  bad(evaluate(base$q, within(base$data, n_time <- 2^63),
               mode = mode, basis = basis))
  bad(evaluate(base$q, within(base$data, gp_on <- NA),
               mode = mode, basis = basis))
  bad(evaluate(base$q, within(base$data, cases <- c(1.5, cases[-1L])),
               mode = mode, basis = basis))
  bad(evaluate(base$q[1L], base$data, mode = mode, basis = basis))
  same(evaluate(base$q, base$data, mode = mode, basis = basis), expected)
  same(bits(base), before)
  # Original/full do not consume the optional cached-basis argument.
  if (mode != "staged") {
    same(evaluate(base$q, base$data, mode = mode, basis = "unused"), expected)
  }
}
staged <- evaluate(base$q, base$data, mode = "staged", basis = basis)
same(evaluate(base$q, base$data, mode = "staged",
              basis = c(basis, NaN, Inf)), staged)
bad(evaluate(base$q, base$data, mode = "staged", basis = head(basis, -1L)))
same(evaluate(base$q, base$data, mode = "staged", basis = basis), staged)
same(bits(base), before)

# gp_basis is a HAVE/WANT slice: it needs only its eight declared inputs.
basis_names <- c("gp_on", "gp_M", "gp_L", "n_time", "n_centre",
                 "gp_stationary", "gp_future_fixed", "gp_fixed_from")
same(prepare(base$data[basis_names]), basis)

# Nonfinite/negative inactive Float64 settings remain lazy in the R boundary.
inactive <- off$data
inactive$gp_M <- -4L
inactive$gp_L <- -1
inactive$alpha_prior_mean <- NaN
inactive$alpha_prior_sd <- NaN
inactive$rho_prior_meanlog <- NaN
inactive$rho_prior_sdlog <- NaN
inactive$rho_lower <- Inf
inactive$rho_upper <- NaN
inactive_bits <- bits(inactive)
same(prepare(inactive[basis_names]), numeric(0))
for (mode in c("original", "full", "staged")) {
  expected <- evaluate(off$q, off$data, mode = mode, basis = numeric(0))
  same(evaluate(off$q, inactive, mode = mode, basis = numeric(0)), expected)
  same(bits(inactive), inactive_bits)
}
cat("PASS independent R ABI, inactive-input, prefix and recovery checks:",
    checks, "assertions; no fits or chains\n")
