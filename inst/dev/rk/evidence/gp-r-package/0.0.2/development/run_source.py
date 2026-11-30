from pathlib import Path
import hashlib,json,subprocess,os,time,datetime,tarfile
p=Path(__file__).parent;package=p/'rkgpeval';out=p/'source-validation';out.mkdir();(out/'library').mkdir()
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
files={str(x.relative_to(package)):sha(x) for x in package.rglob('*') if x.is_file()}
r={'status':'RUNNING','started_utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'source_sha256':files,'commands':[],'model_or_AD_compilations':0,'fits':0,'chains':0}
def save():(out/'receipt.json').write_text(json.dumps(r,indent=2)+'\n')
def run(name,args,timeout=240):
 entry={'name':name,'argv':list(map(str,args))};r['commands'].append(entry);save();start=time.monotonic()
 env=dict(os.environ,R_LIBS_USER=str(out/'library'),R_PROFILE_USER='/dev/null',R_ENVIRON_USER='/dev/null')
 with (out/(name+'.log')).open('wb') as log:result=subprocess.run(args,cwd=out,stdout=log,stderr=subprocess.STDOUT,env=env,timeout=timeout)
 entry.update(exit_code=result.returncode,seconds=time.monotonic()-start,log_sha256=sha(out/(name+'.log')));save();result.check_returncode()
try:
 run('source-build',['R','CMD','build','--no-build-vignettes','--no-manual',str(package)])
 archive=out/'rkgpeval_0.0.2.tar.gz';assert archive.is_file()
 with tarfile.open(archive) as t:
  names=t.getnames();assert not any(n.endswith(('.o','.so','.dll','.dylib','.ll')) for n in names)
  assert all('/julia' not in n and '/llvm-cbe' not in n for n in names)
  assert hashlib.sha256(t.extractfile('rkgpeval/src/kernel.c').read()).hexdigest()==files['src/kernel.c']
 run('source-install',['R','CMD','INSTALL','--build','--strip','--library='+str(out/'library'),str(archive)])
 run('trajectories',['Rscript','--vanilla',str(package/'tests/trajectories.R')])
 run('independent-boundary',['Rscript','--vanilla',str(p.parent/'gp-r-package-review/review.R'),'rkgpeval',str(p.parent/'gp-r-package-review')])
 run('independent-trajectories',['Rscript','--vanilla',str(p.parent/'gp-trajectories-review/review.R'),'rkgpeval',str(p.parent/'gp-r-package-review')])
 run('package-check',['R','CMD','check','--no-manual','--no-vignettes',str(archive)],timeout=300)
 check=(out/'rkgpeval.Rcheck/00check.log').read_text();r['check_status_lines']=[x for x in check.splitlines() if x.startswith('Status:')]
 assert r['check_status_lines']==['Status: OK'],r['check_status_lines']
 binaries=list(out.glob('rkgpeval_*_R_*.tar.gz'));assert len(binaries)==1
 r['source_archive']={'path':str(archive),'sha256':sha(archive)};r['binary_archive']={'path':str(binaries[0]),'sha256':sha(binaries[0])}
 r['source_unchanged']=files=={str(x.relative_to(package)):sha(x) for x in package.rglob('*') if x.is_file()};assert r['source_unchanged']
 r['status']='PASS'
except BaseException as e:r.update(status='FAIL',error=repr(e));raise
finally:r['finished_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();save()
print(json.dumps({k:v for k,v in r.items() if k!='source_sha256'},indent=2))
