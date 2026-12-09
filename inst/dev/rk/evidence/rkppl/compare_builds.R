# Whether build_libraries.sh's three builds of the same entries agree bit for
# bit: at every point of compiled_inputs.jl's groups, the density with its
# gradient and every trajectory, from the native, GCC and Clang libraries.
# The data entry runs once per group in each library, and its record joins
# that library's inputs.
# Usage: Rscript compare_builds.R CPP_DIR INPUTS.json PROGRAM TRAJECTORY...
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 3)
program <- args[[3]]
trajectories <- args[-(1:3)]
builds <- c("native", "gcc", "clang")
dlls <- lapply(builds, function(build) {
  # Distinct file names give the three libraries distinct DLL names.
  path <- file.path(tempdir(), paste0(build, ".so"))
  file.copy(file.path(args[[1]], paste0("library-", build), "epinow2.so"),
    path, overwrite = TRUE)
  dyn.load(path)
})
names(dlls) <- builds
number <- function(x) {
  if (is.logical(x)) return(x)
  if (is.list(x)) return(vapply(x, function(e) as.numeric(e), 0.0))
  as.numeric(x)
}
call_entry <- function(build, name, inputs) {
  .Call(paste0("rk_r_", name), inputs, PACKAGE = dlls[[build]][["name"]])
}
groups <- jsonlite::fromJSON(args[[2]], simplifyVector = FALSE)
points <- 0L
differing <- character()
for (group in groups) {
  data <- lapply(group$data, number)
  inputs <- lapply(builds, function(build) {
    c(data, call_entry(build, paste0(program, "_data"), data))
  })
  names(inputs) <- builds
  for (point in group$points) {
    results <- lapply(builds, function(build) {
      at <- inputs[[build]]
      at$unconstrained <- number(point$unconstrained)
      c(
        list(density = call_entry(build, paste0(program, "_lp_gradient"), at)),
        lapply(setNames(nm = trajectories), function(name) {
          call_entry(build, name, at)
        })
      )
    })
    points <- points + 1L
    for (k in 2:3) {
      if (!identical(results[[1]], results[[k]])) {
        differing <- c(differing, paste(group$name, point$point, builds[k]))
      }
    }
  }
}
cat(points, "points,", length(differing), "differ from the native build\n")
for (d in differing) cat("DIFFERS", d, "\n")
if (length(differing) == 0) cat("BUILDS_BIT_IDENTICAL\n")
