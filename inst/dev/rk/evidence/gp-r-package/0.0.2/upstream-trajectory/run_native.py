from pathlib import Path
import json,subprocess,hashlib,resource,time
p=Path(__file__).resolve().parent;prep=json.loads((p/'preparation.json').read_text());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
files=[p/'primary.jl',p/'fixtures.jl',p/'fixtures.json',p/'emit_native.jl',p/'preparation.json',Path(prep['model_path']),Path(prep['environment'])/'Project.toml',Path(prep['environment'])/'Manifest.toml']
before={str(x):sha(x) for x in files};receipt={'status':'RUNNING','input_sha256_before':before,'limits':{'wall_seconds':360,'cpu_seconds':330,'address_space_bytes':8589934592},'model_equation_changes':0,'AD_runs':0,'CBE_runs':0,'fits':0,'chains':0}
cmd=['julia','--startup-file=no','--project='+prep['environment'],str(p/'emit_native.jl')]
def limits():
 resource.setrlimit(resource.RLIMIT_CPU,(330,330));resource.setrlimit(resource.RLIMIT_AS,(8589934592,8589934592))
start=time.monotonic()
try:
 with (p/'native.log').open('wb') as log:r=subprocess.run(cmd,cwd=p,stdout=log,stderr=subprocess.STDOUT,timeout=360,preexec_fn=limits)
 receipt['exit_code']=r.returncode;assert r.returncode==0,r.returncode
 receipt['input_sha256_after']={str(x):sha(x) for x in files};assert before==receipt['input_sha256_after']
 receipt['status']='PASS';receipt['inputs_unchanged']=True
except Exception as error:receipt['status']='FAIL';receipt['error']=repr(error);raise
finally:
 receipt['argv']=cmd;receipt['seconds']=time.monotonic()-start
 (p/'native-receipt.json').write_text(json.dumps(receipt,indent=2)+'\n');print(json.dumps(receipt,indent=2))
