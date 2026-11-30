/* Enzyme emits digamma; R supplies the standard runtime implementation. */
#include <Rmath.h>
#undef digamma
double digamma(double x) { return Rf_digamma(x); }
