from pathlib import Path
import json,subprocess,hashlib,resource,time
p=Path(__file__).resolve().parent;sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
files=[p/'primary.jl',p/'schema.json',p/'trajectories.h',p/'native-results.json',p/'fixtures.json',p/'historical-reference.R',p/'oracle.R',p/'check_compiled.py',p/'run_compiled.py',*sorted((p/'emitted').glob('*.cpp'))]
before={str(x):sha(x) for x in files};receipt={'status':'RUNNING','commands':[],'input_sha256_before':before,'limits':{'wall_per_command_seconds':90,'cpu_seconds':80,'address_space_bytes':3221225472},'AD_runs':0,'CBE_runs':0,'fits':0,'chains':0}
def limits():
 resource.setrlimit(resource.RLIMIT_CPU,(80,80));resource.setrlimit(resource.RLIMIT_AS,(3221225472,3221225472))
def run(name,cmd):
 start=time.monotonic()
 with (p/(name+'.log')).open('wb') as log:r=subprocess.run([str(x) for x in cmd],cwd=p,stdout=log,stderr=subprocess.STDOUT,timeout=90,preexec_fn=limits)
 receipt['commands'].append({'name':name,'argv':[str(x) for x in cmd],'exit_code':r.returncode,'seconds':time.monotonic()-start});assert r.returncode==0,(name,r.returncode)
try:
 run('cpp-build',['/usr/lib/llvm-21/bin/clang++','-std=c++17','-O2','-fPIC','-shared',*sorted((p/'emitted').glob('*.cpp')),'-lm','-o',p/'trajectories.so'])
 run('manual-R-oracle',['Rscript','--vanilla',p/'oracle.R',p])
 run('compiled-check',['python3',p/'check_compiled.py'])
 receipt['input_sha256_after']={str(x):sha(x) for x in files};assert before==receipt['input_sha256_after']
 receipt['status']='PASS';receipt['inputs_unchanged']=True
 receipt['artifacts']={str(p/n):sha(p/n) for n in ['trajectories.so','compiled-results.json','oracle-results.json']}
except Exception as error:receipt['status']='FAIL';receipt['error']=repr(error);raise
finally:
 (p/'compiled-receipt.json').write_text(json.dumps(receipt,indent=2)+'\n');print(json.dumps({'status':receipt['status'],'commands':receipt['commands']},indent=2))
