/* Timing bridge only: binds data once and calls the existing GP C ABI.
   No numerical model, derivative, or Stan compilation is implemented here. */
#include <R.h>
#include <Rinternals.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dlfcn.h>
#include <stdio.h>
#include <time.h>
typedef double (*value_fn)(const double*,int64_t,const int64_t*,int64_t,const int64_t*,int64_t,const double*,int64_t,int64_t,int64_t,double,double,double,int64_t,double,int64_t,double,int64_t,const int64_t*,int64_t,int64_t,const double*,int64_t,double,bool,int64_t,double,bool,int64_t,double,double,double,double,bool,double,double,int64_t,double,bool);
typedef void (*gradient_fn)(const double*,int64_t,const int64_t*,int64_t,const int64_t*,int64_t,const double*,int64_t,int64_t,int64_t,double,double,double,int64_t,double,int64_t,double,int64_t,const int64_t*,int64_t,int64_t,const double*,int64_t,double,bool,int64_t,double,bool,int64_t,double,double,double,double,bool,double,double,int64_t,double,bool,double*);
typedef double (*cached_value_fn)(const double*,int64_t,const int64_t*,int64_t,const int64_t*,int64_t,const double*,int64_t,int64_t,int64_t,double,double,double,int64_t,double,int64_t,double,int64_t,const int64_t*,int64_t,int64_t,const double*,int64_t,double,bool,int64_t,double,bool,int64_t,double,double,double,double,bool,double,double,int64_t,double,bool,const double*,int64_t);
typedef void (*cached_gradient_fn)(const double*,int64_t,const int64_t*,int64_t,const int64_t*,int64_t,const double*,int64_t,int64_t,int64_t,double,double,double,int64_t,double,int64_t,double,int64_t,const int64_t*,int64_t,int64_t,const double*,int64_t,double,bool,int64_t,double,bool,int64_t,double,double,double,double,bool,double,double,int64_t,double,bool,const double*,int64_t,double*);
typedef int (*basis_fn)(bool,int64_t,double,int64_t,int64_t,bool,bool,int64_t,double*,int64_t,int64_t*);
typedef struct {void* library; value_fn value; gradient_fn gradient;
int mode; cached_value_fn cached_value; cached_gradient_fn cached_gradient; basis_fn basis; double *gp_basis; int64_t gp_basis_size;
int64_t *cases; int64_t cases_size;
int64_t *case_times; int64_t case_times_size;
double *generation_pmf; int64_t generation_pmf_size;
int64_t n_time;
int64_t seeding_time;
double rt_meanlog;
double rt_sdlog;
double initial_sd;
int64_t initial_window;
double growth_tolerance;
int64_t growth_max_steps;
double obs_weight;
int64_t bp_n;
int64_t *breakpoints; int64_t breakpoints_size;
int64_t n_centre;
double *reporting_pmf; int64_t reporting_pmf_size;
double bp_prior_sd;
bool gp_on;
int64_t gp_M;
double gp_L;
bool gp_future_fixed;
int64_t gp_fixed_from;
double alpha_prior_mean;
double alpha_prior_sd;
double rho_prior_meanlog;
double rho_prior_sdlog;
bool gp_stationary;
double rho_lower;
double rho_upper;
int64_t observation_family;
double reporting_overdispersion;
bool gp_squared_exponential;
} gp_kernel;
static SEXP get(SEXP data,const char* name) {
 SEXP names=Rf_getAttrib(data,R_NamesSymbol);
 for(R_xlen_t i=0;i<XLENGTH(data);++i) if(strcmp(CHAR(STRING_ELT(names,i)),name)==0)return VECTOR_ELT(data,i);
 Rf_error("missing data field: %s",name); return R_NilValue;
}
static int64_t integer_scalar(SEXP x) {double v=Rf_asReal(x);if(!R_FINITE(v)||v!=trunc(v)||v< -0x1p63||v>=0x1p63)Rf_error("invalid fixture integer");return (int64_t)v;}
static bool boolean_scalar(SEXP x) {int v=Rf_asLogical(x);if(v==NA_LOGICAL)Rf_error("missing Boolean input");return v!=0;}
static gp_kernel* checked(SEXP p) {gp_kernel*k=R_ExternalPtrAddr(p);if(!k||!k->gradient||!k->value)Rf_error("closed GP handle");return k;}
static void close_gp(SEXP p) {gp_kernel*k=R_ExternalPtrAddr(p);if(k){
free(k->cases);free(k->case_times);free(k->breakpoints);free(k->gp_basis);if(k->library)dlclose(k->library);free(k);R_ClearExternalPtr(p);}}
static double* make_basis(gp_kernel*k,int64_t*size) {
 int status=k->basis(k->gp_on,k->gp_M,k->gp_L,k->n_time,k->n_centre,k->gp_stationary,k->gp_future_fixed,k->gp_fixed_from,NULL,0,size);
 if(status||*size<0)Rf_error("basis size query failed: %d",status);
 double*out=calloc((size_t)(*size ? *size : 1),sizeof(double));if(!out)Rf_error("basis allocation failed");
 status=k->basis(k->gp_on,k->gp_M,k->gp_L,k->n_time,k->n_centre,k->gp_stationary,k->gp_future_fixed,k->gp_fixed_from,out,*size,size);
 if(status){free(out);Rf_error("basis fill failed: %d",status);}return out;
}
SEXP gp_bench_open(SEXP path,SEXP data,SEXP mode) {
 if(TYPEOF(path)!=STRSXP||XLENGTH(path)!=1||TYPEOF(data)!=VECSXP)Rf_error("bad open inputs");
 gp_kernel*k=calloc(1,sizeof(gp_kernel));if(!k)Rf_error("allocation failed");
 SEXP result=PROTECT(R_MakeExternalPtr(k,R_NilValue,data));R_RegisterCFinalizerEx(result,close_gp,TRUE);
 k->library=dlopen(CHAR(STRING_ELT(path,0)),RTLD_NOW|RTLD_LOCAL);if(!k->library)Rf_error("dlopen: %s",dlerror());
 k->mode=Rf_asInteger(mode);if(k->mode<0||k->mode>2)Rf_error("invalid mode");
 k->value=(value_fn)dlsym(k->library,k->mode==0 ? "gp_original_value" : "gp_full_value");
 k->gradient=(gradient_fn)dlsym(k->library,k->mode==0 ? "gp_original_gradient" : "gp_full_gradient");
 k->cached_value=(cached_value_fn)dlsym(k->library,"gp_staged_value");
 k->cached_gradient=(cached_gradient_fn)dlsym(k->library,"gp_staged_gradient");
 k->basis=(basis_fn)dlsym(k->library,"gp_basis");
 if(!k->cached_value||!k->cached_gradient||!k->basis)Rf_error("staged C ABI symbol missing");
 if(!k->value||!k->gradient)Rf_error("GP C ABI symbol missing");
 SEXP v;
v=get(data,"cases"); if(TYPEOF(v)!=INTSXP) Rf_error("cases: wrong vector type");
k->cases_size=(int64_t)XLENGTH(v);
k->cases=calloc((size_t)(k->cases_size ? k->cases_size : 1),sizeof(int64_t)); if(!k->cases) Rf_error("allocation failed");
for(int64_t j=0;j<k->cases_size;++j) { if(INTEGER(v)[j]==NA_INTEGER) Rf_error("missing integer input"); k->cases[j]=INTEGER(v)[j]; }
v=get(data,"case_times"); if(TYPEOF(v)!=INTSXP) Rf_error("case_times: wrong vector type");
k->case_times_size=(int64_t)XLENGTH(v);
k->case_times=calloc((size_t)(k->case_times_size ? k->case_times_size : 1),sizeof(int64_t)); if(!k->case_times) Rf_error("allocation failed");
for(int64_t j=0;j<k->case_times_size;++j) { if(INTEGER(v)[j]==NA_INTEGER) Rf_error("missing integer input"); k->case_times[j]=INTEGER(v)[j]; }
v=get(data,"generation_pmf"); if(TYPEOF(v)!=REALSXP) Rf_error("generation_pmf: wrong vector type");
k->generation_pmf_size=(int64_t)XLENGTH(v);
k->generation_pmf=REAL(v);
k->n_time=integer_scalar(get(data,"n_time"));
k->seeding_time=integer_scalar(get(data,"seeding_time"));
k->rt_meanlog=Rf_asReal(get(data,"rt_meanlog"));
k->rt_sdlog=Rf_asReal(get(data,"rt_sdlog"));
k->initial_sd=Rf_asReal(get(data,"initial_sd"));
k->initial_window=integer_scalar(get(data,"initial_window"));
k->growth_tolerance=Rf_asReal(get(data,"growth_tolerance"));
k->growth_max_steps=integer_scalar(get(data,"growth_max_steps"));
k->obs_weight=Rf_asReal(get(data,"obs_weight"));
k->bp_n=integer_scalar(get(data,"bp_n"));
v=get(data,"breakpoints"); if(TYPEOF(v)!=INTSXP) Rf_error("breakpoints: wrong vector type");
k->breakpoints_size=(int64_t)XLENGTH(v);
k->breakpoints=calloc((size_t)(k->breakpoints_size ? k->breakpoints_size : 1),sizeof(int64_t)); if(!k->breakpoints) Rf_error("allocation failed");
for(int64_t j=0;j<k->breakpoints_size;++j) { if(INTEGER(v)[j]==NA_INTEGER) Rf_error("missing integer input"); k->breakpoints[j]=INTEGER(v)[j]; }
k->n_centre=integer_scalar(get(data,"n_centre"));
v=get(data,"reporting_pmf"); if(TYPEOF(v)!=REALSXP) Rf_error("reporting_pmf: wrong vector type");
k->reporting_pmf_size=(int64_t)XLENGTH(v);
k->reporting_pmf=REAL(v);
k->bp_prior_sd=Rf_asReal(get(data,"bp_prior_sd"));
k->gp_on=boolean_scalar(get(data,"gp_on"));
k->gp_M=integer_scalar(get(data,"gp_M"));
k->gp_L=Rf_asReal(get(data,"gp_L"));
k->gp_future_fixed=boolean_scalar(get(data,"gp_future_fixed"));
k->gp_fixed_from=integer_scalar(get(data,"gp_fixed_from"));
k->alpha_prior_mean=Rf_asReal(get(data,"alpha_prior_mean"));
k->alpha_prior_sd=Rf_asReal(get(data,"alpha_prior_sd"));
k->rho_prior_meanlog=Rf_asReal(get(data,"rho_prior_meanlog"));
k->rho_prior_sdlog=Rf_asReal(get(data,"rho_prior_sdlog"));
k->gp_stationary=boolean_scalar(get(data,"gp_stationary"));
k->rho_lower=Rf_asReal(get(data,"rho_lower"));
k->rho_upper=Rf_asReal(get(data,"rho_upper"));
k->observation_family=integer_scalar(get(data,"observation_family"));
k->reporting_overdispersion=Rf_asReal(get(data,"reporting_overdispersion"));
k->gp_squared_exponential=boolean_scalar(get(data,"gp_squared_exponential"));
if(k->mode==2)k->gp_basis=make_basis(k,&k->gp_basis_size);
UNPROTECT(1);return result;
}
static void invoke_gradient(gp_kernel*k,const double*q,int64_t nq,double*dq) {
 if(k->mode==2)k->cached_gradient(q,nq,k->cases,k->cases_size,k->case_times,k->case_times_size,k->generation_pmf,k->generation_pmf_size,k->n_time,k->seeding_time,k->rt_meanlog,k->rt_sdlog,k->initial_sd,k->initial_window,k->growth_tolerance,k->growth_max_steps,k->obs_weight,k->bp_n,k->breakpoints,k->breakpoints_size,k->n_centre,k->reporting_pmf,k->reporting_pmf_size,k->bp_prior_sd,k->gp_on,k->gp_M,k->gp_L,k->gp_future_fixed,k->gp_fixed_from,k->alpha_prior_mean,k->alpha_prior_sd,k->rho_prior_meanlog,k->rho_prior_sdlog,k->gp_stationary,k->rho_lower,k->rho_upper,k->observation_family,k->reporting_overdispersion,k->gp_squared_exponential,k->gp_basis,k->gp_basis_size,dq);
 else k->gradient(q,nq,k->cases,k->cases_size,k->case_times,k->case_times_size,k->generation_pmf,k->generation_pmf_size,k->n_time,k->seeding_time,k->rt_meanlog,k->rt_sdlog,k->initial_sd,k->initial_window,k->growth_tolerance,k->growth_max_steps,k->obs_weight,k->bp_n,k->breakpoints,k->breakpoints_size,k->n_centre,k->reporting_pmf,k->reporting_pmf_size,k->bp_prior_sd,k->gp_on,k->gp_M,k->gp_L,k->gp_future_fixed,k->gp_fixed_from,k->alpha_prior_mean,k->alpha_prior_sd,k->rho_prior_meanlog,k->rho_prior_sdlog,k->gp_stationary,k->rho_lower,k->rho_upper,k->observation_family,k->reporting_overdispersion,k->gp_squared_exponential,dq);
}
static double invoke_value(gp_kernel*k,const double*q,int64_t nq) {
 if(k->mode==2)return k->cached_value(q,nq,k->cases,k->cases_size,k->case_times,k->case_times_size,k->generation_pmf,k->generation_pmf_size,k->n_time,k->seeding_time,k->rt_meanlog,k->rt_sdlog,k->initial_sd,k->initial_window,k->growth_tolerance,k->growth_max_steps,k->obs_weight,k->bp_n,k->breakpoints,k->breakpoints_size,k->n_centre,k->reporting_pmf,k->reporting_pmf_size,k->bp_prior_sd,k->gp_on,k->gp_M,k->gp_L,k->gp_future_fixed,k->gp_fixed_from,k->alpha_prior_mean,k->alpha_prior_sd,k->rho_prior_meanlog,k->rho_prior_sdlog,k->gp_stationary,k->rho_lower,k->rho_upper,k->observation_family,k->reporting_overdispersion,k->gp_squared_exponential,k->gp_basis,k->gp_basis_size);
 return k->value(q,nq,k->cases,k->cases_size,k->case_times,k->case_times_size,k->generation_pmf,k->generation_pmf_size,k->n_time,k->seeding_time,k->rt_meanlog,k->rt_sdlog,k->initial_sd,k->initial_window,k->growth_tolerance,k->growth_max_steps,k->obs_weight,k->bp_n,k->breakpoints,k->breakpoints_size,k->n_centre,k->reporting_pmf,k->reporting_pmf_size,k->bp_prior_sd,k->gp_on,k->gp_M,k->gp_L,k->gp_future_fixed,k->gp_fixed_from,k->alpha_prior_mean,k->alpha_prior_sd,k->rho_prior_meanlog,k->rho_prior_sdlog,k->gp_stationary,k->rho_lower,k->rho_upper,k->observation_family,k->reporting_overdispersion,k->gp_squared_exponential);
}
SEXP gp_bench_gradient(SEXP pointer,SEXP theta) {
 gp_kernel*k=checked(pointer);if(TYPEOF(theta)!=REALSXP)Rf_error("theta must be double");
 const double*q=REAL(theta);int64_t nq=(int64_t)XLENGTH(theta);
 SEXP out=PROTECT(Rf_allocVector(REALSXP,XLENGTH(theta)));
 invoke_gradient(k,q,nq,REAL(out));UNPROTECT(1);return out;
}
SEXP gp_bench_value(SEXP pointer,SEXP theta) {
 gp_kernel*k=checked(pointer);if(TYPEOF(theta)!=REALSXP)Rf_error("theta must be double");
 const double*q=REAL(theta);int64_t nq=(int64_t)XLENGTH(theta);
 return Rf_ScalarReal(invoke_value(k,q,nq));
}
SEXP gp_bench_batch(SEXP pointer,SEXP points,SEXP iterations) {
 gp_kernel*k=checked(pointer);SEXP dims=Rf_getAttrib(points,R_DimSymbol);
 if(TYPEOF(points)!=REALSXP||TYPEOF(dims)!=INTSXP||XLENGTH(dims)!=2)Rf_error("points must be a double matrix");
 int64_t nq=INTEGER(dims)[0],columns=INTEGER(dims)[1];int count=Rf_asInteger(iterations);
 if(nq<=0||columns<=0||count<1)Rf_error("invalid batch dimensions");
 double*gradient=(double*)R_alloc((size_t)nq,sizeof(double));double checksum=0;
 for(int i=0;i<count;++i){const double*q=REAL(points)+nq*(i%columns);
 invoke_gradient(k,q,nq,gradient);checksum+=gradient[i%nq];}
 return Rf_ScalarReal(checksum);
}
SEXP gp_bench_snapshot(SEXP pointer) {
 gp_kernel*k=checked(pointer);R_xlen_t total=0;
total+=(R_xlen_t)k->cases_size*sizeof(int64_t);
total+=(R_xlen_t)k->case_times_size*sizeof(int64_t);
total+=(R_xlen_t)k->generation_pmf_size*sizeof(double);
total+=(R_xlen_t)k->breakpoints_size*sizeof(int64_t);
total+=(R_xlen_t)k->reporting_pmf_size*sizeof(double);
total+=(R_xlen_t)k->gp_basis_size*sizeof(double);
SEXP out=PROTECT(Rf_allocVector(RAWSXP,total));unsigned char*dest=RAW(out);
if(k->cases_size){size_t bytes=(size_t)k->cases_size*sizeof(int64_t);memcpy(dest,k->cases,bytes);dest+=bytes;}
if(k->case_times_size){size_t bytes=(size_t)k->case_times_size*sizeof(int64_t);memcpy(dest,k->case_times,bytes);dest+=bytes;}
if(k->generation_pmf_size){size_t bytes=(size_t)k->generation_pmf_size*sizeof(double);memcpy(dest,k->generation_pmf,bytes);dest+=bytes;}
if(k->breakpoints_size){size_t bytes=(size_t)k->breakpoints_size*sizeof(int64_t);memcpy(dest,k->breakpoints,bytes);dest+=bytes;}
if(k->reporting_pmf_size){size_t bytes=(size_t)k->reporting_pmf_size*sizeof(double);memcpy(dest,k->reporting_pmf,bytes);dest+=bytes;}
if(k->gp_basis_size){size_t bytes=(size_t)k->gp_basis_size*sizeof(double);memcpy(dest,k->gp_basis,bytes);}
UNPROTECT(1);return out;
}

SEXP gp_bench_preparation_batch(SEXP pointer,SEXP iterations) {
 gp_kernel*k=checked(pointer);int count=Rf_asInteger(iterations);if(count<1)Rf_error("invalid preparation count");
 double checksum=0;
 for(int j=0;j<count;++j){int64_t n=0;double*b=make_basis(k,&n);if(n)checksum+=b[0]+b[n-1];free(b);}
 return Rf_ScalarReal(checksum);
}
SEXP gp_bench_clock(void) {
 struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))Rf_error("clock failed");
 return Rf_ScalarReal((double)t.tv_sec+1e-9*(double)t.tv_nsec);
}
