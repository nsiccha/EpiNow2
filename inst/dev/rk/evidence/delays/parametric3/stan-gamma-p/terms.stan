// One Weibull primarycensored term at a time, as upstream writes it, to read
// Stan's gradient: 1 weibull_lcdf(t | k, s), 2 log(gamma_p(1 + 1/k, (t/s)^k)),
// 3 lgamma(1 + 1/k), 4 gamma_p(a, x) with a = k and x = s directly.
data { int which; real t; }
parameters { real<lower=0> k; real<lower=0> s; }
model {
  if (which == 1) target += weibull_lcdf(t | k, s);
  if (which == 2) target += log(gamma_p(1 + inv(k), pow(t * inv(s), k)));
  if (which == 3) target += lgamma(1 + inv(k));
  if (which == 4) target += log(gamma_p(k, s));
}
