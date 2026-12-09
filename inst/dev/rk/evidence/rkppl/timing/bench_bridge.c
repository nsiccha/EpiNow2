/* Timing bridge for the package's compiled density (evidence/rkppl/timing).
 *
 * It includes the package's own generated R bindings (src/rk_bindings.c) for
 * their input reader, so the input record is built exactly as the package
 * builds it, once per batch. The batch then calls epinow2_lp_gradient in a C
 * loop, as an emitted sampler would. It links against the installed
 * package's shared library, and benchmark.R loads the package first, so the
 * entries resolve to that already-loaded copy: the timed code is the shipped
 * binary.
 *
 * Build: run_timing.sh (R CMD SHLIB, the package's src/ on the include path,
 * linked to the installed EpiNow2.so).
 */
#include "rk_bindings.c"
#include <dlfcn.h>
#include <time.h>

SEXP rk_bench_clock(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return Rf_ScalarReal(t.tv_sec + 1e-9 * t.tv_nsec);
}

/* The gradient buffer, allocated before any counted or timed loop. */
static double *rk_bench_gradient(const epinow2_lp_inputs *a, SEXP points) {
  if (TYPEOF(points) != REALSXP || Rf_nrows(points) != a->rk_unconstrained.length ||
      Rf_ncols(points) < 1)
    Rf_error("points must be a double matrix with one column per point");
  return (double *)R_alloc((size_t)Rf_nrows(points), sizeof(double));
}

/* COUNT gradients cycling over the columns of POINTS. The checksum is the
 * native Stan harness's: the sum over i of gradient_i[i mod rows]. */
static double rk_bench_loop(epinow2_lp_inputs *a, SEXP points, int64_t count,
                            double *gradient) {
  int64_t rows = Rf_nrows(points), cols = Rf_ncols(points);
  double value = 0, checksum = 0;
  for (int64_t i = 0; i < count; i++) {
    a->rk_unconstrained.data = REAL(points) + (i % cols) * rows;
    rk_r_status(epinow2_lp_gradient(a, &value, gradient), "epinow2_lp_gradient");
    checksum += gradient[i % rows];
  }
  return checksum;
}

SEXP rk_bench_batch(SEXP inputs, SEXP points, SEXP iterations) {
  int protections = 0;
  epinow2_lp_inputs a;
  memset(&a, 0, sizeof a);
  rk_r_epinow2_lp_read(inputs, &a, &protections);
  double *gradient = rk_bench_gradient(&a, points);
  double checksum = rk_bench_loop(&a, points, Rf_asInteger(iterations), gradient);
  UNPROTECT(protections);
  return Rf_ScalarReal(checksum);
}

/* Allocation calls per batch, between the begin/end hooks of an
 * LD_PRELOADed alloc_counter.so: eight counters, then the checksum. */
SEXP rk_bench_alloc(SEXP inputs, SEXP points, SEXP iterations) {
  void (*begin)(void) = (void (*)(void))dlsym(RTLD_DEFAULT, "alloc_counter_begin");
  void (*end)(long *) = (void (*)(long *))dlsym(RTLD_DEFAULT, "alloc_counter_end");
  if (!begin || !end) Rf_error("alloc_counter.so is not preloaded");
  int protections = 0;
  epinow2_lp_inputs a;
  memset(&a, 0, sizeof a);
  rk_r_epinow2_lp_read(inputs, &a, &protections);
  double *gradient = rk_bench_gradient(&a, points);
  long counts[8];
  begin();
  double checksum = rk_bench_loop(&a, points, Rf_asInteger(iterations), gradient);
  end(counts);
  SEXP out = PROTECT(Rf_allocVector(REALSXP, 9)); ++protections;
  for (int k = 0; k < 8; k++) REAL(out)[k] = (double)counts[k];
  REAL(out)[8] = checksum;
  UNPROTECT(protections);
  return out;
}

/* COUNT reads of the input record, as the package's R binding performs one
 * per call; each read's R_alloc buffers are released before the next. The
 * checksum is COUNT times the number of unconstrained coordinates. */
SEXP rk_bench_read(SEXP inputs, SEXP iterations) {
  int64_t count = Rf_asInteger(iterations);
  double checksum = 0;
  for (int64_t i = 0; i < count; i++) {
    const void *vmax = vmaxget();
    int protections = 0;
    epinow2_lp_inputs a;
    memset(&a, 0, sizeof a);
    rk_r_epinow2_lp_read(inputs, &a, &protections);
    checksum += (double)a.rk_unconstrained.length;
    UNPROTECT(protections);
    vmaxset(vmax);
  }
  return Rf_ScalarReal(checksum);
}

/* An R call that does no work: it takes the same input list and returns a
 * result shaped like the binding's, list(value, gradient = list(unconstrained))
 * with N zero coordinates. Its cost is the floor of any per-call binding. */
SEXP rk_bench_floor(SEXP inputs, SEXP n) {
  (void)inputs;
  SEXP unconstrained = PROTECT(Rf_allocVector(REALSXP, Rf_asInteger(n)));
  memset(REAL(unconstrained), 0, sizeof(double) * (size_t)Rf_asInteger(n));
  SEXP gradient = PROTECT(Rf_allocVector(VECSXP, 1));
  SET_VECTOR_ELT(gradient, 0, unconstrained);
  SEXP gradient_names = PROTECT(Rf_mkString("unconstrained"));
  Rf_setAttrib(gradient, R_NamesSymbol, gradient_names);
  SEXP out = PROTECT(Rf_allocVector(VECSXP, 2));
  SET_VECTOR_ELT(out, 0, Rf_ScalarReal(0));
  SET_VECTOR_ELT(out, 1, gradient);
  SEXP names = PROTECT(Rf_allocVector(STRSXP, 2));
  SET_STRING_ELT(names, 0, Rf_mkChar("value"));
  SET_STRING_ELT(names, 1, Rf_mkChar("gradient"));
  Rf_setAttrib(out, R_NamesSymbol, names);
  UNPROTECT(5);
  return out;
}
