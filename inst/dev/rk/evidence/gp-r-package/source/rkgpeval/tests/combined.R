library(rkgpeval)
fixture_env <- new.env(parent = baseenv())
sys.source(system.file("test-data", "combined.R", package = "rkgpeval"),
           envir = fixture_env)
bits <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) max(c(0, abs(x - y) / (1 + abs(y))))
fails <- function(expr) {
    inherits(tryCatch(expr, error = function(e) e), "error")
}
basis_names <- c("gp_on", "gp_M", "gp_L", "n_time", "n_centre",
                 "gp_stationary", "gp_future_fixed", "gp_fixed_from")
groups <- fixture_env$combined
points <- 0L
repeats <- 0L
recoveries <- 0L
for (g in groups) {
    for (p in g$points) {
        before <- bits(list(g$data, p$q))
        basis <- gp_basis(g$data[basis_names])
        basis_before <- bits(basis)
        original <- NULL
        for (mode in c("original", "full", "staged")) {
            result <- gp_evaluate(p$q, g$data, mode, basis)
            stopifnot(length(result$gradient) == length(p$q),
                      scaled(result$value, p$value) < 2e-12,
                      scaled(result$gradient, p$gradient) < 2e-11,
                      abs(result$value - p$oracle_value) < 1e-9,
                      scaled(result$gradient, p$oracle_fd) < 2e-7)
            if (is.null(original)) original <- result
            stopifnot(abs(result$value - original$value) < 3e-10,
                      scaled(result$gradient, original$gradient) < 2e-11)
            for (repeat_id in 1:3) {
                stopifnot(identical(bits(gp_evaluate(p$q, g$data, mode, basis)),
                                    bits(result)))
                repeats <- repeats + 1L
            }
            stopifnot(identical(bits(list(g$data, p$q)), before),
                      identical(bits(basis), basis_before))
        }
        points <- points + 1L
    }
    # Malformed inputs are refused through the model status; valid calls then
    # reproduce the earlier result.
    p <- g$points[[1L]]
    expected <- gp_evaluate(p$q, g$data, "original")
    short <- g$data
    short$breakpoints <- head(short$breakpoints, -1L)
    stopifnot(fails(gp_evaluate(head(p$q, -1L), g$data, "original")),
              fails(gp_evaluate(p$q, short, "original")))
    if (isTRUE(g$data$gp_on)) {
        basis <- gp_basis(g$data[basis_names])
        stopifnot(fails(gp_evaluate(p$q, g$data, "staged", head(basis, -1L))))
    }
    stopifnot(identical(bits(gp_evaluate(p$q, g$data, "original")),
                        bits(expected)))
    recoveries <- recoveries + 1L
}
stopifnot(length(groups) == 10L, points == 30L)
cat("PASS", points, "combined NB2/GP points in", length(groups), "groups,",
    repeats, "repeated evaluations,", recoveries,
    "malformed-input recoveries; no fits or chains\n")
