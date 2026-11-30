from pathlib import Path
import hashlib,json,subprocess,time,traceback
p=Path(__file__).resolve().parent;prototype=p.parent;root=prototype.parent;runtime=root/'epinow2-gp-staged-inline';old=runtime/'matched-benchmark';exp=root/'epinow2-gp-covariance';cache=root/'gradient-benchmark/stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325'
sha=lambda x:hashlib.sha256(x.read_bytes()).hexdigest()
gate=json.loads((prototype/'native-acceptance-receipt.json').read_text());assert gate['status']=='PASS' and gate['inputs_unchanged'] and gate['prior_runtime_unchanged'];assert gate['repeat_instances']==48 and gate['short_basis_recoveries']==14
assert sha(p/'gp_bridge.so')==sha(old/'gp_bridge.so') and sha(p/'gp_bridge.c')==sha(old/'gp_bridge.c')
paths=[prototype/'preparation.json',prototype/'failure-receipt.json',prototype/'acceptance-receipt.json',prototype/'native-acceptance-receipt.json',prototype/'emitted/basis-llvm.so',prototype/'emitted/compiled-llvm-receipt.json',prototype/'emitted/repeat-compiled-llvm-receipt.json',prototype/'emitted/export/optimized.ll',prototype/'emitted/export/enzyme.log',prototype/'emitted/export/cbe.log',runtime/'emitted/basis-llvm.so',runtime/'emitted/compiled-llvm-receipt.json',runtime/'matched-benchmark/results.json',exp/'upstream-comparison/results.json',exp/'upstream-comparison/compiled-points.json',exp/'stan_data.R',cache/'sourceCpp_2.so',cache/'stan_native.cpp.R',root/'gradient-benchmark/stan_model.hpp',p/'gp_bridge.c',p/'gp_bridge.so',p/'benchmark.R',p/'run.py']
for base in [prototype,runtime]:
 a=json.loads((base/'emitted/compiled-llvm-receipt.json').read_text());assert a['status']=='PASS' and sha(base/'emitted/basis-llvm.so')==a['artifacts']['emitted/basis-llvm.so']
assert not (p/'results.json').exists();before={str(x):sha(x) for x in paths}
record={'status':'RUNNING','scope':'Native static952fea versus prior runtime native; original/full/staged layouts; cached Stan','static_portable_status':'FAILED previously, no CBE retry','mode_and_plugin_change_confounded':True,'host_bridge_reused_bytewise':True,'model_or_AD_compilation_for_timing':False,'Stan_recompiles':0,'fits':0,'chains':0}
command=['timeout','--kill-after=20s','120','Rscript','--vanilla',str(p/'benchmark.R'),str(p)];start=time.monotonic()
try:
 with (p/'run.log').open('w') as stream:res=subprocess.run(command,cwd=p,stdout=stream,stderr=subprocess.STDOUT)
 record['exit_code']=res.returncode
 if res.returncode:raise RuntimeError('native benchmark exited '+str(res.returncode))
 result=json.loads((p/'results.json').read_text());record.update(status='PASS',measured_elapsed_seconds=result['measured_elapsed_seconds'],rounds_completed=result['rounds_completed'],results_sha256=sha(p/'results.json'))
except BaseException as e:
 record.update(status='FAIL',error=str(e),traceback=traceback.format_exc());raise
finally:
 record.update(command=command,elapsed_seconds=time.monotonic()-start,input_sha256_before_and_after=before,inputs_unchanged=before=={str(x):sha(x) for x in paths})
 (p/'receipt.json').write_text(json.dumps(record,indent=2)+'\n')
 if not record['inputs_unchanged']:raise RuntimeError('preserved acceptance/source changed during benchmark')
print('PASS',result['measured_elapsed_seconds'],'measured seconds;',result['rounds_completed'],'randomized rounds')
print((p/'run.log').read_text())
