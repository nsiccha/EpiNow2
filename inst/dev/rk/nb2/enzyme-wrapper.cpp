#include "primal.cpp"
extern "C" {
extern int enzyme_dup;
extern int enzyme_runtime_activity;
extern int enzyme_const;
void __enzyme_autodiff(void *, ...);

double epinow2_nb2_logdensity(
    const double *q, int64_t qn, const int64_t *cases, int64_t cn,
    const int64_t *times, int64_t tn, const double *pmf, int64_t gn,
    int64_t n_time, int64_t seed, double rt_mean, double rt_sd,
    double initial_sd, int64_t window, double tolerance, int64_t max_steps,
    double weight, int64_t family, double dispersion,
    const int64_t *breakpoints, int64_t breakpoint_length) {
    double result = 0;
    int status = epinow2_nb2(q, qn, cases, cn, times, tn, pmf, gn,
        n_time, seed, rt_mean, rt_sd, initial_sd, window, tolerance,
        max_steps, weight, 0, breakpoints, breakpoint_length, n_time,
        nullptr, 0, 0.1, false, 1, 1.5, false, 0, 0.0, 0.2,
        0.0, 0.5, true, 0.0, INFINITY, family, dispersion, false, &result);
    return status ? NAN : result;
}

void epinow2_nb2_gradient(
    const double *q, int64_t qn, const int64_t *cases, int64_t cn,
    const int64_t *times, int64_t tn, const double *pmf, int64_t gn,
    int64_t n_time, int64_t seed, double rt_mean, double rt_sd,
    double initial_sd, int64_t window, double tolerance, int64_t max_steps,
    double weight, int64_t family, double dispersion,
    const int64_t *breakpoints, int64_t breakpoint_length, double *dq) {
    for (int64_t i = 0; i < qn; ++i) dq[i] = 0;
    __enzyme_autodiff((void *)epinow2_nb2_logdensity, enzyme_runtime_activity,
        enzyme_dup, q, dq, enzyme_const, qn,
        enzyme_const, cases, enzyme_const, cn,
        enzyme_const, times, enzyme_const, tn,
        enzyme_const, pmf, enzyme_const, gn,
        enzyme_const, n_time, enzyme_const, seed,
        enzyme_const, rt_mean, enzyme_const, rt_sd, enzyme_const, initial_sd,
        enzyme_const, window, enzyme_const, tolerance, enzyme_const, max_steps,
        enzyme_const, weight, enzyme_const, family, enzyme_const, dispersion,
        enzyme_const, breakpoints, enzyme_const, breakpoint_length);
}
}
