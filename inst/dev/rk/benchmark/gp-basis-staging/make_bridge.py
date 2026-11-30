from pathlib import Path
import json,re
p=Path(__file__).resolve().parent;exp=p.parent
base=p.parent.parent/'gradient-benchmark/gp-covariance-benchmark/gp_bridge.c'
s=base.read_text();schema=json.loads((exp/'schema.json').read_text())
types=[];args=[]
for name,typ in schema:
 if typ.startswith('Vector'):
  types.extend(['const double*' if 'Float64' in typ else 'const int64_t*','int64_t'])
  args.extend(['q','nq'] if name=='q' else ['k->'+name,'k->'+name+'_size'])
 else:
  types.append({'Float64':'double','Int64':'int64_t','Bool':'bool'}[typ]);args.append('k->'+name)
common=','.join(types)
s=re.sub(r'typedef double \(\*value_fn\)[^\n]*',f'typedef double (*value_fn)({common});',s)
s=re.sub(r'typedef void \(\*gradient_fn\)[^\n]*',f'''typedef void (*gradient_fn)({common},double*);
typedef double (*cached_value_fn)({common},const double*,int64_t);
typedef void (*cached_gradient_fn)({common},const double*,int64_t,double*);
typedef int (*basis_fn)(bool,int64_t,double,int64_t,int64_t,bool,bool,int64_t,double*,int64_t,int64_t*);''',s)
s=s.replace('#include <dlfcn.h>','#include <dlfcn.h>\n#include <stdio.h>\n#include <time.h>')
s=s.replace('typedef struct {void* library; value_fn value; gradient_fn gradient;', 'typedef struct {void* library; value_fn value; gradient_fn gradient;\nint mode; cached_value_fn cached_value; cached_gradient_fn cached_gradient; basis_fn basis; double *gp_basis; int64_t gp_basis_size;')
s=s.replace('bool gp_squared_exponential;', 'int64_t observation_family;\ndouble reporting_overdispersion;\nbool gp_squared_exponential;')
s=s.replace('free(k->cases);free(k->case_times);free(k->breakpoints);','free(k->cases);free(k->case_times);free(k->breakpoints);free(k->gp_basis);')
s=s.replace('SEXP gp_bench_open(SEXP path,SEXP data) {', '''static double* make_basis(gp_kernel*k,int64_t*size) {
 int status=k->basis(k->gp_on,k->gp_M,k->gp_L,k->n_time,k->n_centre,k->gp_stationary,k->gp_future_fixed,k->gp_fixed_from,NULL,0,size);
 if(status||*size<0)Rf_error("basis size query failed: %d",status);
 double*out=calloc((size_t)(*size ? *size : 1),sizeof(double));if(!out)Rf_error("basis allocation failed");
 status=k->basis(k->gp_on,k->gp_M,k->gp_L,k->n_time,k->n_centre,k->gp_stationary,k->gp_future_fixed,k->gp_fixed_from,out,*size,size);
 if(status){free(out);Rf_error("basis fill failed: %d",status);}return out;
}
SEXP gp_bench_open(SEXP path,SEXP data,SEXP mode) {''')
s=s.replace('k->value=(value_fn)dlsym(k->library,"gp_value");k->gradient=(gradient_fn)dlsym(k->library,"gp_gradient");', '''k->mode=Rf_asInteger(mode);if(k->mode<0||k->mode>2)Rf_error("invalid mode");
 k->value=(value_fn)dlsym(k->library,k->mode==0 ? "gp_original_value" : "gp_full_value");
 k->gradient=(gradient_fn)dlsym(k->library,k->mode==0 ? "gp_original_gradient" : "gp_full_gradient");
 k->cached_value=(cached_value_fn)dlsym(k->library,"gp_staged_value");
 k->cached_gradient=(cached_gradient_fn)dlsym(k->library,"gp_staged_gradient");
 k->basis=(basis_fn)dlsym(k->library,"gp_basis");
 if(!k->cached_value||!k->cached_gradient||!k->basis)Rf_error("staged C ABI symbol missing");''')
s=s.replace('k->gp_squared_exponential=boolean_scalar(get(data,"gp_squared_exponential"));','''k->observation_family=integer_scalar(get(data,"observation_family"));
k->reporting_overdispersion=Rf_asReal(get(data,"reporting_overdispersion"));
k->gp_squared_exponential=boolean_scalar(get(data,"gp_squared_exponential"));
if(k->mode==2)k->gp_basis=make_basis(k,&k->gp_basis_size);''')
call=','.join(args)
helpers=f'''static void invoke_gradient(gp_kernel*k,const double*q,int64_t nq,double*dq) {{
 if(k->mode==2)k->cached_gradient({call},k->gp_basis,k->gp_basis_size,dq);
 else k->gradient({call},dq);
}}
static double invoke_value(gp_kernel*k,const double*q,int64_t nq) {{
 if(k->mode==2)return k->cached_value({call},k->gp_basis,k->gp_basis_size);
 return k->value({call});
}}
'''
# Replace only old call sites before adding helper bodies.
s=re.sub(r'k->gradient\(q,nq,[^\n]*?,REAL\(out\)\);','invoke_gradient(k,q,nq,REAL(out));',s)
s=re.sub(r'k->gradient\(q,nq,[^\n]*?,gradient\);','invoke_gradient(k,q,nq,gradient);',s)
s=re.sub(r'k->value\(q,nq,[^\n]*?\)\);','invoke_value(k,q,nq));',s)
s=s.replace('SEXP gp_bench_gradient(SEXP pointer,SEXP theta) {',helpers+'SEXP gp_bench_gradient(SEXP pointer,SEXP theta) {')
s=s.replace('SEXP out=PROTECT(Rf_allocVector(RAWSXP,total));','total+=(R_xlen_t)k->gp_basis_size*sizeof(double);\nSEXP out=PROTECT(Rf_allocVector(RAWSXP,total));')
s=s.replace('UNPROTECT(1);return out;\n}', 'if(k->gp_basis_size){size_t bytes=(size_t)k->gp_basis_size*sizeof(double);memcpy(dest,k->gp_basis,bytes);}\nUNPROTECT(1);return out;\n}') if False else s
# The snapshot's final return is the final occurrence in this inherited source.
idx=s.rfind('UNPROTECT(1);return out;')
s=s[:idx]+'if(k->gp_basis_size){size_t bytes=(size_t)k->gp_basis_size*sizeof(double);memcpy(dest,k->gp_basis,bytes);}\n'+s[idx:]
s+='''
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
'''
assert s.count('invoke_gradient(k,q,nq,')==2
assert s.count('invoke_value(k,q,nq)')==1
(p/'gp_bridge.c').write_text(s)
(p/'abi-schema.json').write_text(json.dumps({'model_inputs':schema,'basis_inputs':['gp_on','gp_M','gp_L','n_time','n_centre','gp_stationary','gp_future_fixed','gp_fixed_from'],'mode_names':['original','full','staged'],'source':str(base),'scope':'Thin host data binding, basis WANT query, and native repetition only; no model math or AD rules'},indent=2)+'\n')
print(p/'gp_bridge.c')
