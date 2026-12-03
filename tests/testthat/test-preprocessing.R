cases <- data.table::copy(example_confirmed)
cases[, confirm := frollsum(confirm, 7)]
cases <- cases[seq(7, nrow(cases), 7)]
cases[2, confirm := NA]

test_that("fill_missing works with NA and missing cases", {
  filled <- fill_missing(
    cases,
    missing_dates = "accumulate", initial_accumulate = 7
  )
  expect_equal(nrow(filled), nrow(cases) * 7)
  expect_true(all(filled[!is.na(confirm), accumulate] == FALSE))
  expect_equal(filled[1:7, accumulate], c(rep(TRUE, 6), FALSE))
})

test_that("fill_missing works with by columns", {
  complete <- CJ(
    date = cases$date,
    country = c("A", "B"),
    obs = c("Cases", "Deaths")
  )
  more_cases <- merge(cases, complete, by = "date")
  filled <- fill_missing(
    more_cases,
    missing_obs = "accumulate", initial_accumulate = 7,
    by = c("country", "obs")
  )
  expect_equal(nrow(filled), nrow(more_cases) * 7)
  expect_true(all(filled[!is.na(confirm), accumulate] == FALSE))
})

test_that("fill_missing warns about initial data points", {
  expect_message(
    fill_missing(cases, missing_dates = "accumulate"),
    "Detected fixed accumulation frequency"
  )
  shifted <- copy(cases)
  shifted[1, date := date + 1]
  expect_warning(
    fill_missing(shifted, missing_dates = "accumulate"),
    "Initial data point not marked as accumulated"
  )
})

test_that("add_horizon works", {
  expect_equal(nrow(add_horizon(cases, horizon = 7L)), nrow(cases) + 7L)
})

test_that("fill_missing retains observed group combinations and date ranges", {
  data <- data.table(
    date = as.Date("2020-01-01") + c(0, 2, 4, 6),
    country = c("A", "A", "B", "B"),
    region = c("a", "a", "b", "b"),
    confirm = 1:4
  )
  for (mode in c("ignore", "accumulate", "zero")) {
    result <- fill_missing(
      data,
      missing_dates = mode, initial_accumulate = 2,
      by = c("country", "region")
    )
    expected <- rbindlist(lapply(c("A", "B"), function(group) {
      fill_missing(
        data[country == group],
        missing_dates = mode,
        initial_accumulate = 2, by = c("country", "region")
      )
    }))
    setkey(expected, date, country, region)
    expect_equal(result, expected)
    expect_equal(nrow(result), 8L)
  }
})

test_that("filter_leading_zeros handles missing observations", {
  data <- data.table(
    date = as.Date("2020-01-01") + 0:5,
    confirm = c(NA, 0, 5, NA, 0, 6)
  )
  expect_equal(filter_leading_zeros(data), data[3:6])
})

test_that("filter_leading_zeros handles groups separately", {
  data <- data.table(
    date = rep(as.Date("2020-01-01") + 0:2, 3),
    country = rep(c("A", "A", "B"), each = 3),
    region = rep(c("a", "b", "a"), each = 3),
    secondary = c(0, 4, 5, NA, 0, 6, 1, 0, NA)
  )
  expected <- data[c(7, 8, 2, 9, 6, 3)]
  result <- filter_leading_zeros(
    data[9:1],
    obs_column = "secondary", by = c("country", "region")
  )
  expect_equal(result, expected)
})

test_that("filter_leading_zeros handles groups named V1", {
  for (groups in list(c("A", "B"), c(2L, 1L), factor(c("A", "B")))) {
    data <- data.table(
      date = rep(as.Date("2020-01-01") + 0:2, 2),
      V1 = rep(groups, each = 3),
      region = "one",
      confirm = c(0, 1, 2, 0, 0, 3)
    )
    for (by in list("V1", c("region", "V1"), c("V1", "region"))) {
      expect_equal(filter_leading_zeros(data, by = by), data[c(2, 3, 6)])
    }
  }
})

test_that("filter_leading_zeros preserves input data frames", {
  data <- data.frame(
    date = as.Date("2020-01-01") + 0:2, confirm = c(0, 1, 0)
  )
  original <- copy(data)
  expect_equal(filter_leading_zeros(data), as.data.table(original[2:3, ]))
  expect_identical(data, original)
})

test_that("filter_leading_zeros retains ordinary filtering behaviour", {
  data <- data.table(
    date = as.Date("2020-01-01") + 0:4, confirm = c(0, 0, 3, 0, 4)
  )
  expect_equal(filter_leading_zeros(data[5:1]), data[3:5])
  expect_warning(empty <- filter_leading_zeros(data[1:2]), "no non-missing")
  expect_equal(empty, data[0])
})

test_that("add_horizon identifies gaps correctly", {
  filled <- fill_missing(
    cases,
    missing_dates = "accumulate", initial_accumulate = 7
  )
  expect_message(
    result <- add_horizon(filled, horizon = 7),
    "Forecasts accumulated every 7 days"
  )
  result <- add_horizon(filled, horizon = 7, accumulate = 7)
  expect_true(all(result[seq(.N - 6, .N - 1), accumulate]))
  expect_false(result[.N, accumulate])
})

test_that("add_horizon doesn't try to identify non-equally spaced gaps", {
  reported_irregular <- example_confirmed[c(seq(1, 43, by = 7), 45)]
  filled <- suppressWarnings(
    fill_missing(reported_irregular, missing_dates = "accumulate")
  )
  result <- add_horizon(filled, horizon = 7)
  expect_false(any(result[seq(.N - 6, .N), accumulate]))
})

test_that("add_breakpoints sets breakpoints correctly for valid dates", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:4,
    confirm = 1:5
  )
  result <- add_breakpoints(data, dates = as.Date(c("2020-01-02", "2020-01-04")))
  expect_equal(result$breakpoint, c(0, 1, 0, 1, 0))
})

test_that("add_breakpoints adds breakpoint column if missing", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3
  )
  result <- add_breakpoints(data, dates = as.Date("2020-01-02"))
  expect_true("breakpoint" %in% colnames(result))
  expect_equal(result$breakpoint, c(0, 1, 0))
})

test_that("add_breakpoints throws error if date not in data", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3
  )
  expect_error(
    add_breakpoints(data, dates = as.Date("2020-01-10")),
    "Breakpoint date.*not found in data"
  )
})

test_that("add_breakpoints works with no dates supplied", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3
  )
  result <- add_breakpoints(data)
  expect_equal(result$breakpoint, c(0, 0, 0))
})

test_that("add_breakpoints resets NA breakpoints to 0", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3,
    breakpoint = c(NA, 1, NA)
  )
  result <- add_breakpoints(data, dates = as.Date("2020-01-01"))
  expect_equal(result$breakpoint, c(1, 1, 0))
})

test_that("pad_reported_cases pads with NA by default and correct number of rows", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:4,
    confirm = 1:5
  )
  padded <- pad_reported_cases(data, 3)
  expect_equal(nrow(padded), nrow(data) + 3)
  expect_true(all(is.na(padded$confirm[1:3])))
  expect_equal(padded$date[1], as.Date("2019-12-29"))
  expect_equal(padded$confirm[4:8], 1:5)
})

test_that("pad_reported_cases pads with custom value", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3
  )
  padded <- pad_reported_cases(data, 2, with = 0)
  expect_equal(padded$confirm[1:2], c(0, 0))
  expect_equal(padded$confirm[3:5], 1:3)
})

test_that("pad_reported_cases adds accumulate and breakpoint columns if present", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3,
    accumulate = c(TRUE, FALSE, TRUE),
    breakpoint = c(0, 1, 0)
  )
  padded <- pad_reported_cases(data, 2, with = 99)
  expect_equal(padded$accumulate[1:2], c(FALSE, FALSE))
  expect_equal(padded$breakpoint[1:2], c(0, 0))
  expect_equal(padded$confirm[1:2], c(99, 99))
  expect_equal(padded$confirm[3:5], 1:3)
})

test_that("pad_reported_cases does nothing if n = 0", {
  data <- data.table::data.table(
    date = as.Date("2020-01-01") + 0:2,
    confirm = 1:3
  )
  padded <- pad_reported_cases(data, 0)
  expect_equal(padded, data)
})
