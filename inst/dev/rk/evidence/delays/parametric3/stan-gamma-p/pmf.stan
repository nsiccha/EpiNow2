// Upstream's discretised_pmf (EpiNow2 inst/stan/functions), one entry at a
// time: target is log pmf[j] for data j, to read Stan's gradient per entry.
functions {
#include functions/primarycensored.stan
#include functions/pmfs.stan
}
data { int n; int dist; int j; }
parameters { real<lower=0> a; real<lower=0> b; }
model { target += log(discretised_pmf([a, b]', n, dist, 0)[j]); }
