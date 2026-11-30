import argparse, ctypes as C, hashlib, json, math, pathlib, subprocess, sys
p=pathlib.Path(__file__).resolve().parent
parser=argparse.ArgumentParser()
parser.add_argument('--llvm',action='store_true')
parser.add_argument('--reuse-library',action='store_true')
parser.add_argument('--artifacts-dir',type=pathlib.Path,default=p)
options=parser.parse_args()
use_llvm=options.llvm
a=options.artifacts_dir.resolve()
library=a/('gp-llvm.so' if use_llvm else 'gp.so')
command=([
 '/usr/lib/llvm-21/bin/clang++','-O2','-fPIC','-shared',str(a/'export/optimized.ll'),'-o',str(library)
] if use_llvm else ['cc','-std=c17','-O2','-fPIC','-shared',str(a/'export/kernel.c'),'-lm','-o',str(library)])
if not options.reuse_library: subprocess.run(command,check=True)
lib=C.CDLL(str(library))
f=C.c_double;i=C.c_int64;pf=C.POINTER(f);pi=C.POINTER(i)
signature=[pf,i,pi,i,pi,i,pf,i,i,i,f,f,f,i,f,i,f,i,pi,i,i,pf,i,f,C.c_bool,i,f,C.c_bool,i,f,f,f,f,C.c_bool,f,f,C.c_bool]
value=lib.gp_value;value.argtypes=signature;value.restype=f
gradient=lib.gp_gradient;gradient.argtypes=signature+[pf];gradient.restype=None
outputs={k:getattr(lib,'epinow2_gp_'+k.removeprefix('gp_')) for k in ('R','infections','reports','gp_noise','gp_path')}
for fn in outputs.values():fn.argtypes=signature+[pf,i,pi];fn.restype=C.c_int

def vec(x,kind):
 if not isinstance(x,list): x=[x]
 return (kind*len(x))(*x)
def seq(x):return x if isinstance(x,list) else [x]
results=[]
for fixture in json.loads((p/'fixtures.json').read_text())['fixtures']:
 d=fixture['data'];q=vec(fixture['q'],f)
 cases=vec(d['cases'],i);times=vec(d['case_times'],i);gt=vec(d['generation_pmf'],f)
 bps=vec(d['breakpoints'],i);rep=vec(d['reporting_pmf'],f)
 args=[q,len(q),cases,len(cases),times,len(times),gt,len(gt),d['n_time'],d['seeding_time'],d['rt_meanlog'],d['rt_sdlog'],d['initial_sd'],d['initial_window'],d['growth_tolerance'],d['growth_max_steps'],d['obs_weight'],d['bp_n'],bps,len(bps),d['n_centre'],rep,len(rep),d['bp_prior_sd'],d['gp_on'],d['gp_M'],d['gp_L'],d['gp_future_fixed'],d['gp_fixed_from'],d['alpha_prior_mean'],d['alpha_prior_sd'],d['rho_prior_meanlog'],d['rho_prior_sdlog'],d['gp_stationary'],float(d['rho_lower']),float(d['rho_upper']),d['gp_squared_exponential']]
 inputs=[q,cases,times,gt,bps,rep];before=[list(a) for a in inputs]
 actual=value(*args);expected=fixture['expected']['log_density'];err=abs(actual-expected)
 assert math.isfinite(actual) and err<3e-10,(fixture['name'],'value',actual,expected)
 dq=(f*len(q))();gradient(*args,dq);fd=seq(fixture['gradient_fd'])
 errors=[abs(a-b) for a,b in zip(dq,fd)]
 scaled=[e/(1+abs(b)) for e,b in zip(errors,fd)]
 if not (all(math.isfinite(a) for a in dq) and max(scaled)<2e-7):
  failure=dict(status='FAIL; acceptance assertion unchanged',backend='unchanged ordinary-Enzyme LLVM' if use_llvm else 'CBE C',fixture=fixture,gradient=list(dq),gradient_fd=fd,errors=errors,passed_before_failure=results,artifact_sha256={str(path):hashlib.sha256(path.read_bytes()).hexdigest() for path in [p/'primary_rt_delay.jl',p/'fixtures.json',a/'epinow2_gp.cpp',a/'export/optimized.ll']})
  (a/'gradient-failure.json').write_text(json.dumps(failure,indent=2)+'\n')
 assert all(math.isfinite(a) for a in dq) and max(scaled)<2e-7,(fixture['name'],'gradient',list(dq),fd,errors)
 prediction_errors={}
 for name,fn in outputs.items():
  n=i(-1);status=fn(*args,None,0,C.byref(n));expected_out=seq(fixture['expected'][name])
  assert status==0 and n.value==len(expected_out),(fixture['name'],name,status,n.value)
  dest=(f*n.value)();status=fn(*args,dest,n,C.byref(n))
  errs=[abs(a-b) for a,b in zip(dest,expected_out)]
  assert status==0 and max(errs,default=0)<3e-10,(fixture['name'],name,status,errs)
  prediction_errors[name]=max(errs,default=0)
 assert [list(a) for a in inputs]==before,fixture['name']
 results.append(dict(name=fixture['name'],value=actual,value_abs_error=err,gradient=list(dq),R_equations_finite_difference=fd,gradient_abs_errors=errors,gradient_max_scaled_error=max(scaled),prediction_max_errors=prediction_errors))
evidence=dict(reference='Independent manual R equations at fixed parameter points; no fitting or chains',derivative='Ordinary LLVM Enzyme reverse differentiation of emitted RK primal; finite differences are a diagnostic oracle, never the derivative implementation',command=command,compiler=subprocess.check_output([command[0],'--version'],text=True).splitlines()[0],artifacts={str(path):hashlib.sha256(path.read_bytes()).hexdigest() for path in [p/'primary_rt_delay.jl',p/'fixtures.json',a/'enzyme-wrapper.cpp',a/'epinow2_gp.cpp',a/('export/optimized.ll' if use_llvm else 'export/kernel.c')]},fixtures=results)
(a/('compiled-llvm-results.json' if use_llvm else 'compiled-results.json')).write_text(json.dumps(evidence,indent=2)+'\n')
print('PASS',len(results),'fixtures; max density error',max(r['value_abs_error'] for r in results),'max gradient scaled error',max(r['gradient_max_scaled_error'] for r in results),'max prediction error',max(max(r['prediction_max_errors'].values()) for r in results))
