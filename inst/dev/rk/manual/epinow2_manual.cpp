// Exploratory manual transcription, NOT RK-generated source.
// EpiNow2 current-main reference 5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c.
// Derived from EpiForecasts EpiNow2 (MIT, copyright 2020 EpiForecasts).
// Newton R_to_r follows upstream's Apache-2.0 CDCgov/Rt-without-renewal attribution.
// No derivative is authored here: Enzyme generates the ordinary reverse gradient.
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

// Packed data: T, observed_T, seed_T, G, N, initial_window, max_newton,
// tolerance, rt_meanlog, rt_sdlog, initial_sd, obs_weight, then
// G forward generation PMF entries (entry 0 is zero), N case counts,
// N one-based observation times. All sizes/configuration are runtime values.
extern "C" double smoke_log_density(const double *q, int64_t nq,
                                     const double *data, int64_t nd) {
  if (nq != 2 || nd < 12) return NAN;
  const int64_t T = (int64_t)data[0], obsT = (int64_t)data[1];
  const int64_t seed = (int64_t)data[2], G = (int64_t)data[3];
  const int64_t N = (int64_t)data[4], window = (int64_t)data[5];
  const int64_t max_steps = (int64_t)data[6];
  if (T < 1 || seed < 1 || G < 2 || N < 0 || window < 1 ||
      obsT < 0 || obsT > T || max_steps < 1 || nd != 12 + G + 2*N ||
      data[7] <= 0 || data[9] <= 0 || data[10] <= 0) return NAN;
  const double *pmf = data + 12, *cases = pmf + G, *times = cases + N;
  if (pmf[0] != 0) return NAN;
  double norm = 0;
  for (int64_t k = 1; k < G; ++k) {
    if (pmf[k] < 0) return NAN;
    norm += pmf[k];
  }
  if (norm <= 0) return NAN;
  for (int64_t j = 0; j < N; ++j)
    if (cases[j] < 0 || times[j] < 1 || times[j] > obsT) return NAN;
  const double R = exp(q[0]);
  double mean_gt = 0;
  for (int64_t k = 1; k < G; ++k) mean_gt += k * pmf[k] / norm;
  double growth = fmax((R-1)/(R*mean_gt), -1.0);
  double step = data[7] + 1;
  for (int64_t i = 0; i < max_steps && fabs(step) > data[7]; ++i) {
    double s0 = 0, s1 = 0;
    for (int64_t k = 1; k < G; ++k) {
      const double weighted = pmf[k] / norm * exp(-growth*k);
      s0 += weighted;
      s1 += weighted*k;
    }
    step = (R*s0 - 1) / (-R*s1);
    growth -= step;
  }
  double *infections = (double*)malloc((size_t)(seed + T)*sizeof(double));
  if (!infections) return NAN;
  infections[0] = exp(q[1] - growth*seed);
  for (int64_t s = 1; s < seed; ++s)
    infections[s] = infections[s-1]*exp(growth);
  for (int64_t s = seed; s < seed+T; ++s) {
    double infectiousness = 0;
    // Increasing source-time order, as upstream's reversed-PMF convolution.
    const int64_t first = s-G+1 > 0 ? s-G+1 : 0;
    for (int64_t j = first; j < s; ++j)
      infectiousness += infections[j]*pmf[s-j]/norm;
    infections[s] = R*infectiousness;
  }
  const int64_t first_count = N < window ? N : window;
  double initial_sum = 0;
  for (int64_t j = 0; j < first_count; ++j) initial_sum += cases[j];
  const double initial_guess = first_count ? fmax(0, log(initial_sum/first_count)) : 0;
  const double zrt = (q[0]-data[8])/data[9];
  const double zseed = (q[1]-initial_guess)/data[10];
  double lp = -log(2*acos(-1.0)) - log(data[9]) - log(data[10])
              - 0.5*(zrt*zrt + zseed*zseed);
  for (int64_t j = 0; j < N; ++j) {
    const double report = infections[seed + (int64_t)times[j] - 1];
    // Selected branch preserves the Poisson convention at a zero count.
    const double term = cases[j] == 0 ? -report : cases[j]*log(report)-report-lgamma(cases[j]+1);
    lp += data[11]*term;
  }
  free(infections);
  return lp;
}

extern "C" {
extern int enzyme_dup;
extern int enzyme_const;
void __enzyme_autodiff(void*, ...);
void smoke_log_density_gradient(const double *q, int64_t nq,
                                const double *data, int64_t nd, double *dq) {
  for (int64_t i=0; i<nq; ++i) dq[i]=0;
  __enzyme_autodiff((void*)smoke_log_density,
                   enzyme_dup, q, dq, enzyme_const, nq,
                   enzyme_const, data, enzyme_const, nd);
}
}
