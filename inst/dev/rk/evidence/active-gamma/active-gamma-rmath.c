/* Runtime math symbol binding only: Enzyme emitted the digamma call. */
#include <Rmath.h>
#include <stdint.h>
#undef digamma
double digamma(double x) { return Rf_digamma(x); }
extern double gamma_density(void *, uint64_t);
extern void gamma_gradient(void *, uint64_t, void *);
void gamma_batch(int *n, double *x, double *value, double *gradient) {
    for (int i = 0; i < *n; ++i) {
        value[i] = gamma_density(x + i, 1);
        gamma_gradient(x + i, 1, gradient + i);
    }
}
