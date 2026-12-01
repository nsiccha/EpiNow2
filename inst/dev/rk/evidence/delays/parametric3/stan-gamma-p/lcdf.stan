// Upstream primarycensored pieces for the Weibull, one target at a time:
// 1 the censored log CDF at day d (from the terms at d and d - 1),
// 2 term 2 (log scale + log_weibull_g) at t = d,
// 3 term 1 (log t + weibull_lcdf) at t = d.
functions {
#include functions/primarycensored.stan
}
data { int which; real d; }
parameters { real<lower=0> a; real<lower=0> b; }
model {
  array[2] real p = {a, b};
  vector[2] terms = primarycensored_weibull_uniform_terms(d, p);
  if (which == 1) target += primarycensored_weibull_uniform_lcdf(d | d - 1, p, 1.0);
  if (which == 2) target += terms[2];
  if (which == 3) target += terms[1];
}
