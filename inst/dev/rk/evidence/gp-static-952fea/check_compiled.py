from pathlib import Path
import ctypes as C, hashlib,json,math,tomllib,argparse
p=Path(__file__).resolve().parent;a=p/'emitted'
parser=argparse.ArgumentParser();parser.add_argument('--library',required=True);parser.add_argument('--output',required=True);options=parser.parse_args()
library=a/options.library;lib=C.CDLL(str(library))
fixtures=json.loads((p/'fixtures.json').read_text())['fixtures'];schema=json.loads((p/'schema.json').read_text())
native=json.loads((a/'native-receipt.json').read_text());basis_names=native['basis_have']
f=C.c_double;i=C.c_int64;pf=C.POINTER(f);pi=C.POINTER(i)
types={'Float64':f,'Int64':i,'Bool':C.c_bool};typemap=dict(schema)
def signature(names):
 out=[]
 for name in names:
  typ=typemap.get(name,'Vector{Float64}')
  out.extend([pf if 'Float64' in typ else pi,i] if typ.startswith('Vector') else [types[typ]])
 return out
names=[x[0] for x in schema];sigs={n:signature(names+(['gp_basis'] if n=='gp_staged' else [])) for n in ['gp_original','gp_full','gp_staged']}
for n,sig in sigs.items():
 for suffix in ['value','gradient','']:
  fn=getattr(lib,n+('_'+suffix if suffix else ''))
  fn.argtypes=sig+([pf] if suffix!='value' else []);fn.restype=f if suffix=='value' else (None if suffix=='gradient' else C.c_int)
basis_fn=lib.gp_basis;basis_fn.argtypes=signature(basis_names)+[pf,i,pi];basis_fn.restype=C.c_int

def bind(data,selected):
 args=[];arrays={}
 for name in selected:
  typ=typemap.get(name,'Vector{Float64}');value=data[name]
  if typ.startswith('Vector'):
   kind=f if 'Float64' in typ else i
   value=value if isinstance(value,list) else [value]
   arr=(kind*len(value))(*value);arrays[name]=arr;args.extend([arr,len(arr)])
  else:args.append(float(value) if typ=='Float64' else value)
 return args,arrays

def get_basis(d):
 args,arrays=bind(d,basis_names);size=i(-1)
 assert basis_fn(*args,None,0,C.byref(size))==0
 out=(f*size.value)();assert basis_fn(*args,out,size.value,C.byref(size))==0
 return list(out)

def evaluate(name,d,basis=None):
 supplied=dict(d)
 if name=='gp_staged':supplied['gp_basis']=basis
 args,arrays=bind(supplied,names+(['gp_basis'] if name=='gp_staged' else []));before={k:bytes(v) for k,v in arrays.items()}
 value=getattr(lib,name+'_value')(*args);dq=(f*len(d['q']))();getattr(lib,name+'_gradient')(*args,dq)
 assert before=={k:bytes(v) for k,v in arrays.items()},(name,'mutated input')
 again=getattr(lib,name+'_value')(*args)
 dq_again=(f*len(d['q']))();getattr(lib,name+'_gradient')(*args,dq_again)
 assert again==value and list(dq_again)==list(dq),(name,'repeat value or gradient changed')
 assert before=={k:bytes(v) for k,v in arrays.items()},(name,'second gradient mutated input')
 return value,list(dq)

def scaled(a,b):return max((abs(x-y)/(1+abs(y)) for x,y in zip(a,b)),default=0)
results=[]
for fixture in fixtures:
 d=dict(fixture['data'],q=fixture['q']);basis=get_basis(d)
 x=fixture['expected']['gp_x'];x=x if isinstance(x,list) else [x]
 expected_basis=[math.sin(math.pi/(2*d['gp_L'])*(t+d['gp_L'])*j)/math.sqrt(d['gp_L']) for t in x for j in range(1,d['gp_M']+1)] if d['gp_on'] else []
 basis_error=max((abs(x-y) for x,y in zip(basis,expected_basis)),default=0)
 assert len(basis)==len(expected_basis) and basis_error<2e-14,(fixture['name'],'basis',basis_error)
 outputs={n:evaluate(n,d,basis) for n in sigs};original=outputs['gp_original'];full=outputs['gp_full'];staged=outputs['gp_staged']
 for name,(value,gradient) in outputs.items():
  assert math.isfinite(value) and abs(value-fixture['expected']['log_density'])<3e-10,(fixture['name'],name,'value',value)
  assert all(map(math.isfinite,gradient)) and scaled(gradient,fixture['gradient_fd'])<2e-7,(fixture['name'],name,'FD',scaled(gradient,fixture['gradient_fd']))
  assert abs(value-original[0])<3e-10 and scaled(gradient,original[1])<2e-11,(fixture['name'],name,'original parity')
 extra=evaluate('gp_staged',d,basis+[float('nan'),float('-inf')]);assert extra==staged,(fixture['name'],'surplus')
 short_status=None
 if d['gp_on'] and basis:
  args,arrays=bind(dict(d,gp_basis=basis[:-1]),names+['gp_basis']);before={k:bytes(v) for k,v in arrays.items()};out=f(123456.0)
  short_status=lib.gp_staged(*args,C.byref(out))
  assert short_status!=0 and out.value==123456.0 and before=={k:bytes(v) for k,v in arrays.items()},(fixture['name'],'short status',short_status,out.value)
 results.append({'name':fixture['name'],'basis_length':len(basis),'basis_max_abs_error':basis_error,'basis_reference':'Independent sine equation using archived R normalized gp_x coordinates','value':staged[0],'gradient':staged[1],'full_vs_original_gradient_scaled':scaled(full[1],original[1]),'staged_vs_full_gradient_scaled':scaled(staged[1],full[1]),'gradient_fd_scaled':scaled(staged[1],fixture['gradient_fd']),'short_basis_status':short_status,'surplus_entries_ignored':True,'inputs_and_borrowed_basis_unchanged':True})
# Reuse cached preprocessing after changing only active parameter values.
d=dict(fixtures[0]['data'],q=[x+.017 for x in fixtures[0]['q']]);basis=get_basis(d)
original=evaluate('gp_original',d);staged=evaluate('gp_staged',d,basis)
assert abs(original[0]-staged[0])<3e-10 and scaled(staged[1],original[1])<2e-11
# GP-off never reads valid but irrelevant storage or inactive GP settings.
off=next(x for x in fixtures if x['name']=='gp_off');d=dict(off['data'],q=off['q'],gp_M=-7,gp_L=-2.,rho_lower=float('nan'),rho_upper=float('nan'))
assert get_basis(d)==[]
original=evaluate('gp_original',d);empty=evaluate('gp_staged',d,[]);unused=evaluate('gp_staged',d,[float('nan'),float('-inf')]);assert original==empty==unused
record={'status':'PASS','backend_library':options.library,'activity':'static: enzyme_runtime_activity absent','new_native_tests_run':False,'native_acceptance_reused_by_exact_source_identity':True,'repeat_primal_and_gradient_checked':True,'compiler_commit':native['compiler_commit'],'model_sha256':native['model_sha256'],'derivative':'Ordinary Enzyme reverse differentiation of emitted primal with only q active; all preparation inputs and supplied basis constant. No derivative w.r.t preparation settings claimed.','native_assertions':native['native_assertions'],'fixtures':results,'changed_q_cache_reuse':'passed','gp_off_invalid_inactive_settings':'passed','fits':0,'chains':0,'input_ownership':'all scalar/vector inputs and borrowed basis preserved bytewise; short-buffer output sentinel untouched','artifacts':{str(x.relative_to(p)):hashlib.sha256(x.read_bytes()).hexdigest() for x in [p/'primary.jl',p/'basis.patch',p/'fixtures.json',a/'gp_original.cpp',a/'gp_full.cpp',a/'gp_staged.cpp',a/'gp_basis.cpp',a/'enzyme-wrapper.cpp',a/'export/optimized.ll',a/'rmath-bridge.c',a/'rmath-bridge.o',library]}}
(a/options.output).write_text(json.dumps(record,indent=2)+'\n')
print('PASS',len(results),'fixtures; max staged/full gradient scaled',max(x['staged_vs_full_gradient_scaled'] for x in results),'max independent FD scaled',max(x['gradient_fd_scaled'] for x in results))
