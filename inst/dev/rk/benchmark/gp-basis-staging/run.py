"""Build thin host glue and benchmark existing accepted numerical libraries only."""
from pathlib import Path
import hashlib,json,subprocess
p=Path(__file__).resolve().parent;prototype=p.parent;root=prototype.parent
experiment=root/'epinow2-gp-covariance';cache=root/'gradient-benchmark/stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325'
sha=lambda x:hashlib.sha256(x.read_bytes()).hexdigest()
acceptance=json.loads((prototype/'emitted/compiled-receipt.json').read_text());assert acceptance['status']=='PASS' and len(acceptance['fixtures'])==16
library=prototype/'emitted/basis-llvm.so';assert sha(library)==acceptance['artifacts']['emitted/basis-llvm.so']
assert sha(prototype/'primary.jl')==acceptance['model_sha256']
paths=[prototype/'receipt.json',prototype/'primary.jl',prototype/'original-primary.jl',prototype/'basis.patch',prototype/'emitted/compiled-receipt.json',prototype/'emitted/native-receipt.json',prototype/'emitted/export/manifest.json',prototype/'emitted/export/optimized.ll',prototype/'emitted/rmath-link-provenance.json',library,experiment/'upstream-comparison/results.json',experiment/'upstream-comparison/compiled-points.json',experiment/'upstream-comparison/receipt.json',experiment/'stan_data.R',cache/'sourceCpp_2.so',cache/'stan_native.cpp.R',cache/'stan_native.cpp',root/'gradient-benchmark/stan_model.hpp',root/'gradient-benchmark/stan-header-provenance.json',p/'gp_bridge.c',p/'benchmark.R',p/'abi-schema.json',p/'make_bridge.py',p/'run.py']
before={str(f):sha(f) for f in paths}
reference=json.loads((experiment/'upstream-comparison/compiled-points.json').read_text());assert sha(experiment/'stan_data.R')==reference['artifacts']['stan_data.R']
header=json.loads((root/'gradient-benchmark/stan-header-provenance.json').read_text());assert sha(root/'gradient-benchmark/stan_model.hpp')==header['header_sha256']
bridge=p/'gp_bridge.so';assert not bridge.exists() and not (p/'results.json').exists(),'Preserve existing run; do not overwrite evidence'
commands=[['R','CMD','SHLIB','gp_bridge.c','-o','gp_bridge.so','-ldl'],['Rscript','--vanilla',str(p/'benchmark.R'),str(p)]]
for command,log in zip(commands,['build.log','run.log']):
 with (p/log).open('w') as stream:subprocess.run(command,cwd=p,stdout=stream,stderr=subprocess.STDOUT,check=True)
after={str(f):sha(f) for f in paths};assert before==after,'Accepted input or script changed during run'
result=json.loads((p/'results.json').read_text())
record={'status':'PASS matched-preprocessing benchmark','compiler_commit':acceptance['compiler_commit'],'model_sha256':acceptance['model_sha256'],'commands':commands,'model_recompiles':0,'Stan_recompiles':0,'fits':0,'chains':0,'measured_elapsed_seconds':result['measured_elapsed_seconds'],'input_sha256_before_and_after':before,'bridge_sha256':sha(bridge),'results_sha256':sha(p/'results.json'),'scope':'Existing original/full/staged ordinary-Enzyme library and cached native full Stan; only C host batching/binding glue compiled. Preparation timed separately; raw gradients retained.'}
(p/'receipt.json').write_text(json.dumps(record,indent=2)+'\n')
print('PASS',result['measured_elapsed_seconds'],'measured seconds,',result['rounds_completed'],'randomized rounds')
print((p/'run.log').read_text())
