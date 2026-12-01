# Stan's gradient of log pmf[j] from upstream's discretised_pmf, with the
# vendored primarycensored functions and with primarycensored's fix applied
# (epinowcast/primarycensored#365: log_weibull_g uses gamma_lcdf(x | a, 1) in
# place of log(gamma_p(a, x))), against fourth-order central differences of
# the closed form in reference.R on the (log shape, log scale) scale. The two
# configurations are the ones the acceptance marks as Stan-gradient exceptions.
# Then log P(a, x) alone, written both ways, where x / a > 10.
# Usage, from the repository root: Rscript DIR/upstream-fix.R DIR, with DIR
# this directory.
suppressMessages(library(rstan))
here <- commandArgs(TRUE)[1]
source("inst/dev/rk/evidence/delays/reference.R")
fixed <- file.path(tempfile("primarycensored-fix"), "functions")
dir.create(fixed, recursive = TRUE)
functions <- list.files("inst/stan/functions", full.names = TRUE)
stopifnot(file.copy(functions, fixed))
vendored <- readLines(file.path(fixed, "primarycensored.stan"))
old <- "  return log(gamma_p(a, x)) + lgamma(a);"
stopifnot(sum(vendored == old) == 1L)
vendored[vendored == old] <- "  return gamma_lcdf(x | a, 1) + lgamma(a);"
writeLines(vendored, file.path(fixed, "primarycensored.stan"))
fd4 <- function(g, u, h) vapply(seq_along(u), function(i) {
  e <- replace(numeric(length(u)), i, h)
  (-g(u + 2 * e) + 8 * g(u + e) - 8 * g(u - e) + g(u - 2 * e)) / (12 * h)
}, numeric(1))
grad <- function(model, data, u) {
  fit <- suppressMessages(sampling(model, data = data, chains = 0, refresh = 0))
  grad_log_prob(fit, u, adjust_transform = FALSE)
}
models <- list(
  vendored = stan_model(file.path(here, "pmf.stan"), isystem = "inst/stan"),
  fixed = stan_model(file.path(here, "pmf.stan"), isystem = dirname(fixed)))
for (cfg in list(c(5.8, 7.2, 12), c(2.2, 1.4, 4))) {
  max <- as.integer(cfg[3]); n <- max + 1L
  u <- log(cfg[1:2])
  for (j in seq_len(n)) {
    pmf <- function(v) parametric_pmf(3L, exp(v[1]), exp(v[2]), max)[j]
    num <- fd4(function(v) log(pmf(v)), u, 1e-4)
    for (name in names(models)) {
      stan <- grad(models[[name]], list(n = n, dist = 3L, j = j), u)
      cat(sprintf(paste("weibull(%.1f, %.1f) max %2d day %2d %-8s pmf %.3e ",
        "Stan %+.8e %+.8e  FD %+.8e %+.8e  diff %.1e %.1e\n"),
        cfg[1], cfg[2], max, j - 1, name, pmf(u), stan[1], stan[2],
        num[1], num[2], stan[1] - num[1], stan[2] - num[2]))
    }
  }
}
log_p <- stan_model(file.path(here, "log-p.stan"))
points <- list(c(1 + 1 / 5.8, (12 / 7.2)^5.8), c(1 + 1 / 2.2, (5 / 1.4)^2.2),
  c(1, 10.5), c(1.2, 12.5))
for (p in points) {
  u <- log(p)
  num <- fd4(function(v) pgamma(exp(v[2]), exp(v[1]), log.p = TRUE), u, 1e-3)
  for (which in 1:2) {
    stan <- grad(log_p, list(which = which), u)
    cat(sprintf(paste("log P(a=%.4f, x=%.4f) x/a %4.1f %-12s",
      "Stan %+.10e %+.10e  FD %+.10e %+.10e\n"),
      p[1], p[2], p[2] / p[1], c("log(gamma_p)", "gamma_lcdf")[which],
      stan[1], stan[2], num[1], num[2]))
  }
}
cat("StanHeaders", as.character(packageVersion("StanHeaders")),
  "rstan", as.character(packageVersion("rstan")), "\n")
