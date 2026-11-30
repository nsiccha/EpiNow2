#ifndef RK_CRAN_MODEL_API_H
#define RK_CRAN_MODEL_API_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* These definitions are supplied by generated source before R CMD build.
 * Inputs are read-only. Lengths and model settings remain runtime values.
 * The caller owns gradient and initializes all its entries to zero, allowing
 * an Enzyme-generated accumulation entry point.
 */
double smoke_log_density(const double *theta, int64_t theta_len,
                         const double *data, int64_t data_len);
void smoke_log_density_gradient(const double *theta, int64_t theta_len,
                                const double *data, int64_t data_len,
                                double *gradient);
#ifdef __cplusplus
}
#endif
#endif
