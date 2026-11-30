#include <R.h>
#include <Rinternals.h>
#include <stdint.h>
#include <stdlib.h>
#include <dlfcn.h>
typedef double (*value_fn)(const double *,int64_t,const double *,int64_t);
typedef void (*gradient_fn)(const double *,int64_t,const double *,int64_t,double *);
typedef struct { void *library; value_fn value; gradient_fn gradient; } kernel;
static void close_kernel(SEXP x) { kernel *k=R_ExternalPtrAddr(x); if(k){dlclose(k->library); free(k); R_ClearExternalPtr(x);} }
SEXP bench_open(SEXP path) {
 kernel *k=calloc(1,sizeof(kernel)); if(!k)Rf_error("allocation failed"); k->library=dlopen(CHAR(STRING_ELT(path,0)),RTLD_NOW|RTLD_LOCAL);
 if(!k->library){free(k);Rf_error("dlopen: %s",dlerror());}
 k->value=(value_fn)dlsym(k->library,"smoke_log_density");
 k->gradient=(gradient_fn)dlsym(k->library,"smoke_log_density_gradient");
 if(!k->value||!k->gradient){dlclose(k->library);free(k);Rf_error("missing API");}
 SEXP p=PROTECT(R_MakeExternalPtr(k,R_NilValue,R_NilValue));R_RegisterCFinalizerEx(p,close_kernel,TRUE);UNPROTECT(1);return p;
}
SEXP bench_gradient(SEXP pointer, SEXP theta, SEXP data) {
 kernel *k=R_ExternalPtrAddr(pointer); if(!k||TYPEOF(theta)!=REALSXP||TYPEOF(data)!=REALSXP)Rf_error("bad inputs");
 SEXP out=PROTECT(Rf_allocVector(REALSXP,XLENGTH(theta)));
 for(R_xlen_t j=0;j<XLENGTH(theta);j++)REAL(out)[j]=0;
 k->gradient(REAL(theta),XLENGTH(theta),REAL(data),XLENGTH(data),REAL(out));
 UNPROTECT(1);return out;
}
SEXP bench_value(SEXP pointer, SEXP theta, SEXP data) {
 kernel *k=R_ExternalPtrAddr(pointer);return Rf_ScalarReal(k->value(REAL(theta),XLENGTH(theta),REAL(data),XLENGTH(data)));
}
SEXP bench_batch(SEXP pointer, SEXP points, SEXP data, SEXP iterations) {
 kernel *k=R_ExternalPtrAddr(pointer);const int n=Rf_asInteger(iterations);
 SEXP dims=Rf_getAttrib(points,R_DimSymbol);const int p=INTEGER(dims)[0],m=INTEGER(dims)[1];
 double *g=(double*)R_alloc(p,sizeof(double)),checksum=0;
 for(int i=0;i<n;i++){for(int j=0;j<p;j++)g[j]=0;k->gradient(REAL(points)+p*(i%m),p,REAL(data),XLENGTH(data),g);checksum+=g[i%p];}
 return Rf_ScalarReal(checksum);
}
