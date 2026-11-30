from pathlib import Path
import datetime,hashlib,json,math
out=Path(__file__).resolve().parent
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
build=json.loads((out/'builds.json').read_text())
results=json.loads((out/'results-native-llvm-sameabi.json').read_text())
assert len(results['cases'])==4
assert all(sha(Path(path))==expected for path,expected in build['inputs'].items())
assert sha(Path(build['native_llvm_path']))==build['native_llvm_sha256']
errors={};value_errors={};timings=[];checksum_errors=[]
for case in results['cases']:
 assert len(case['parity'])==4 and case['input_preservation']
 for p in case['parity']:
  assert p['input_bytes_preserved'] and p['repeated_gradients_identical']
  for name,value in zip(['c_compilers','native_c_gcc','native_c_clang','stan_cached'],p['scaled_gradient_errors']):errors[name]=max(errors.get(name,0),value)
  for name,value in zip(['c_compilers','native_c_gcc'],p['scaled_value_errors']):value_errors[name]=max(value_errors.get(name,0),value)
 for row in case['timings']:
  name=row['backend']; count=row['iterations']; assert count%4==0
  selected=[p['stan_gradient'] if name=='stan_cached' else p['gradients'][name] for p in case['parity']]
  expected=sum(g[i%2] for i,g in enumerate(selected))*count/4
  relative=abs(row['checksum']-expected)/(1+abs(expected))
  assert relative<1e-10,(case['n_time'],name,relative)
  checksum_errors.append(relative)
 s={x['backend']:x for x in case['summary']}
 timings.append({'n_time':case['n_time'],'median_us':{k:v['median_us'] for k,v in s.items()},'median_cpu_us':{k:v['median_cpu_us'] for k,v in s.items()},'c_clang_over_native_llvm':s['rk_clang']['median_us']/s['rk_native_llvm']['median_us'],'c_gcc_over_native_llvm':s['rk_gcc']['median_us']/s['rk_native_llvm']['median_us'],'native_llvm_over_stan':s['rk_native_llvm']['median_us']/s['stan_cached']['median_us']})
receipt={'status':'passed','verified_utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'points':16,'repeated_batches':7,'fits':0,'chains':0,'stan_recompiles':0,'unchanged_inputs_and_baseline_libraries':True,'input_bytes_preserved':True,'max_scaled_gradient_errors':errors,'max_scaled_density_errors':value_errors,'max_scaled_batch_checksum_error':max(checksum_errors),'timings':timings,'native_library_sha256':build['native_llvm_sha256'],'artifact_sha256':{p.name:sha(p) for p in [out/'build.py',out/'compare.R',out/'run.sh',out/'verify.py',out/'builds.json',out/'results-native-llvm-sameabi.json',out/'run.log']},'limitations':'Shared-host microbenchmarks. Fixed-Rt graph only. Same packed adapter used for RK nativeLLVM and C; direct compiled Stan interface retains its own native data structures. Timings exclude construction and per-gradient R calls. Exact source IR retained, no profiler wrapper and no source changes.'}
(out/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
print(json.dumps(receipt,indent=2))
