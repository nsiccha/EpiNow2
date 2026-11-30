posterior_sample_fixture <- function(iterations = 4L, chains = 2L) {
  variables <- c(
    "theta", paste0("trajectory[", seq_len(12), "]"),
    "matrix[1,1]", "matrix[2,1]", "matrix[1,2]", "matrix[2,2]",
    "matrix[1,3]", "matrix[2,3]"
  )
  draws <- array(
    NA_real_, c(iterations, chains, length(variables)),
    dimnames = list(NULL, NULL, variables)
  )
  theta <- matrix(seq_len(iterations * chains), iterations, chains)
  draws[, , 1] <- theta
  for (i in seq_len(12)) {
    draws[, , i + 1] <- theta + 100 * i
  }
  for (i in seq_len(6)) {
    draws[, , i + 13] <- theta + 1000 * i
  }
  posterior::as_draws_array(draws)
}

test_that("extract_posterior_samples preserves joint draws", {
  draws <- posterior_sample_fixture()
  samples <- extract_posterior_samples(draws)

  expect_named(samples, c("theta", "trajectory", "matrix"))
  expect_equal(dim(samples$theta), c(8L, 1L))
  expect_equal(dim(samples$trajectory), c(8L, 12L))
  expect_equal(dim(samples$matrix), c(8L, 2L, 3L))
  expect_equal(sort(samples$theta[, 1]), seq_len(8))
  for (i in seq_len(12)) {
    expect_equal(samples$trajectory[, i], samples$theta[, 1] + 100 * i)
  }
  for (j in seq_len(3)) {
    for (i in seq_len(2)) {
      expect_equal(
        samples$matrix[, i, j],
        samples$theta[, 1] + 1000 * (i + 2 * (j - 1))
      )
    }
  }
})

test_that("extract_posterior_samples handles reordered columns", {
  draws <- posterior::as_draws_df(posterior_sample_fixture())
  variables <- rev(posterior::variables(draws))
  draws <- draws[, c(variables, ".chain", ".iteration", ".draw")]
  samples <- extract_posterior_samples(draws)

  expect_equal(dim(samples$trajectory), c(8L, 12L))
  expect_equal(samples$trajectory[, 12], samples$theta[, 1] + 1200)
  expect_equal(samples$matrix[, 2, 3], samples$theta[, 1] + 6000)
})

test_that("extract_posterior_samples retains singleton dimensions", {
  samples <- extract_posterior_samples(posterior_sample_fixture(1L, 1L))

  expect_equal(dim(samples$theta), c(1L, 1L))
  expect_equal(dim(samples$trajectory), c(1L, 12L))
  expect_equal(dim(samples$matrix), c(1L, 2L, 3L))
  expect_equal(samples$theta[1, 1], 1)
  expect_equal(samples$matrix[1, 2, 3], 6001)
})

test_that("extract_stan_samples converts CmdStan posterior draws", {
  draws <- posterior::as_draws_df(posterior_sample_fixture())
  model <- structure(
    list(
      metadata = function() {
        list(
          stan_variables = c("theta", "trajectory", "matrix")
        )
      },
      draws = function(variables, format) {
        expect_identical(format, "df")
        posterior::subset_draws(draws, variable = variables)
      }
    ),
    class = "CmdStanMCMC"
  )

  samples <- extract_stan_samples(model)
  expect_equal(samples$trajectory[, 1], samples$theta[, 1] + 100)
  selected <- extract_stan_samples(model, pars = "trajectory")
  expect_named(selected, "trajectory")
  excluded <- extract_stan_samples(model, pars = "matrix", include = FALSE)
  expect_named(excluded, c("theta", "trajectory"))
  expect_equal(excluded$trajectory[, 12], excluded$theta[, 1] + 1200)
})
