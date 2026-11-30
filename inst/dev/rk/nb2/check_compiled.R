# Rscript inst/dev/rk/nb2/check_compiled.R ARTIFACT_DIRECTORY
source("inst/dev/rk/nb2/reference.R")
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 1L)
out <- normalizePath(args[[1]])
dll <- dyn.load(file.path(out, "rkcranbridge.so"))
symbol <- getNativeSymbolInfo("C_evaluate_model", dll)$address
evaluate <- function(q, data) .Call(symbol, as.double(q), as.double(data))
reference <- jsonlite::read_json(file.path(out, "reference.json"))
native <- scan(file.path(out, "native-values.txt"), quiet = TRUE)
index <- 0L
groups <- lapply(reference$groups, function(group) {
  data <- lapply(group$data, function(x) {
    if (is.list(x)) unlist(x, use.names = FALSE) else x
  })
  packed <- nb2_pack(data)
  points <- lapply(group$points, function(point) {
    index <<- index + 1L
    q <- as.double(unlist(point$q))
    before <- serialize(list(q = q, data = packed), NULL, xdr = FALSE)
    actual <- evaluate(q, packed)
    stopifnot(
      identical(before, serialize(
        list(q = q, data = packed), NULL, xdr = FALSE
      )),
      identical(actual, evaluate(q, packed))
    )
    expected <- point$expected$log_density
    fd <- as.double(unlist(point$finite_difference_gradient))
    stan <- as.double(unlist(point$stan_gradient))
    predicted <- as.double(unlist(point$predicted_stan_minus_finite_newton))
    residual <- stan - actual$gradient - predicted
    own_fd <- central_gradient(function(p) evaluate(p, packed)$value, q)
    stopifnot(
      is.finite(actual$value), all(is.finite(actual$gradient)),
      abs(actual$value - expected) < 1e-10 * (1 + abs(expected)),
      abs(native[index] - expected) < 1e-10 * (1 + abs(expected)),
      max(abs(actual$gradient - fd) / (1 + abs(fd))) < 2e-6,
      max(abs(actual$gradient - own_fd) / (1 + abs(own_fd))) < 2e-6,
      max(abs(residual) / (1 + abs(stan))) < 2e-7
    )
    list(
      q = q, value = actual$value, oracle_value = expected,
      julia_value = native[index], gradient = actual$gradient,
      oracle_fd_gradient = fd, compiled_fd_gradient = own_fd,
      stan_value = point$stan_value, stan_gradient = stan,
      stan_minus_enzyme = stan - actual$gradient,
      predicted_stan_minus_enzyme = predicted,
      attribution_residual = residual
    )
  })
  offsets <- vapply(points, function(point) {
    point$stan_value - point$value
  }, numeric(1))
  error <- max(abs(offsets - offsets[1]))
  scale <- 1 + max(abs(vapply(points, function(p) p$value, numeric(1))))
  stopifnot(error / scale < 1e-10)
  list(
    name = group$name, data = data, points = points,
    density_difference_error = error
  )
})
stopifnot(index == length(native))
first <- groups[[1]]
valid <- nb2_pack(first$data)
q <- first$points[[1]]$q
bad <- list(valid[-length(valid)])
for (family in c(-1, 0.5, 2, Inf, NaN)) {
  x <- valid
  x[length(x) - 1L] <- family
  bad[[length(bad) + 1L]] <- x
}
for (dispersion in c(0, -1, Inf, NaN, 1e-300, 1e300)) {
  x <- valid
  x[length(x)] <- dispersion
  bad[[length(bad) + 1L]] <- x
}
for (x in bad) {
  stopifnot(inherits(try(evaluate(q, x), silent = TRUE), "try-error"))
}
stopifnot(identical(evaluate(q, valid), evaluate(q, valid)))
points <- unlist(
  lapply(groups, function(group) group$points), recursive = FALSE
)
maximum <- function(fn) max(vapply(points, fn, numeric(1)))
result <- list(
  sampler_chains = 0L, groups = groups,
  summary = list(
    points = index, malformed_inputs_rejected = length(bad),
    density_max_absolute_error = maximum(function(p) {
      abs(p$value - p$oracle_value)
    }),
    gradient_max_scaled_fd_error = maximum(function(p) {
      max(abs(p$gradient - p$oracle_fd_gradient) /
        (1 + abs(p$oracle_fd_gradient)))
    }),
    stan_gradient_max_absolute_difference = maximum(function(p) {
      max(abs(p$stan_minus_enzyme))
    }),
    attribution_max_absolute_residual = maximum(function(p) {
      max(abs(p$attribution_residual))
    }),
    attribution_max_scaled_residual = maximum(function(p) {
      max(abs(p$attribution_residual) / (1 + abs(p$stan_gradient)))
    })
  )
)
jsonlite::write_json(result, file.path(out, "comparison.json"),
  pretty = TRUE, auto_unbox = TRUE, digits = 17
)
print(result$summary)
