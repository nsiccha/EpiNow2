from pathlib import Path
import hashlib,json,subprocess,time

out=Path(__file__).resolve().parent
parent=out.parent
core=parent.parent
prior=parent/'compiler-comparison-rpackage'
export=core/'cran-toolchain/smoke/rk-committed-c-export'
ir=export/'optimized.ll'
adapter=core/'r-package-smoke/rk-packed-adapter/epinow2_rk_adapter.c'
library=parent/'native-llvm.so'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
assert sha(ir)=='1f2585b4bb31952db5f52750fb78065a3b4ea00468e9f0ed5b8ce0a55bff901a'
assert sha(adapter)=='0b196447894cf2c58797bc03eeeadf24e7c1ec3afadd069335958eefc547613b'
assert sha(export/'kernel.c')=='ab85b4af4835b7c52d15f953188f85051e80a4f7ffb65326b5c9a5d3aeaeab6c'
assert not library.exists(), 'Do not overwrite any existing native LLVM benchmark library'
prior_builds=json.loads((prior/'builds.json').read_text())
for b in prior_builds['builds']:
 if b['model']=='rk':assert sha(prior/b['library'])==b['library_sha256']
assert sha(prior/'rk_adapter.c')==sha(adapter)
assert sha(prior/'rk_raw.c')==sha(export/'kernel.c')
sources=[ir,adapter,prior/'model_api.h',export/'manifest.json',export/'kernel.c',prior/'fixture.json',prior/'stan_data.R',prior/'reference-results.json',prior/'rk-gcc.so',prior/'rk-clang-21.so',prior/'builds.json',parent/'bridge.so',parent/'bridge.c',parent/'stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/sourceCpp_2.so',parent/'stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/stan_native.cpp.R']
record={'inputs':{str(p):sha(p) for p in sources},'compiler_version':subprocess.check_output(['clang-21','--version'],text=True),'commands':[],'existing_c_builds':prior_builds}
def run(command,name):
 start=time.monotonic()
 p=subprocess.run(command,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
 (out/(name+'.log')).write_bytes(p.stdout)
 record['commands'].append({'command':command,'exit_code':p.returncode,'elapsed_seconds':time.monotonic()-start,'log':name+'.log'})
 return p
for command,name in [(['clang-21','-O2','-fPIC','-c',str(ir),'-o',str(out/'kernel.o')],'compile-ir'),(['clang-21','-O2','-std=c17','-fPIC','-I'+str(prior),'-c',str(adapter),'-o',str(out/'adapter.o')],'compile-adapter')]:
 p=run(command,name)
 if p.returncode:raise RuntimeError(p.stdout.decode())
undefined=subprocess.check_output(['nm','-u',str(out/'kernel.o'),str(out/'adapter.o')],text=True)
(out/'objects-undefined.txt').write_text(undefined)
command=['clang-21','-shared','-Wl,-z,defs',str(out/'kernel.o'),str(out/'adapter.o'),'-lm','-o',str(library)]
p=run(command,'link-libc-libm')
if p.returncode:
 assert '__gxx_personality_v0' in p.stdout.decode(),p.stdout.decode()
 command.insert(-2,'-lstdc++')
 p=run(command,'link-cxx-personality')
 if p.returncode:raise RuntimeError(p.stdout.decode())
record['native_llvm_sha256']=sha(library)
record['native_llvm_path']=str(library)
record['objects']={str(p):sha(p) for p in [out/'kernel.o',out/'adapter.o']}
for cmd,name in [(['nm','-u',str(library)],'native-undefined.txt'),(['readelf','-d',str(library)],'native-dynamic.txt')]:
 (out/name).write_text(subprocess.check_output(cmd,text=True))
assert all(sha(Path(p))==expected for p,expected in record['inputs'].items())
(out/'builds.json').write_text(json.dumps(record,indent=2)+'\n')
print('Built exact optimized LLVM IR with unchanged bounded C adapter; source and prior library hashes preserved.')
print((out/'native-dynamic.txt').read_text())
