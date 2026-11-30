from pathlib import Path
import json,hashlib,subprocess,resource,time
p=Path(__file__).resolve().parent;a=p.parent/'static-gp-952fea';o=p/'c-export'
cbe=Path('/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/llvm-cbe-five-2d8801b/llvm-cbe')
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
inputs=[cbe,a/'emitted/export/optimized.ll',a/'emitted/basis-llvm.so',a/'emitted/rmath-bridge.o',a/'receipt.json',p/'fixtures.json',p/'native-reference.json',p/'native-receipt.json',p/'api.py',p/'check.py',p/'legacy16/check_compiled.py',p/'legacy16/check_repeated.py',p/'run_c.py']
before={str(x):sha(x) for x in inputs};assert before[str(cbe)]=='9e51b23edd7f9f0745cff6e48dced376d07073abc9fbb990cf0d8fbfdad54551'
assert before[str(a/'emitted/export/optimized.ll')]=='4ba130b420fa7a928b7bbadcfcfe69dd35777c7742314563da3fd2c511ba5ada'
assert json.loads((p/'native-receipt.json').read_text())['status']=='PASS'
receipt={'status':'RUNNING','scope':'Five-landed-patch CBE on unchanged optimized static-Enzyme IR; GCC/Clang original16 and T512 dense/sparse acceptance','input_sha256_before':before,'commands':[],'limits':{'wall_per_command_seconds':90,'cpu_per_command_seconds':80,'address_space_bytes':3221225472},'model_emission_runs':0,'Enzyme_runs':0,'IR_edits':0,'fits':0,'chains':0}
def limits():
 resource.setrlimit(resource.RLIMIT_CPU,(80,80));resource.setrlimit(resource.RLIMIT_AS,(3221225472,3221225472))
def run(name,cmd):
 start=time.monotonic()
 with (p/(name+'.log')).open('wb') as log:result=subprocess.run([str(x) for x in cmd],cwd=p,stdout=log,stderr=subprocess.STDOUT,timeout=90,preexec_fn=limits)
 receipt['commands'].append({'name':name,'argv':[str(x) for x in cmd],'exit_code':result.returncode,'seconds':time.monotonic()-start})
 assert result.returncode==0,(name,result.returncode)
try:
 run('cbe-five-export',[cbe,a/'emitted/export/optimized.ll','-o',o/'kernel.c'])
 generated_sha=sha(o/'kernel.c')
 for backend,compiler in [('gcc','gcc'),('clang','/usr/lib/llvm-21/bin/clang')]:
  library=o/f'basis-{backend}.so'
  run('build-'+backend,[compiler,'-std=c17','-O2','-fPIC','-shared',o/'kernel.c',a/'emitted/rmath-bridge.o','-L/usr/lib/R/lib','-lR','-lm','-o',library])
  run('legacy16-'+backend,['python3',p/'legacy16/check_repeated.py','--library',f'basis-{backend}.so','--output',f'compiled-{backend}-receipt.json'])
  run('long-'+backend,['python3',p/'check.py','--library',library,'--output',f'c-{backend}-results.json','--reference',p/'native-reference.json'])
  assert sha(o/'kernel.c')==generated_sha
 receipt['input_sha256_after']={str(x):sha(x) for x in inputs};assert before==receipt['input_sha256_after']
 receipt['status']='PASS';receipt['inputs_unchanged']=True
 receipt['generated_C_sha256']=generated_sha
 receipt['artifacts']={str(x):sha(x) for x in [o/'kernel.c',o/'basis-gcc.so',o/'basis-clang.so',p/'c-gcc-results.json',p/'c-clang-results.json',p/'legacy16/emitted/repeat-compiled-gcc-receipt.json',p/'legacy16/emitted/repeat-compiled-clang-receipt.json']}
except Exception as error:
 receipt['status']='FAIL';receipt['error']=repr(error);raise
finally:
 (p/'c-receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
 print(json.dumps({k:receipt[k] for k in ['status','commands']},indent=2))
