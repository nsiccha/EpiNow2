# Convert the same reference points to a standalone C test fixture.
source("inst/dev/rk/nb2/reference.R")
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 1L)
reference <- jsonlite::read_json(file.path(args[[1]], "reference.json"))
number <- function(x) {
  stopifnot(all(is.finite(x)))
  paste(sprintf("%.17g", x), collapse = ", ")
}
arrays <- entries <- character()
index <- 0L
for (group in reference$groups) {
  data <- lapply(group$data, function(x) {
    if (is.list(x)) unlist(x, use.names = FALSE) else x
  })
  packed <- nb2_pack(data)
  for (point in group$points) {
    index <- index + 1L
    name <- paste0("data_", index)
    arrays <- c(arrays, paste0(
      "static const double ", name, "[] = {", number(packed), "};"
    ))
    entries <- c(entries, paste0(
      "{{", number(unlist(point$q)), "}, ", name, ", ",
      length(packed), ", ", number(point$expected$log_density), ", {",
      number(unlist(point$finite_difference_gradient)), "}}"
    ))
  }
}
writeLines(c(
  "/* Generated from reference.json; no model or derivative formula. */",
  arrays, "static const fixture fixtures[] = {",
  paste0(entries, ","), "};"
), file.path(args[[1]], "sanitizer-fixtures.h"))
cat("Prepared", index, "standalone reference points\n")
