from pathlib import Path
import hashlib,json,os,resource,subprocess,time
p=Path(__file__).resolve().parent;a=p.parent/'static-gp-952fea'
inputs=[a/'receipt.json',a/'emitted/basis-llvm.so',a/'emitted/export/optimized.ll',a/'emitted/export/enzyme.ll',a/'fixtures.json',a/'schema.json',a/'emitted/compiled-llvm-receipt.json',a/'benchmark-native/results.json',p/'observe.c',p/'profile.py',p/'ir-inventory.json',p/'symbols.txt',p/'run.py']
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
before={str(f):sha(f) for f in inputs}
assert before[str(a/'emitted/basis-llvm.so')]=='719eadd4a303de36cf1359a9e7beb5034c8d6f423b7c28048105e810cde68a12'
receipt={'status':'running','scope':'Read-only exact static952fea native GP allocation diagnostic','limits':{'wall_seconds_each':60,'cpu_seconds_each':30,'address_space_bytes':2147483648},'commands':[],'input_sha256_before':before,'fits':0,'chains':0,'model_or_AD_compilations':0}
def limits():
 resource.setrlimit(resource.RLIMIT_CPU,(30,30))
 resource.setrlimit(resource.RLIMIT_AS,(2147483648,2147483648))
def run(name,cmd,env=None):
 start=time.monotonic()
 with (p/(name+'.log')).open('wb') as out:
  result=subprocess.run(cmd,cwd=p,env=env,stdout=out,stderr=subprocess.STDOUT,timeout=60,preexec_fn=limits)
 receipt['commands'].append({'name':name,'argv':cmd,'exit_code':result.returncode,'seconds':time.monotonic()-start})
 assert result.returncode==0,(name,result.returncode)
try:
 run('build-observer',['cc','-O2','-fPIC','-shared','-fno-builtin','-o',str(p/'observe.so'),str(p/'observe.c')])
 env=dict(os.environ,LD_PRELOAD=str(p/'observe.so'),OPENBLAS_NUM_THREADS='1',OMP_NUM_THREADS='1')
 run('profile',['python3',str(p/'profile.py')],env)
 assert json.loads((p/'allocations.json').read_text())['status']=='PASS'
 receipt['input_sha256_after']={str(f):sha(f) for f in inputs}
 assert receipt['input_sha256_after']==before
 receipt['status']='PASS';receipt['inputs_unchanged']=True
 receipt['outputs']={str(p/n):sha(p/n) for n in ['observe.so','allocations.json','build-observer.log','profile.log']}
except Exception as error:
 receipt['status']='FAIL';receipt['error']=repr(error)
 raise
finally:
 (p/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
 print(json.dumps({k:receipt[k] for k in ['status','commands']},indent=2))
