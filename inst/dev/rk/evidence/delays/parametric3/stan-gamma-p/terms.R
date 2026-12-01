# Stan's gradient of each Weibull term against central differences of the
# same term in R, on the unconstrained (log k, log s) scale, at shape 5.8,
# scale 7.2 (the failing configuration) for t = 1..13.
# Usage, from the repository root: Rscript DIR/terms.R DIR, with DIR this directory.
suppressMessages(library(rstan))
here <- commandArgs(TRUE)[1]
m <- stan_model(file.path(here, "terms.stan"))
f <- list(
  function(t, k, s) pweibull(t, k, s, log.p = TRUE),
  function(t, k, s) pgamma((t / s)^k, 1 + 1 / k, log.p = TRUE),
  function(t, k, s) lgamma(1 + 1 / k),
  function(t, k, s) pgamma(s, k, log.p = TRUE))
fd <- function(g, u, h = 1e-5) vapply(1:2, function(j) {
  up <- down <- u; up[j] <- up[j] + h; down[j] <- down[j] - h
  (g(exp(up)) - g(exp(down))) / (2 * h)
}, numeric(1))
k <- 5.8; s <- 7.2
for (which in 1:3) for (t in c(1, 4, 7, 10, 13)) {
  fit <- sampling(m, data = list(which = which, t = t), chains = 0, refresh = 0)
  u <- log(c(k, s))
  stan <- grad_log_prob(fit, u, adjust_transform = FALSE)
  num <- fd(function(p) f[[which]](t, p[1], p[2]), u)
  cat(sprintf("term %d t %2d: Stan %+.10e %+.10e  FD %+.10e %+.10e  diff %.2e %.2e\n",
    which, t, stan[1], stan[2], num[1], num[2], stan[1] - num[1], stan[2] - num[2]))
}
# gamma_p(a, x) directly at a = 1 + 1/k and x = (t/s)^k.
for (t in c(7, 10, 13)) {
  a <- 1 + 1 / k; x <- (t / s)^k
  fit <- sampling(m, data = list(which = 4L, t = 0), chains = 0, refresh = 0)
  u <- log(c(a, x))
  stan <- grad_log_prob(fit, u, adjust_transform = FALSE)
  num <- fd(function(p) f[[4]](0, p[1], p[2]), u)
  cat(sprintf("log gamma_p(a=%.4f, x=%.4f): Stan %+.10e %+.10e  FD %+.10e %+.10e  diff %.2e %.2e\n",
    a, x, stan[1], stan[2], num[1], num[2], stan[1] - num[1], stan[2] - num[2]))
}
cat("StanHeaders", as.character(packageVersion("StanHeaders")), "rstan", as.character(packageVersion("rstan")), "\n")
