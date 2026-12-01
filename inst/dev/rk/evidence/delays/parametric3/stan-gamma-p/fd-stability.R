# Central differences of log pmf[j] for the large-shape Weibull (shape 5.8,
# scale 7.2, 13 days) over four steps, from the closed form and from numerical
# integration of the CDF, to show the finite-difference reference is stable in
# the tail. Run from the EpiNow2 repository root.
source("inst/dev/rk/evidence/delays/reference.R")
u <- log(c(5.8, 7.2))
for (j in c(11L, 12L, 13L)) for (h in c(1e-3, 1e-4, 1e-5, 1e-6)) {
  g <- function(v) log(parametric_pmf(3L, exp(v[1]), exp(v[2]), 12L)[j])
  pi <- function(v) log(parametric_pmf_by_integration(3L, exp(v[1]), exp(v[2]), 12L)[j])
  d <- function(f) vapply(1:2, function(i) {
    up <- down <- u; up[i] <- up[i] + h; down[i] <- down[i] - h
    (f(up) - f(down)) / (2 * h)
  }, numeric(1))
  a <- d(g); b <- d(pi)
  cat(sprintf("day %2d h %.0e: closed form %+.8f %+.8f   integration %+.8f %+.8f\n",
    j - 1, h, a[1], a[2], b[1], b[2]))
}
