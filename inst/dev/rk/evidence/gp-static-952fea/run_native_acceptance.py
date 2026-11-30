"""Independent native acceptance of preserved static LLVM after CBE-only failure."""
from pathlib import Path
import hashlib,json,subprocess,time,traceback
p=Path(__file__).resolve().parent;a=p/'emitted';prep=json.loads((p/'preparation.json').read_text());failure=json.loads((p/'failure-receipt.json').read_text())
sha=lambda x:hashlib.sha256(x.read_bytes()).hexdigest()
assert sha(a/'export/optimized.ll')=='4ba130b420fa7a928b7bbadcfcfe69dd35777c7742314563da3fd2c511ba5ada'
assert sha(a/'export/optimized.ll')==failure['artifacts']['emitted/export/optimized.ll']
assert not (a/'basis-llvm.so').exists() and not (p/'native-acceptance-receipt.json').exists()
inputs=[p/'failure-receipt.json',p/'acceptance-receipt.json',p/'primary.jl',p/'check_compiled.py',p/'check_repeated.py',a/'export/optimized.ll',a/'export/enzyme.log',a/'export/cbe.log',a/'rmath-bridge.c'];before={str(x):sha(x) for x in inputs}
record={'status':'RUNNING','scope':'Independent native LLVM path after preserved CBE export failure','AD_rerun':False,'CBE_rerun':False,'warnings_preserved':True,'commands':[],'fits':0,'chains':0}
def run(args,log,budget):
 command=['timeout','--kill-after=20s',str(budget),*[str(x) for x in args]];start=time.monotonic()
 with (p/log).open('w') as stream:result=subprocess.run(command,cwd=p,stdout=stream,stderr=subprocess.STDOUT)
 record['commands'].append({'argv':command,'exit_code':result.returncode,'elapsed_seconds':time.monotonic()-start,'log':log})
 (p/'native-commands.json').write_text(json.dumps(record['commands'],indent=2)+'\n')
 if result.returncode:raise RuntimeError(f'{log}: exit {result.returncode}; first failure, stop')
try:
 run(['/usr/lib/llvm-21/bin/clang','-O2','-fPIC','-I/usr/share/R/include','-c',a/'rmath-bridge.c','-o',a/'rmath-bridge.o'],'native-rmath-build.log',30)
 run(['/usr/lib/llvm-21/bin/clang++','-O2','-fPIC','-shared',a/'export/optimized.ll',a/'rmath-bridge.o','-L/usr/lib/R/lib','-lR','-lm','-o',a/'basis-llvm.so'],'native-llvm-build.log',90)
 run(['python3',p/'check_repeated.py','--library','basis-llvm.so','--output','compiled-llvm-receipt.json'],'native-llvm-acceptance.log',60)
 compiled=json.loads((a/'compiled-llvm-receipt.json').read_text());repeated=json.loads((a/'repeat-compiled-llvm-receipt.json').read_text());assert compiled['status']==repeated['status']=='PASS'
 record.update(status='PASS',fixture_count=16,repeat_instances=repeated['instance_count'],repeat_primals=repeated['primal_calls'],repeat_gradients=repeated['gradient_calls'],short_basis_recoveries=repeated['short_basis_recoveries'],max_independent_FD_scaled=max(x['gradient_fd_scaled'] for x in compiled['fixtures']),max_original_full_gradient_scaled=max(x['full_vs_original_gradient_scaled'] for x in compiled['fixtures']),max_full_staged_gradient_scaled=max(x['staged_vs_full_gradient_scaled'] for x in compiled['fixtures']))
except BaseException as e:
 record.update(status='FAIL',error=str(e),traceback=traceback.format_exc());raise
finally:
 record['input_hashes_before_and_after']=before;record['inputs_unchanged']=before=={str(x):sha(x) for x in inputs};record['prior_runtime_unchanged']=all(sha(Path(x))==h for x,h in prep['old_frozen_sha256'].items())
 record['artifacts']={str(x.relative_to(p)):sha(x) for x in [a/'basis-llvm.so',a/'rmath-bridge.o',a/'compiled-llvm-receipt.json',a/'repeat-compiled-llvm-receipt.json'] if x.exists()}
 (p/'native-acceptance-receipt.json').write_text(json.dumps(record,indent=2)+'\n')
 if not record['inputs_unchanged'] or not record['prior_runtime_unchanged']:raise RuntimeError('preserved inputs changed')
print('PASS native static LLVM,16 fixtures; same-buffer',record['repeat_primals'],'primals,',record['repeat_gradients'],'gradients,',record['short_basis_recoveries'],'bounds recoveries')
