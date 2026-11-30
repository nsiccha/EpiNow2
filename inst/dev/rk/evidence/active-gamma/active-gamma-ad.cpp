#include "active-gamma.cpp"
extern "C" {
extern int enzyme_dup, enzyme_const, enzyme_runtime_activity;
void __enzyme_autodiff(void*, ...);
double gamma_density(const double* q, int64_t n) {
    double result = 0;
    return gamma_core(q, n, &result) ? NAN : result;
}
void gamma_gradient(const double* q, int64_t n, double* dq) {
    for (int64_t i=0; i<n; ++i) dq[i] = 0;
    __enzyme_autodiff((void*)gamma_density, enzyme_runtime_activity,
        enzyme_dup, q, dq, enzyme_const, n);
}
}
