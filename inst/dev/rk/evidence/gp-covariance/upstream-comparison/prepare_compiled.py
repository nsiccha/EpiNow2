"""Evaluate saved RK/ordinary-Enzyme artifact; no compilation or sampling."""
import ctypes as C
import hashlib
import json
import math
from pathlib import Path

out = Path(__file__).resolve().parent
src = out.parent
fixture_doc = json.loads((src / 'fixtures.json').read_text())
lib = C.CDLL(str(src / 'emitted/gp-llvm.so'))
f, i = C.c_double, C.c_int64
pf, pi = C.POINTER(f), C.POINTER(i)
signature = [pf,i,pi,i,pi,i,pf,i,i,i,f,f,f,i,f,i,f,i,pi,i,i,pf,i,f,C.c_bool,i,f,C.c_bool,i,f,f,f,f,C.c_bool,f,f,C.c_bool]
value = lib.gp_value
value.argtypes, value.restype = signature, f
grad = lib.gp_gradient
grad.argtypes, grad.restype = signature + [pf], None

def vector(x, kind):
    if not isinstance(x, list):
        x = [x]
    return (kind * len(x))(*x)

def evaluate(q, d):
    q = vector(q, f)
    cases, times = vector(d['cases'], i), vector(d['case_times'], i)
    gt, bps, report = vector(d['generation_pmf'], f), vector(d['breakpoints'], i), vector(d['reporting_pmf'], f)
    args = [q,len(q),cases,len(cases),times,len(times),gt,len(gt),d['n_time'],d['seeding_time'],d['rt_meanlog'],d['rt_sdlog'],d['initial_sd'],d['initial_window'],d['growth_tolerance'],d['growth_max_steps'],d['obs_weight'],d['bp_n'],bps,len(bps),d['n_centre'],report,len(report),d['bp_prior_sd'],d['gp_on'],d['gp_M'],d['gp_L'],d['gp_future_fixed'],d['gp_fixed_from'],d['alpha_prior_mean'],d['alpha_prior_sd'],d['rho_prior_meanlog'],d['rho_prior_sdlog'],d['gp_stationary'],float(d['rho_lower']),float(d['rho_upper']),d['gp_squared_exponential']]
    arrays = [q,cases,times,gt,bps,report]
    before = [bytes(a) for a in arrays]
    result = value(*args)
    dq = (f * len(q))()
    grad(*args, dq)
    assert math.isfinite(result) and all(math.isfinite(x) for x in dq)
    assert before == [bytes(a) for a in arrays]
    assert value(*args) == result
    return {'value': result, 'gradient': list(dq), 'input_preserved': True, 'repeated_value_identical': True}

groups = []
for fixture in fixture_doc['fixtures']:
    q = fixture['q']
    points = []
    # Same-data parameter changes distinguish constants omitted by Stan from
    # actual coordinate/Jacobian/density mismatches.
    for label, offsets in [('original', [0.0]*len(q)),
                           ('perturbed_a', [0.037, -0.081] + [0.051] + [0.019*(-1)**j for j in range(max(0,len(q)-3))]),
                           ('perturbed_b', [-0.059, 0.113] + [-0.043] + [0.027*(-1)**(j+1) for j in range(max(0,len(q)-3))])]:
        changed = [x + dx for x, dx in zip(q, offsets)]
        result = evaluate(changed, fixture['data'])
        points.append({'point': label, 'q': changed, 'compiled': result})
    groups.append({'name': fixture['name'], 'data': fixture['data'], 'points': points})
record = {'reference_commit': fixture_doc['source_commit'],
          'artifacts': {name: hashlib.sha256((src/name).read_bytes()).hexdigest()
                        for name in ['fixtures.json','emitted/compiled-llvm-results.json','emitted/gp-llvm.so','emitted/emission.toml','primary_rt_delay.jl','stan_data.R','reference.R']},
          'groups': groups}
(out/'compiled-points.json').write_text(json.dumps(record, indent=2)+'\n')
print('Prepared',sum(len(g['points']) for g in groups),'points across',len(groups),'fixtures; exact midpoint included, inputs preserved')
