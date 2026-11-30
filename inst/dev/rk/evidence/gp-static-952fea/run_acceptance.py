from pathlib import Path
import hashlib,json,subprocess,time,traceback
p=Path(__file__).resolve().parent;a=p/'emitted';prep=json.loads((p/'preparation.json').read_text())
sha=lambda x:hashlib.sha256(x.read_bytes()).hexdigest()
assert sha(Path(prep['plugin']))==prep['plugin_sha256'];assert sha(Path(prep['CBE']))==prep['CBE_sha256']
for name,h in prep['numerical_cpp_sources_sha256'].items():assert sha(a/name)==h
assert 'enzyme_runtime_activity' not in (a/'enzyme-wrapper.cpp').read_text()
inputs=[p/'primary.jl',p/'original-primary.jl',p/'fixtures.json',p/'schema.json',p/'export.py',p/'check_compiled.py',p/'check_repeated.py',a/'enzyme-wrapper.cpp',a/'rmath-bridge.c',*[a/name for name in prep['numerical_cpp_sources_sha256']]]
before={str(x):sha(x) for x in inputs};record={'status':'RUNNING','activity':'static','plugin_sha256':prep['plugin_sha256'],'libEnzyme_commit':prep['libEnzyme_commit'],'commands':[],'fits':0,'chains':0}
def run(args,log,budget):
 command=['timeout','--kill-after=20s',str(budget),*[str(x) for x in args]];start=time.monotonic()
 with (p/log).open('w') as stream:res=subprocess.run(command,cwd=p,stdout=stream,stderr=subprocess.STDOUT)
 record['commands'].append({'argv':command,'exit_code':res.returncode,'elapsed_seconds':time.monotonic()-start,'log':log})
 (p/'commands.json').write_text(json.dumps(record['commands'],indent=2)+'\n')
 if res.returncode:raise RuntimeError(f'{log}: exit {res.returncode}; stop without retry or workaround')
try:
 run(['python3',p/'export.py',a/'enzyme-wrapper.cpp',a/'export','--clang','/usr/lib/llvm-21/bin/clang++','--opt','/usr/lib/llvm-21/bin/opt','--enzyme',prep['plugin'],'--cbe',prep['CBE']],'export.log',300)
 run(['/usr/lib/llvm-21/bin/clang','-O2','-fPIC','-I/usr/share/R/include','-c',a/'rmath-bridge.c','-o',a/'rmath-bridge.o'],'rmath-build.log',30)
 run(['/usr/lib/llvm-21/bin/clang++','-O2','-fPIC','-shared',a/'export/optimized.ll',a/'rmath-bridge.o','-L/usr/lib/R/lib','-lR','-lm','-o',a/'basis-llvm.so'],'llvm-build.log',90)
 run(['python3',p/'check_repeated.py','--library','basis-llvm.so','--output','compiled-llvm-receipt.json'],'llvm-acceptance.log',60)
 run(['gcc','-std=c17','-O2','-fPIC','-shared',a/'export/kernel.c',a/'rmath-bridge.o','-L/usr/lib/R/lib','-lR','-lm','-o',a/'basis-c.so'],'c-build.log',90)
 run(['python3',p/'check_repeated.py','--library','basis-c.so','--output','compiled-c-receipt.json'],'c-acceptance.log',60)
 record.update(status='PASS',compiler_commit=prep['compiler_commit'],model_sha256=prep['model_sha256'],fixture_count=16,backend_count=2,scope='Same frozen original/full/staged numerical C++ sources; q-only Poisson; static ordinary Enzyme; no native suite rerun')
 record['same_buffer_acceptance']={kind:json.loads((a/f'repeat-compiled-{kind}-receipt.json').read_text()) for kind in ['llvm','c']}
 record['mismatched_activity_diagnostics']=(a/'export/enzyme.log').read_text().count('Mismatched activity')
except BaseException as e:
 record.update(status='FAIL',error=str(e),traceback=traceback.format_exc());raise
finally:
 after={str(x):sha(x) for x in inputs};record['input_sha256_before_and_after']=before;record['inputs_unchanged']=before==after
 record['prior_runtime_artifacts_unchanged']=all(sha(Path(x))==h for x,h in prep['old_frozen_sha256'].items())
 record['artifacts']={str(x.relative_to(p)):sha(x) for x in sorted(a.rglob('*')) if x.is_file() and x.suffix in ['.json','.toml','.cpp','.c','.ll','.so','.o']}
 (p/'acceptance-receipt.json').write_text(json.dumps(record,indent=2)+'\n')
 if not record['inputs_unchanged'] or not record['prior_runtime_artifacts_unchanged']:raise RuntimeError('input or frozen runtime artifact changed')
print('PASS16 fixtures per backend, same-buffer repeat and recovery gates passed',flush=True)
