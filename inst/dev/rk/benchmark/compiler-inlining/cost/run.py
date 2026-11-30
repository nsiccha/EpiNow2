import hashlib,json,os,pathlib,platform,shlex,shutil,subprocess,time,traceback
P=pathlib.Path(__file__).resolve().parent
ROOT=P.parents[1]
CBE=ROOT/'cran-toolchain/cbe-landed-bit-counts/llvm-cbe'
MODEL=ROOT/'epinow2-gp-default/primary_rt_delay.jl'
FIXTURES=ROOT/'epinow2-gp-default/fixtures.json'
SOURCES={'baseline':ROOT/'combined-next/gp-local-7ae408','inline':ROOT/'inline-next/gp'}
sha=lambda p:hashlib.sha256(pathlib.Path(p).read_bytes()).hexdigest()
commands=[]
def run(cmd,label):
 t=time.monotonic()
 with (P/(label+'.log')).open('w') as f:
  r=subprocess.run([str(c) for c in cmd],stdout=f,stderr=subprocess.STDOUT,timeout=180)
 commands.append({'argv':[str(c) for c in cmd],'exit_code':r.returncode,'elapsed_seconds':time.monotonic()-t,'log':label+'.log'})
 (P/'commands.json').write_text(json.dumps(commands,indent=2)+'\n')
 if r.returncode:raise RuntimeError(f'{label} failed: {r.returncode}')
 print(label,'exit',r.returncode,flush=True)
 return r
assert sha(CBE)=='f7ca46116c34a91f532dc01608858791583c442576396a8a565732e34f1d3319'
assert sha(MODEL)=='65f8fac82fdb575ab286a752da89aa89d10a054dc5272108f21046b5c08a7fd1'
inputs=[MODEL,FIXTURES,CBE,P/'gp_bridge.c',P/'benchmark.R',P/'run.py',P/'run.sh']
variants={}
for compiler,s in SOURCES.items():
 manifest=json.loads((s/'export/manifest.json').read_text())
 for name in ('optimized.ll','kernel.c'):
  assert sha(s/'export'/name)==manifest['artifacts'][name]
 inputs += [s/'emission.toml',s/'export/manifest.json',s/'export/optimized.ll',s/'export/kernel.c',s/'gp-llvm.so',s/'gp.so',s/'compiled-llvm-results.json',s/'compiled-results.json']
 for kind,lib in [('native','gp-llvm.so'),('oldCBE','gp.so')]:
  dest=P/f'{compiler}-{kind}.so';shutil.copyfile(s/lib,dest)
  evidence=json.loads((s/('compiled-llvm-results.json' if kind=='native' else 'compiled-results.json')).read_text())
  variants[f'{compiler}_{kind}']={'library':str(dest),'original_library':str(s/lib),'sha256':sha(dest),
   'existing_compile_command':evidence['command'],'existing_compiler':evidence['compiler']}
 # Insertion order keeps native/oldCBE/newCBE within each compiler.
 variants[f'{compiler}_newCBE']={'library':str(P/f'{compiler}-newCBE.so'),'optimized_IR':str(s/'export/optimized.ll')}
before={str(p):sha(p) for p in inputs}
receipt={'status':'RUNNING','model_sha256':sha(MODEL),'source_checksums_before':before,
 'host':platform.node(),'platform':platform.platform(),'affinity':sorted(os.sched_getaffinity(0)),
 'host_load_at_start':pathlib.Path('/proc/loadavg').read_text().strip(),
 'compiler':subprocess.check_output(['gcc','--version'],text=True).splitlines()[0],
 'CBE_provenance':json.loads((CBE.parent/'provenance.json').read_text()),
 'model_and_AD_recompiled':False,'kernel_C_or_IR_rewritten':False,'fits':False,'chains':0}
try:
 for compiler,s in SOURCES.items():
  c=P/f'{compiler}-newCBE.c';so=P/f'{compiler}-newCBE.so'
  run([CBE,s/'export/optimized.ll','-o',c],compiler+'-cbe')
  run(['gcc','-std=c17','-O2','-fPIC','-shared',c,'-lm','-o',so],compiler+'-gcc')
  variants[f'{compiler}_newCBE'].update(sha256=sha(so),C_sha256=sha(c))
 cppflags=shlex.split(subprocess.check_output(['R','CMD','config','--cppflags'],text=True))
 rhome=subprocess.check_output(['R','RHOME'],text=True).strip()
 run(['gcc','-std=c17','-O2','-fPIC','-shared',*cppflags,P/'gp_bridge.c','-L'+rhome+'/lib','-lR','-ldl','-lm','-o',P/'gp_bridge.so'],'bridge-gcc')
 config={'fixture_path':str(FIXTURES),'model_sha256':sha(MODEL),'variants':variants}
 (P/'inputs.json').write_text(json.dumps(config,indent=2)+'\n')
 run(['Rscript','--vanilla',P/'benchmark.R',P],'benchmark')
 results=json.loads((P/'results.json').read_text());assert results['status']=='PASS'
 receipt.update(status='PASS',rounds_completed=results['rounds_completed'],measured_elapsed_seconds=results['measured_elapsed_seconds'])
except BaseException as exc:
 receipt.update(status='FAIL',error=str(exc),traceback=traceback.format_exc())
 raise
finally:
 after={str(p):sha(p) for p in inputs}
 receipt.update(source_checksums_after=after,source_checksums_unchanged=before==after,
  host_load_at_end=pathlib.Path('/proc/loadavg').read_text().strip(),commands=commands,
  variants=variants,output_checksums={p.name:sha(p) for p in sorted(P.iterdir()) if p.is_file() and p.suffix in ('.bin','.c','.so','.json') and p.name!='receipt.json'})
 (P/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
 if before!=after:raise RuntimeError('source artifacts changed during benchmark')
print('PASS: source hashes unchanged; results and receipt written',flush=True)
