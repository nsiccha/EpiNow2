# Independent R boundary checks for the shared-model trajectory WANTs.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
source(file.path(args[[2L]], "fixtures.R"), local = TRUE)
trajectories <- getExportedValue(args[[1L]], "gp_trajectories")
bits <- function(x) serialize(x, NULL, version = 3L)
checks <- 0L
check <- function(x) {
  stopifnot(isTRUE(x))
  checks <<- checks + 1L
}
same <- function(x, y) check(identical(bits(x), bits(y)))
bad <- function(expr) {
  check(tryCatch({force(expr); FALSE}, error = function(e) TRUE))
}
for (fixture in list(base, off)) {
  original <- bits(fixture)
  result <- trajectories(fixture$q, fixture$data)
  same(names(result), c("R", "infections", "expected_reports"))
  check(length(result$R) == fixture$data$n_time)
  check(length(result$expected_reports) == fixture$data$n_time)
  check(length(result$infections) ==
          fixture$data$seeding_time + fixture$data$n_time)
  same(bits(fixture), original)
  same(trajectories(fixture$q, fixture$data), result)

  # These fields belong to likelihood/prior recipes, not trajectory WANTs.
  unused <- c("cases", "case_times", "rt_meanlog", "rt_sdlog", "initial_sd",
              "initial_window", "obs_weight", "bp_prior_sd",
              "alpha_prior_mean", "alpha_prior_sd", "rho_prior_meanlog",
              "rho_prior_sdlog", "observation_family",
              "reporting_overdispersion")
  minimal <- fixture$data[setdiff(names(fixture$data), unused)]
  minimal_bits <- bits(minimal)
  same(trajectories(fixture$q, minimal), result)
  same(bits(minimal), minimal_bits)

  # The breakpoint scale is a prior coordinate, outside these WANTs.
  if (fixture$data$bp_n > 0) {
    prior_only <- fixture$q
    prior_only[3L] <- NaN
    prior_bits <- bits(prior_only)
    same(trajectories(prior_only, minimal), result)
    same(bits(prior_only), prior_bits)
  }

  # R-owned returned vectors must be independent of callers and future calls.
  modified <- result
  modified$R[] <- -999
  modified$infections[] <- -888
  modified$expected_reports[] <- -777
  same(trajectories(fixture$q, minimal), result)
  same(bits(fixture), original)

  bad(trajectories(fixture$q[1L], minimal))
  same(trajectories(fixture$q, minimal), result)
  short <- minimal
  short$breakpoints <- head(short$breakpoints, -1L)
  bad(trajectories(fixture$q, short))
  same(trajectories(fixture$q, minimal), result)

  # Empty reporting delay is the documented identity observation transform.
  no_delay <- minimal
  no_delay$reporting_pmf <- numeric(0)
  unlagged <- trajectories(fixture$q, no_delay)
  same(unlagged$R, result$R)
  same(unlagged$infections, result$infections)
  same(unlagged$expected_reports,
       tail(unlagged$infections, fixture$data$n_time))
}
inactive <- off$data
inactive$gp_M <- -4L
inactive$gp_L <- -1
inactive$rho_lower <- Inf
inactive$rho_upper <- NaN
inactive_before <- bits(inactive)
same(trajectories(off$q, inactive), trajectories(off$q, off$data))
same(bits(inactive), inactive_before)
cat("PASS independent trajectory R ownership, dependency, indexing and recovery checks:",
    checks, "assertions; no fits or chains\n")
