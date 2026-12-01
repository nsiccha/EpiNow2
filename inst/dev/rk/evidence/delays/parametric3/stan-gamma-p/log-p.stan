// log P(a, x) written two ways, to read Stan's gradient of each:
// 1 log(gamma_p(a, x)), 2 gamma_lcdf(x | a, 1).
data { int which; }
parameters { real<lower=0> a; real<lower=0> x; }
model {
  if (which == 1) target += log(gamma_p(a, x));
  if (which == 2) target += gamma_lcdf(x | a, 1);
}
