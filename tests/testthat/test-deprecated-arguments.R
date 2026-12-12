# These tests stop each call at the first input check after the argument
# checks, or just before fitting, so no model is compiled or sampled.
stop_after_argument_checks <- function(...) {
  stop("stopped after argument checks")
}

secondary_data <- function() {
  cases <- data.table::as.data.table(example_confirmed)[1:60]
  cases[, `:=`(primary = confirm, secondary = round(0.4 * confirm))]
}

expect_interval_guidance <- function(warning) {
  text <- gsub("[[:space:]]+", " ", conditionMessage(warning))
  expect_match(text, "parameter intervals[^()]*summary\\(fit, CrIs = 0\\.8\\)")
  expect_match(
    text, "prediction intervals[^()]*get_predictions\\(fit, CrIs = 0\\.8\\)"
  )
}

test_that("estimate_truncation warns for arguments that have no effect", {
  local_mocked_bindings(check_reports_valid = stop_after_argument_checks)
  expect_ignored <- function(...) {
    lifecycle::expect_deprecated(expect_error(
      estimate_truncation(example_truncated, ...),
      "stopped after argument checks"
    ))
  }
  expect_interval_guidance(expect_ignored(CrIs = 0.5))
  expect_ignored(filter_leading_zeros = TRUE)
  warning <- expect_ignored(zero_threshold = 1)
  text <- gsub("[[:space:]]+", " ", conditionMessage(warning))
  expect_match(text, "Omit .*zero_threshold")
  expect_match(text, "complete daily counts")
  expect_match(text, "Keep observed zeros as zero")
  expect_false(grepl("apply_zero_threshold", text))
  expect_ignored(chains = 2, iter = 200)
})

test_that("estimate_secondary warns for arguments that have no effect", {
  local_mocked_bindings(check_reports_valid = stop_after_argument_checks)
  expect_ignored <- function(...) {
    lifecycle::expect_deprecated(expect_error(
      estimate_secondary(secondary_data(), ...),
      "stopped after argument checks"
    ))
  }
  expect_interval_guidance(expect_ignored(CrIs = 0.5))
  expect_ignored(CrIs = 1.5)
  expect_ignored(model = NULL)
  expect_ignored(weigh_delay_priors = TRUE)
})

test_that("simulate_infections and simulate_secondary warn for CrIs", {
  local_mocked_bindings(check_simulation_input = stop_after_argument_checks)
  lifecycle::expect_deprecated(expect_error(
    simulate_infections(R = data.frame(), initial_infections = 1, CrIs = 0.5),
    "stopped after argument checks"
  ))
  lifecycle::expect_deprecated(expect_error(
    simulate_secondary(primary = data.frame(), CrIs = 0.5),
    "stopped after argument checks"
  ))
})

test_that("estimation functions do not warn with default arguments", {
  local_mocked_bindings(check_reports_valid = stop_after_argument_checks)
  expect_no_warning(expect_error(
    estimate_truncation(example_truncated), "stopped after argument checks"
  ))
  expect_no_warning(expect_error(
    estimate_secondary(secondary_data()), "stopped after argument checks"
  ))
})

test_that("estimation functions pass verbose to the fit", {
  seen <- new.env()
  local_mocked_bindings(create_stan_args = function(..., verbose) {
    seen$verbose <- c(seen$verbose, verbose)
    stop("stopped before fitting")
  })
  for (verbose in c(TRUE, FALSE)) {
    expect_error(
      estimate_truncation(example_truncated, verbose = verbose),
      "stopped before fitting"
    )
    expect_error(
      suppressMessages(estimate_secondary(secondary_data(), verbose = verbose)),
      "stopped before fitting"
    )
  }
  expect_identical(seen$verbose, c(TRUE, TRUE, FALSE, FALSE))
})
