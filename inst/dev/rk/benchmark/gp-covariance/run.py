"""Build only the thin timing bridge, then optionally run the bounded warm benchmark.
Requires the parent's successful integrated GP artifact receipt; never compiles Stan.
"""
import argparse, hashlib, json, shutil, subprocess, sys, tomllib
from pathlib import Path
p=Path(__file__).resolve().parent
root=p.parent.parent
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--acceptance-receipt',type=Path,required=True)
parser.add_argument('--ad-receipt',type=Path,required=True,help='Successful fresh GP compiled-LLVM-results.json or compiled-results.json')
parser.add_argument('--run',action='store_true')
parser.add_argument('--reuse-bridge',action='store_true')
options=parser.parse_args()
receipt=options.acceptance_receipt.resolve(strict=True)
gate=tomllib.loads(receipt.read_text())
assert gate['native_status']=='passed' and gate['native_assertions']==599
assert gate['native_fixture_count']==23 and len(gate['output_sha256'])==7
assert gate['model_sha256']=='65f8fac82fdb575ab286a752da89aa89d10a054dc5272108f21046b5c08a7fd1'
ad_receipt=options.ad_receipt.resolve(strict=True)
ad=json.loads(ad_receipt.read_text())
assert len(ad['fixtures'])==23
assert all(x['value_abs_error']<3e-10 and x['gradient_max_scaled_error']<2e-7
           and max(x['prediction_max_errors'].values())<3e-10 for x in ad['fixtures'])
def tested_hash(name):
    hits=[v for k,v in ad['artifacts'].items() if Path(k).name==name]
    assert len(hits)==1, f'unambiguous tested artifact required: {name}'
    return hits[0]
assert tested_hash('primary_rt_delay.jl')==gate['model_sha256']
assert tested_hash('epinow2_gp.cpp')==gate['output_sha256']['epinow2_gp']
# Historical byte identity is diagnostic only. The fresh source must have its own ordinary-AD receipt.
experiment=root/'epinow2-gp-covariance'
cache=p.parent/'stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325'
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
paths=[receipt,ad_receipt,experiment/'primary_rt_delay.jl',experiment/'emitted/gp-llvm.so',experiment/'emitted/emission.toml',experiment/'emitted/export/manifest.json',experiment/'upstream-comparison/results.json',experiment/'upstream-comparison/compiled-points.json',experiment/'upstream-comparison/receipt.json',experiment/'stan_data.R',cache/'sourceCpp_2.so',cache/'stan_native.cpp.R',cache/'stan_native.cpp',p.parent/'stan_model.hpp',p.parent/'stan-header-provenance.json',p/'gp_bridge.c',p/'benchmark.R',p/'abi-schema.json']
before={str(f):sha(f) for f in paths}
reference=json.loads((experiment/'upstream-comparison/compiled-points.json').read_text())
assert sha(experiment/'emitted/gp-llvm.so')==reference['artifacts']['emitted/gp-llvm.so']
assert sha(experiment/'primary_rt_delay.jl')==reference['artifacts']['primary_rt_delay.jl']
assert sha(experiment/'stan_data.R')==reference['artifacts']['stan_data.R']
header_provenance=json.loads((p.parent/'stan-header-provenance.json').read_text())
assert sha(p.parent/'stan_model.hpp')==header_provenance['header_sha256']
bridge=p/'gp_bridge.so'
commands=[]
if options.reuse_bridge:
    old=json.loads((p/'build-receipt.json').read_text())
    assert old['bridge_source_sha256']==sha(p/'gp_bridge.c')
    assert old['bridge_library_sha256']==sha(bridge)
else:
    assert not bridge.exists(), 'preserve existing bridge: use --reuse-bridge after checking its receipt'
    command=['R','CMD','SHLIB','gp_bridge.c','-o','gp_bridge.so','-ldl']
    commands.append(command)
    with (p/'bridge-build.log').open('w') as log:
        subprocess.run(command,cwd=p,stdout=log,stderr=subprocess.STDOUT,check=True)
    build={'scope':'Thin C timing bridge only; existing numerical LLVM/Stan libraries unchanged',
           'command':command,'bridge_source_sha256':sha(p/'gp_bridge.c'),
           'bridge_library_sha256':sha(bridge),'R_version':subprocess.check_output(['R','--version'],text=True).splitlines()[0]}
    (p/'build-receipt.json').write_text(json.dumps(build,indent=2)+'\n')
status='Bridge built; benchmark not requested'
if options.run:
    assert not (p/'results.json').exists(), 'preserve completed benchmark results'
    command=['Rscript','--vanilla',str(p/'benchmark.R'),str(p)]
    commands.append(command)
    with (p/'run.log').open('w') as log:
        subprocess.run(command,cwd=p,stdout=log,stderr=subprocess.STDOUT,check=True)
    status='Completed bounded benchmark'
after={str(f):sha(f) for f in paths}
assert before==after, 'an accepted input or script changed during the run'
record={'status':status,'integrated_GP_gate':str(receipt),'integrated_GP_commit':gate['emitter_commit'],'fresh_GP_AD_receipt':str(ad_receipt),
        'benchmark_RK_library_commit':'17e63f4878f6c8503dd06dd712770032e2671c8f',
        'benchmark_RK_scope':'Previously accepted shared SE/Matérn graph with runtime family choice, native LLVM through its exported C ABI. No exported-C backend claimed.',
        'Stan_recompiles':0,'fits':0,'chains':0,'commands':commands,
        'input_sha256_before_and_after':before,'bridge_sha256':sha(bridge),
        'artifacts':{f.name:sha(f) for f in p.iterdir() if f.is_file() and f.name!='receipt.json'}}
(p/'receipt.json').write_text(json.dumps(record,indent=2)+'\n')
print(status)
