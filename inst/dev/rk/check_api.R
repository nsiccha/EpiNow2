# Rscript inst/dev/rk/check_api.R
# Reject malformed input before it can reach the compiled pointer interface.
source("inst/dev/rk/package_api.R")
source("inst/dev/rk/runtime_fixture.R")

testthat::test_that("runtime configurations are accepted", {
  for (case in cases) {
    testthat::expect_identical(validate_fixed_rt_data(case$data), case$data)
  }
})

testthat::test_that("malformed packed inputs are rejected", {
  data <- cases[[1]]$data
  for (bad in list(
    NULL, list(data), matrix(data), data[-1],
    replace(data, 1, NA_real_), replace(data, 2, Inf)
  )) {
    testthat::expect_error(validate_fixed_rt_data(bad))
  }
  changes <- list(
    c(1, -1), c(1, 1.5), c(1, .Machine$integer.max + 1),
    c(2, data[1] + 1), c(3, 0), c(4, 1), c(5, data[5] + 1),
    c(6, 0), c(7, 0), c(8, 0), c(10, -1), c(11, 0), c(12, -1),
    c(13, 0.1), c(14, -0.1),
    c(13 + data[4], -1), c(13 + data[4], 0.5),
    c(13 + data[4], .Machine$integer.max + 1),
    c(13 + data[4] + data[5], 0),
    c(13 + data[4] + data[5], data[2] + 1),
    c(13 + data[4] + data[5], 1.5)
  )
  for (change in changes) {
    testthat::expect_error(
      validate_fixed_rt_data(replace(data, change[1], change[2]))
    )
  }
  testthat::expect_error(validate_fixed_rt_data(
    replace(data, 12 + seq_len(data[4]), 0)
  ))
})

testthat::test_that("invalid initial values and chain counts are rejected", {
  data <- cases[[1]]$data
  for (initial in list(
    NULL, 1, c(1, 2, 3), c(NA, 1), c(1, Inf),
    matrix(c(1, 2)), c("1", "2")
  )) {
    testthat::expect_error(fit_model(data, initial), "initial must")
  }
  for (chains in list(NULL, 0, -1, 1.5, NA, Inf, c(1, 2), "2")) {
    testthat::expect_error(
      fit_model(data, c(0, 0), chains = chains), "chains must"
    )
  }
})
