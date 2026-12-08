# The accepted library's exact results at the developer points, the record
# check_installed.R holds the installed package to. LIBRARY is the R .Call
# library evidence/rkppl/build_library.sh builds from the exported portable C
# (its SHA-256 is in evidence/rkppl/compiled/SHA256SUMS).
# Usage, from the worktree root:
#   Rscript developer_bits.R LIBRARY COMPILED_INPUTS.json OUTPUT.json
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 3L)
source("inst/dev/rk/package/developer_points.R")
dll <- dyn.load(normalizePath(args[[1]]))
call_entry <- function(name, inputs) {
  .Call(paste0("rk_r_", name), inputs, PACKAGE = dll[["name"]])
}
groups <- jsonlite::fromJSON(args[[2]], simplifyVector = FALSE)
results <- developer_results(call_entry, groups)
jsonlite::write_json(
  list(
    library_sha256 = unname(tools::sha256sum(normalizePath(args[[1]]))),
    groups = results
  ),
  args[[3]],
  auto_unbox = TRUE, pretty = TRUE
)
cat(
  "DEVELOPER_BITS", length(results), "groups",
  sum(lengths(lapply(results, `[[`, "points"))), "points\n"
)
