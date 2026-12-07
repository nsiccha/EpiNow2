/* Test-only digamma for builds without R's Rmath: recurrence to x >= 10,
   then the asymptotic series; reflection for negative arguments. The package
   binds digamma to R's Rf_digamma instead (rk_rmath.c). */
#include <math.h>

double digamma(double x) {
  if (isnan(x) || x == -INFINITY) return NAN;
  if (x <= 0 && floor(x) == x) return NAN;
  if (x < 0) return digamma(1 - x) - 3.14159265358979323846 / tan(3.14159265358979323846 * x);
  double r = 0;
  while (x < 10) {
    r -= 1 / x;
    x += 1;
  }
  double f = 1 / (x * x);
  double t = f * (-1 / 12.0 + f * (1 / 120.0 + f * (-1 / 252.0 + f * (1 / 240.0 +
             f * (-1 / 132.0 + f * (691 / 32760.0 + f * (-1 / 12.0)))))));
  return r + log(x) - 0.5 / x + t;
}
