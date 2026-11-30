library(rkgpeval)
source(system.file("test-data", "fixtures.R", package = "rkgpeval"))
bits <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) max(c(0, abs(x-y)/(1+abs(y))))
checks <- 0L
for (f in fixtures) {
    before <- bits(f)
    basis <- gp_basis(f$data[basis_names])
    stopifnot(length(basis) == length(f$basis), scaled(basis, f$basis) < 2e-14)
    basis_before <- bits(basis)
    original <- NULL
    for (mode in c("original", "full", "staged")) {
        result <- gp_evaluate(f$q, f$data, mode, basis)
        stopifnot(is.finite(result$value), all(is.finite(result$gradient)),
                  length(result$gradient) == length(f$q),
                  scaled(result$value, f$value) < 2e-12,
                  scaled(result$gradient, f$gradient) < 2e-11)
        if (is.null(original)) original <- result
        stopifnot(scaled(result$value, original$value) < 2e-12,
                  scaled(result$gradient, original$gradient) < 2e-11)
        for (repeat_id in 1:3) {
            stopifnot(identical(bits(gp_evaluate(f$q, f$data, mode, basis)), bits(result)),
                      identical(bits(f), before), identical(bits(basis), basis_before))
            checks <- checks + 1L
        }
        if (mode != "staged")
            stopifnot(identical(bits(gp_evaluate(f$q, f$data, mode,
                         basis = stop("unused basis promise forced"))), bits(result)))
    }
}
stopifnot(length(fixtures) == 22L)
cat("PASS", length(fixtures), "fixtures (original16 plus long6),", checks,
    "repeated evaluations; input/basis bytes preserved; no fits or chains\n")
