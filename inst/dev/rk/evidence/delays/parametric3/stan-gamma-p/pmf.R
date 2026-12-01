# Stan's gradient of log pmf[j] from upstream's discretised_pmf against
# central differences of the closed form in reference.R, on the (log a, log b)
# scale. Run from the EpiNow2 repository root.
# Usage, from the repository root: Rscript DIR/pmf.R DIR, with DIR this directory.
suppressMessages(library(rstan))
here <- commandArgs(TRUE)[1]
source("inst/dev/rk/evidence/delays/reference.R")
m <- stan_model(file.path(here, "pmf.stan"), isystem = "inst/stan")
check <- function(dist, a, b, max) {
  n <- max + 1L
  u <- log(c(a, b))
  for (j in seq_len(n)) {
    fit <- sampling(m, data = list(n = n, dist = dist, j = j), chains = 0, refresh = 0)
    stan <- grad_log_prob(fit, u, adjust_transform = FALSE)
    g <- function(v) log(parametric_pmf(dist, exp(v[1]), exp(v[2]), max)[j])
    num <- vapply(1:2, function(i) {
      h <- 1e-6; up <- down <- u; up[i] <- up[i] + h; down[i] <- down[i] - h
      (g(up) - g(down)) / (2 * h)
    }, numeric(1))
    cat(sprintf("dist %d (%.3g, %.3g) day %2d: pmf %.3e  Stan %+.8e %+.8e  FD %+.8e %+.8e  diff %.1e %.1e\n",
      dist, a, b, j - 1, parametric_pmf(dist, a, b, max)[j], stan[1], stan[2], num[1], num[2],
      stan[1] - num[1], stan[2] - num[2]))
  }
}
check(3L, 5.8, 7.2, 12L)
