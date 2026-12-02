#include <stan/math/prim/fun/log_modified_bessel_first_kind.hpp>

// Diagnostic only: the installed StanHeaders implementation, unchanged.
extern "C" void stan_log_bessel(double* order, double* x, double* out) {
  *out = stan::math::log_modified_bessel_first_kind(*order, *x);
}
