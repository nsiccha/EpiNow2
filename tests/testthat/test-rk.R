# The compiled kernel against Stan's log density and gradient, recorded by
# inst/dev/rk/package/test_points.R. Stan drops constants, so only differences
# between points compare.
references <- readRDS(test_path("rk", "points.rds"))

expect_matches_stan <- function(model) {
  reference <- references[[model]]
  prepared <- .rk_prepare(reference$stan_data, model = model)
  results <- lapply(reference$points, function(point) {
    .rk_log_prob(prepared, point$unconstrained, gradient = TRUE)
  })
  offsets <- mapply(function(point, result) {
    point$program_value - result$value
  }, reference$points, results)
  expect_lt(abs(diff(offsets)), 1e-8)
  for (i in seq_along(results)) {
    expect_equal(
      results[[i]]$gradient, reference$points[[i]]$program_gradient,
      tolerance = 1e-6
    )
    # The density alone is compiled separately from the one with the gradient,
    # so a platform that fuses multiplications may round them differently.
    expect_equal(
      .rk_log_prob(prepared, reference$points[[i]]$unconstrained),
      results[[i]]$value,
      tolerance = 1e-12
    )
  }
}

test_that("compiled estimate_infections matches Stan's density and gradient", {
  expect_matches_stan("estimate_infections")
})

test_that("compiled estimate_secondary matches Stan's density and gradient", {
  expect_matches_stan("estimate_secondary")
})

test_that("compiled estimate_truncation matches Stan's density and gradient", {
  expect_matches_stan("estimate_truncation")
})

test_that("compiled models return their trajectories by name", {
  reference <- references$estimate_infections
  prepared <- .rk_prepare(reference$stan_data)
  paths <- .rk_trajectories(
    prepared, reference$points[[1]]$unconstrained, c("R", "infections")
  )
  expect_named(paths, c("R", "infections"))
  expect_true(all(is.finite(unlist(paths)) & unlist(paths) > 0))
})

test_that("compiled models error for malformed input", {
  reference <- references$estimate_infections
  u <- reference$points[[1]]$unconstrained
  prepared <- .rk_prepare(reference$stan_data)
  expect_error(.rk_log_prob(prepared, u[-1]))
  expect_error(.rk_log_prob(prepared, as.character(u)), "numeric vector")
  expect_error(.rk_trajectories(prepared, u, "unknown"), "no trajectory")
  expect_error(.rk_prepare(reference$stan_data, model = "unknown"))
  broken <- prepared
  broken$inputs$cases <- integer()
  expect_error(.rk_log_prob(broken, u))
})
