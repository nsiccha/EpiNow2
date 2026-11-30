/* Packed R inputs -> exact LLVM-CBE scalar/pointer ABI. No model or AD math.
 * Generated kernel provenance is recorded separately in inst/provenance.
 * Packed layout: T, observed_T, seed_T, G, N, initial_window, max_newton,
 * tolerance, rt_meanlog, rt_sdlog, initial_sd, obs_weight; then G PMF values,
 * N case counts and N one-based observation times, all represented as doubles;
 * then family (0=Poisson, 1=NB2) and fixed
 * reporting overdispersion. This is an internal evaluation-only probe ABI.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>
#include "model_api.h"

/* Declarations match the emitted C's erased pointers and integer types. */
extern double rk_epinow2_nb2_density_raw(
    void *, uint64_t, void *, uint64_t, void *, uint64_t, void *, uint64_t,
    uint64_t, uint64_t, double, double, double, uint64_t, double,
    uint64_t, double, uint64_t, double, void *, uint64_t);
extern void rk_epinow2_nb2_gradient_raw(
    void *, uint64_t, void *, uint64_t, void *, uint64_t, void *, uint64_t,
    uint64_t, uint64_t, double, double, double, uint64_t, double,
    uint64_t, double, uint64_t, double, void *, uint64_t, void *);

typedef struct {
    const double *q, *pmf;
    int64_t *storage;
    const int64_t *cases, *times, *breakpoints;
    int64_t T, observed_T, seed, G, N, window, max_steps, family;
    double tolerance, rt_meanlog, rt_sdlog, initial_sd, weight, dispersion;
} rk_inputs;

static int checked_nonnegative_integer(
    double value, int64_t minimum, int64_t *out) {
    /* (double)INT64_MAX rounds to 2^63, so a <=INT64_MAX double comparison
     * would admit an undefined float-to-int conversion. Use a strict bound. */
    if (!isfinite(value) || value < 0.0 || value >= 0x1p63 ||
        trunc(value) != value)
        return 0;
    const int64_t converted = (int64_t)value;
    if (converted < minimum) return 0;
    *out = converted;
    return 1;
}

static int prepare_inputs(const double *q, int64_t nq,
                          const double *data, int64_t nd, rk_inputs *in) {
    if (!q || nq != 2 || !data || nd < 14 ||
        (uint64_t)nd > (uint64_t)PTRDIFF_MAX / sizeof(double)) return 0;
    if (!isfinite(q[0]) || !isfinite(q[1])) return 0;
    if (!checked_nonnegative_integer(data[0], 1, &in->T) ||
        !checked_nonnegative_integer(data[1], 0, &in->observed_T) ||
        !checked_nonnegative_integer(data[2], 1, &in->seed) ||
        !checked_nonnegative_integer(data[3], 2, &in->G) ||
        !checked_nonnegative_integer(data[4], 0, &in->N) ||
        !checked_nonnegative_integer(data[5], 1, &in->window) ||
        !checked_nonnegative_integer(data[6], 1, &in->max_steps)) return 0;
    if (in->observed_T > in->T || in->T > INT64_MAX - in->seed ||
        (uint64_t)(in->T + in->seed) >
            (uint64_t)PTRDIFF_MAX / sizeof(double)) return 0;
    /* Subtraction checks precede products and pointer arithmetic. */
    const int64_t payload = nd - 14;
    const size_t max_entries = (size_t)PTRDIFF_MAX / sizeof(int64_t);
    if (in->G > payload || in->N > (payload - in->G) / 2 ||
        payload - in->G != 2 * in->N ||
        (uint64_t)in->T > max_entries ||
        (uint64_t)in->N > (max_entries - (size_t)in->T) / 2) return 0;
    for (int i = 7; i < 12; ++i) if (!isfinite(data[i])) return 0;
    if (data[7] <= 0.0 || data[9] <= 0.0 || data[10] <= 0.0) return 0;
    if (data[11] < 0.0 ||
        !checked_nonnegative_integer(data[nd - 2], 0, &in->family) ||
        in->family > 1 || !isfinite(data[nd - 1]) || data[nd - 1] <= 0.0)
        return 0;
    in->dispersion = data[nd - 1];
    if (in->family == 1) {
        const double phi = 1.0 / (in->dispersion * in->dispersion);
        if (!isfinite(phi) || phi <= 0.0) return 0;
    }
    in->q = q;
    in->pmf = data + 12;
    if (in->pmf[0] != 0.0) return 0;
    double pmf_mass = 0.0;
    for (int64_t k = 1; k < in->G; ++k) {
        if (!isfinite(in->pmf[k]) || in->pmf[k] < 0.0) return 0;
        pmf_mass += in->pmf[k];
    }
    if (!isfinite(pmf_mass) || pmf_mass <= 0.0) return 0;
    const double *counts = in->pmf + in->G;
    const double *times = counts + in->N;
    for (int64_t i = 0; i < in->N; ++i) {
        int64_t count, time;
        if (!checked_nonnegative_integer(counts[i], 0, &count) ||
            !checked_nonnegative_integer(times[i], 1, &time) ||
            time > in->observed_T) return 0;
    }
    const size_t entries = (size_t)in->N * 2 + (size_t)in->T;
    in->storage = malloc(entries * sizeof(int64_t));
    if (!in->storage) return 0;
    int64_t *count_storage = in->storage;
    int64_t *time_storage = in->storage + in->N;
    int64_t *breakpoints = in->storage + 2 * in->N;
    for (int64_t i = 0; i < in->N; ++i) {
        count_storage[i] = (int64_t)counts[i];
        time_storage[i] = (int64_t)times[i];
    }
    /* A single level configures the shared graph without breakpoints. */
    for (int64_t i = 0; i < in->T; ++i) breakpoints[i] = 1;
    in->cases = count_storage;
    in->times = time_storage;
    in->breakpoints = breakpoints;
    in->tolerance = data[7];
    in->rt_meanlog = data[8];
    in->rt_sdlog = data[9];
    in->initial_sd = data[10];
    in->weight = data[11];
    return 1;
}

#define RK_INPUT_ARGUMENTS(in) \
    (void *)(in).q, (uint64_t)2, \
    (void *)(in).cases, (uint64_t)(in).N, \
    (void *)(in).times, (uint64_t)(in).N, \
    (void *)(in).pmf, (uint64_t)(in).G, \
    (uint64_t)(in).T, (uint64_t)(in).seed, \
    (in).rt_meanlog, (in).rt_sdlog, (in).initial_sd, \
    (uint64_t)(in).window, (in).tolerance, \
    (uint64_t)(in).max_steps, (in).weight, \
    (uint64_t)(in).family, (in).dispersion, \
    (void *)(in).breakpoints, (uint64_t)(in).T

double smoke_log_density(const double *q, int64_t nq,
                         const double *data, int64_t nd) {
    rk_inputs in;
    if (!prepare_inputs(q, nq, data, nd, &in)) return NAN;
    const double result = rk_epinow2_nb2_density_raw(RK_INPUT_ARGUMENTS(in));
    free(in.storage);
    return result;
}

void smoke_log_density_gradient(const double *q, int64_t nq,
                                const double *data, int64_t nd,
                                double *gradient) {
    if (!gradient) return;
    if (nq == 2) gradient[0] = gradient[1] = NAN;
    rk_inputs in;
    if (!prepare_inputs(q, nq, data, nd, &in)) return;
    gradient[0] = gradient[1] = 0.0;
    rk_epinow2_nb2_gradient_raw(RK_INPUT_ARGUMENTS(in), (void *)gradient);
    free(in.storage);
}
#undef RK_INPUT_ARGUMENTS
