# Stan's gradient of upstream's Weibull censored log CDF (piece 1) and of its
# two terms (pieces 2 and 3) at days 10 to 13, shape 5.8, scale 7.2, against
# central differences in R on the (log shape, log scale) scale.
# Usage, from the repository root: Rscript DIR/lcdf.R DIR, with DIR this directory.
suppressMessages(library(rstan))
here <- commandArgs(TRUE)[1]
m <- stan_model(file.path(here, "lcdf.stan"), isystem = "inst/stan")
k <- 5.8; s <- 7.2; u <- log(c(k, s))
G <- function(t, k, s) if (t <= 0) 0 else s * pgamma((t / s)^k, 1 + 1 / k) * gamma(1 + 1 / k)
Fstar <- function(d, k, s) d * pweibull(d, k, s) - (d - 1) * pweibull(d - 1, k, s) - (G(d, k, s) - G(d - 1, k, s))
f <- list(function(d, k, s) log(Fstar(d, k, s)),
  function(d, k, s) log(G(d, k, s)),
  function(d, k, s) log(d * pweibull(d, k, s)))
for (which in 1:3) for (d in 10:13) {
  fit <- sampling(m, data = list(which = which, d = d), chains = 0, refresh = 0)
  stan <- grad_log_prob(fit, u, adjust_transform = FALSE)
  num <- vapply(1:2, function(i) { h <- 1e-5; up <- down <- u; up[i] <- up[i] + h; down[i] <- down[i] - h
    (f[[which]](d, exp(up[1]), exp(up[2])) - f[[which]](d, exp(down[1]), exp(down[2]))) / (2 * h) }, numeric(1))
  cat(sprintf("piece %d d %2d: Stan %+.12e %+.12e  FD %+.12e %+.12e  diff %.1e %.1e\n",
    which, d, stan[1], stan[2], num[1], num[2], stan[1] - num[1], stan[2] - num[2]))
}
