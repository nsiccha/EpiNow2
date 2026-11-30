from pathlib import Path
import json,hashlib,subprocess,resource,os,time
p=Path(__file__).resolve().parent;a=p.parent/'static-gp-952fea';sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
inputs=[a/'emitted/basis-llvm.so',a/'emitted/export/optimized.ll',a/'emitted/gp_staged.cpp',a/'primary.jl',a/'fixtures.json',p/'api.py',p/'make_fixtures.py',p/'check.py',p/'coverage_driver.py',p/'coverage.gdb',p/'run_native.py']
before={str(x):sha(x) for x in inputs};assert before[str(a/'emitted/export/optimized.ll')]=='4ba130b420fa7a928b7bbadcfcfe69dd35777c7742314563da3fd2c511ba5ada'
receipt={'status':'RUNNING','scope':'T512 dense/sparse breakpoint native fixed-point and debugger-only coverage extension','commands':[],'input_sha256_before':before,'limits':{'wall_per_command_seconds':60,'cpu_seconds':40,'address_space_bytes':3221225472},'model_or_AD_compilations':0,'fits':0,'chains':0}
def limits():
 resource.setrlimit(resource.RLIMIT_CPU,(40,40));resource.setrlimit(resource.RLIMIT_AS,(3221225472,3221225472))
def run(name,cmd,env=None):
 start=time.monotonic()
 with (p/(name+'.log')).open('wb') as log:result=subprocess.run(cmd,cwd=p,stdout=log,stderr=subprocess.STDOUT,env=env,timeout=60,preexec_fn=limits)
 receipt['commands'].append({'name':name,'argv':cmd,'exit_code':result.returncode,'seconds':time.monotonic()-start})
 assert result.returncode==0,(name,result.returncode)
try:
 run('make-fixtures',['python3',str(p/'make_fixtures.py')])
 run('native-numerical',['python3',str(p/'check.py')])
 numeric=json.loads((p/'native-reference.json').read_text());assert numeric['status']=='PASS'
 receipt['numerical_status']='PASS';receipt['max_FD_scaled']=numeric['max_FD_scaled']
 coverage=[]
 for name in ['sparse_GP_T512','dense_GPoff_T512_bp448','dense_GP_T512_bp448']:
  output=p/('coverage-'+name+'.json')
  env=dict(os.environ,GP_COVERAGE_LIBRARY=str(a/'emitted/basis-llvm.so'),GP_COVERAGE_FIXTURE=name,GP_COVERAGE_OUTPUT=str(output))
  run('coverage-'+name,['gdb','-q','-batch','-x',str(p/'coverage.gdb'),'--args','python3',str(p/'coverage_driver.py'),name],env)
  row=json.loads(output.read_text());coverage.append(row);assert row['status']=='PASS',row
 receipt['coverage']=coverage;receipt['input_sha256_after']={str(x):sha(x) for x in inputs};assert receipt['input_sha256_after']==before
 receipt['status']='PASS';receipt['inputs_unchanged']=True
except Exception as error:
 receipt['status']='FAIL';receipt['error']=repr(error);raise
finally:
 (p/'native-receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
 print(json.dumps({k:receipt[k] for k in ['status','commands']},indent=2))
