library(rkgpeval)
fixture_env <- new.env(parent = baseenv())
sys.source(system.file("test-data", "observation.R", package = "rkgpeval"),
           envir = fixture_env)
bits <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) max(c(0, abs(x - y) / (1 + abs(y))))
fails <- function(expr) {
    inherits(tryCatch(expr, error = function(e) e), "error")
}
basis_names <- c("gp_on", "gp_M", "gp_L", "n_time", "n_centre",
                 "gp_stationary", "gp_future_fixed", "gp_fixed_from")
groups <- fixture_env$observation
points <- 0L
repeats <- 0L
recoveries <- 0L
max_trajectory_error <- 0
for (g in groups) {
    for (p in g$points) {
        before <- bits(list(g$data, p$q))
        basis <- gp_basis(g$data[basis_names])
        basis_before <- bits(basis)
        full <- gp_evaluate(p$q, g$data, "full")
        stopifnot(length(full$gradient) == length(p$q),
                  scaled(full$value, p$value) < 2e-12,
                  scaled(full$gradient, p$gradient) < 2e-11,
                  abs(full$value - p$oracle_value) < 1e-9,
                  scaled(full$gradient, p$oracle_fd) < 2e-7)
        staged <- gp_evaluate(p$q, g$data, "staged", basis)
        stopifnot(identical(bits(staged), bits(full)))
        for (mode in c("full", "staged")) for (repeat_id in 1:3) {
            stopifnot(identical(bits(gp_evaluate(p$q, g$data, mode, basis)), bits(full)))
            repeats <- repeats + 1L
        }
        trajectories <- gp_trajectories(p$q, g$data)
        stopifnot(identical(names(trajectories), c("R", "infections", "expected_reports")))
        expected <- list(p$oracle_R, p$oracle_infections, p$oracle_reports)
        for (j in 1:3) {
            stopifnot(length(trajectories[[j]]) == length(expected[[j]]),
                      all(is.finite(trajectories[[j]])))
            max_trajectory_error <- max(max_trajectory_error,
                                        scaled(trajectories[[j]], expected[[j]]))
        }
        stopifnot(max_trajectory_error < 1e-12,
                  identical(bits(gp_trajectories(p$q, g$data)), bits(trajectories)),
                  identical(bits(list(g$data, p$q)), before),
                  identical(bits(basis), basis_before))
        points <- points + 1L
    }
    # Malformed observation inputs are refused through the model status;
    # valid calls then reproduce the earlier result.
    p <- g$points[[1L]]
    expected <- gp_evaluate(p$q, g$data, "full")
    stopifnot(fails(gp_evaluate(head(p$q, -1L), g$data, "full")))
    n_params <- length(g$data$params_lower)
    if (n_params) {
        short_bounds <- g$data
        short_bounds$params_upper <- head(short_bounds$params_upper, -1L)
        stopifnot(fails(gp_evaluate(p$q, short_bounds, "full")))
    }
    if (isTRUE(g$data$week_effect > 1L)) {
        short_days <- g$data
        short_days$day_of_week <- head(short_days$day_of_week, -1L)
        past_week <- short_days
        past_week$day_of_week <- c(short_days$day_of_week, g$data$week_effect + 1L)
        missing_days <- g$data
        missing_days$day_of_week <- NULL
        stopifnot(fails(gp_evaluate(p$q, short_days, "full")),
                  fails(gp_evaluate(p$q, past_week, "full")),
                  fails(gp_evaluate(p$q, missing_days, "full")),
                  fails(gp_trajectories(p$q, missing_days)))
    }
    if (isTRUE(g$data$obs_scale)) {
        past_fraction <- g$data
        past_fraction$fraction_index <- n_params + 1L
        stopifnot(fails(gp_evaluate(p$q, past_fraction, "full")))
    }
    stopifnot(identical(bits(gp_evaluate(p$q, g$data, "full")), bits(expected)))
    recoveries <- recoveries + 1L
}
stopifnot(length(groups) == 19L, points == 57L)
cat("PASS", points, "observation-model points in", length(groups), "groups,",
    repeats, "repeated evaluations,", recoveries,
    "malformed-input recoveries; trajectories within",
    format(max_trajectory_error, digits = 3), "of the oracle; no fits or chains\n")
