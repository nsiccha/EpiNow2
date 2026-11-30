library(rkgpeval)
fixture_env <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixture_env)
sys.source(system.file("test-data", "trajectories.R", package = "rkgpeval"),
           envir = fixture_env)
bits <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) max(c(0, abs(x-y)/(1+abs(y))))
max_error <- 0
repeats <- 0L
stopifnot(length(fixture_env$fixtures) == 22L,
          length(fixture_env$trajectory_expected) == 22L)
for (f in fixture_env$fixtures) {
    reference <- fixture_env$trajectory_expected[[f$name]]
    stopifnot(!is.null(reference))
    before <- bits(f)
    result <- gp_trajectories(f$q, f$data)
    stopifnot(identical(names(result), c("R", "infections", "expected_reports")))
    for (name in names(result)) {
        stopifnot(length(result[[name]]) == length(reference[[name]]),
                  all(is.finite(result[[name]])))
        error <- scaled(result[[name]], reference[[name]])
        stopifnot(error < 2e-12)
        max_error <- max(max_error, error)
    }
    for (repeat_id in 1:3) {
        stopifnot(identical(bits(gp_trajectories(f$q, f$data)), bits(result)),
                  identical(bits(f), before))
        repeats <- repeats + 1L
    }
    minimal <- f$data[fixture_env$trajectory_data_names]
    stopifnot(identical(bits(gp_trajectories(f$q, minimal)), bits(result)))
    ignored <- minimal
    ignored$observation_family <- "unused by these WANTs"
    ignored$cases <- list(NULL)
    ignored$rt_sdlog <- list(NULL)
    stopifnot(identical(bits(gp_trajectories(f$q, ignored)), bits(result)))
}
cat("PASS", length(fixture_env$fixtures), "trajectory fixtures,", repeats,
    "same-buffer repeats; max scaled error", format(max_error, digits = 17),
    "; input bytes and minimal dependencies preserved; no fits or chains\n")
