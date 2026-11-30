from pathlib import Path
import hashlib,json,shutil,subprocess,time
out=Path(__file__).resolve().parent;parent=out.parent;core=parent.parent
domain=Path('/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/inst/dev/rk')
sources={'manual_raw.c':domain/'manual/epinow2_raw.c','manual_adapter.c':domain/'manual/epinow2_adapter.c','rk_raw.c':core/'cran-toolchain/smoke/rk-committed-c-export/kernel.c','rk_adapter.c':core/'r-package-smoke/rk-packed-adapter/epinow2_rk_adapter.c','model_api.h':domain/'generated/density/model_api.h','fixture.json':domain/'fixed_rt_fixture.json','stan_data.R':domain/'fixed_rt_stan_data.R','reference-results.json':parent/'results.json'}
records={}
for name,path in sources.items():
 shutil.copyfile(path,out/name);records[name]={'source':str(path),'sha256':hashlib.sha256(path.read_bytes()).hexdigest()}
builds=[]
for cc in ['gcc','clang-21']:
 for name in ['manual','rk']:
  library=name+'-'+cc+'.so'
  command=[cc,'-O2','-std=c17','-fPIC','-shared','-I'+str(out),str(out/(name+'_raw.c')),str(out/(name+'_adapter.c')),'-lm','-o',str(out/library)]
  start=time.monotonic();result=subprocess.run(command,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
  (out/(library+'.build.log')).write_bytes(result.stdout)
  builds.append({'compiler':cc,'compiler_version':subprocess.check_output([cc,'--version'],text=True).splitlines()[0],'model':name,'command':command,'exit_code':result.returncode,'build_seconds':time.monotonic()-start,'library':library})
  if result.returncode:raise RuntimeError((command,result.stdout.decode()))
  builds[-1]['library_sha256']=hashlib.sha256((out/library).read_bytes()).hexdigest()
paths=[parent/'bridge.so',parent/'bridge.c',parent/'stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/sourceCpp_2.so',parent/'stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/stan_native.cpp.R']
record={'input_sources':records,'builds':builds,'loaded_baseline':{str(p):hashlib.sha256(p.read_bytes()).hexdigest() for p in paths}}
(out/'builds.json').write_text(json.dumps(record,indent=2)+'\n')
print('Built unchanged manual and RK C exports with GCC/Clang; no Stan compilation.')
