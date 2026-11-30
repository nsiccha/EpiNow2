from pathlib import Path
import json,hashlib,subprocess,resource,os,time
p=Path(__file__).resolve().parent;a=p.parent/'static-gp-952fea';out=p/'boundary';out.mkdir(exist_ok=False)
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
files=[a/'emitted/basis-llvm.so',a/'emitted/export/optimized.ll',p/'c-export/kernel.c',p/'c-export/basis-gcc.so',p/'c-export/basis-clang.so',p/'fixtures.json',p/'receipt.json',p/'api.py',p/'check_boundaries.py',p/'boundary-coverage.gdb',p/'run_boundaries.py']
before={str(x):sha(x) for x in files};receipt={'status':'RUNNING','commands':[],'input_sha256_before':before,'limits':{'wall_per_command_seconds':30,'cpu_seconds':20,'address_space_bytes':3221225472},'model_or_AD_compilations':0,'C_compilations':0,'fits':0,'chains':0}
def limits():
 resource.setrlimit(resource.RLIMIT_CPU,(20,20));resource.setrlimit(resource.RLIMIT_AS,(3221225472,3221225472))
def run(name,cmd,env=None):
 start=time.monotonic()
 with (out/(name+'.log')).open('wb') as log:r=subprocess.run([str(x) for x in cmd],cwd=p,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=30,preexec_fn=limits)
 receipt['commands'].append({'name':name,'argv':[str(x) for x in cmd],'exit_code':r.returncode,'seconds':time.monotonic()-start});assert r.returncode==0,(name,r.returncode)
try:
 results=[]
 for name,lib in [('native',a/'emitted/basis-llvm.so'),('gcc',p/'c-export/basis-gcc.so'),('clang',p/'c-export/basis-clang.so')]:
  run(name,['python3',p/'check_boundaries.py','--library',lib,'--output',f'boundary/{name}.json'])
  row=json.loads((out/(name+'.json')).read_text());results.append(row)
 for row in results[1:]:assert row['rows']==results[0]['rows']
 coverage=[]
 for cut in ['gp_original','gp_full','gp_staged']:
  result=out/('coverage-'+cut+'.json');env=dict(os.environ,GP_COVERAGE_LIBRARY=str(a/'emitted/basis-llvm.so'),GP_BOUNDARY_CUT=cut,GP_COVERAGE_OUTPUT=str(result))
  run('coverage-'+cut,['gdb','-q','-batch','-x',p/'boundary-coverage.gdb','--args','python3',p/'check_boundaries.py','--cut',cut],env)
  row=json.loads(result.read_text());coverage.append(row);assert row['status']=='PASS',row
 receipt['results']=results;receipt['coverage']=coverage;receipt['input_sha256_after']={str(x):sha(x) for x in files};assert receipt['input_sha256_after']==before
 receipt['status']='PASS';receipt['inputs_unchanged']=True
except Exception as error:receipt['status']='FAIL';receipt['error']=repr(error);raise
finally:
 (out/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n');print(json.dumps({'status':receipt['status'],'commands':receipt['commands']},indent=2))
