#include <stdint.h>
/* Exact CBE signatures. Typed API keeps pointer constness and signed lengths. */
extern double rk_epinow2_density_raw(void *, uint64_t, void *, uint64_t);
extern void rk_epinow2_gradient_raw(void *, uint64_t, void *, uint64_t, void *);
double smoke_log_density(const double *theta, int64_t ntheta,
                         const double *data, int64_t ndata) {
    return rk_epinow2_density_raw((void *)theta, (uint64_t)ntheta,
                                 (void *)data, (uint64_t)ndata);
}
void smoke_log_density_gradient(const double *theta, int64_t ntheta,
                                const double *data, int64_t ndata,
                                double *gradient) {
    rk_epinow2_gradient_raw((void *)theta, (uint64_t)ntheta,
                            (void *)data, (uint64_t)ndata, (void *)gradient);
}
