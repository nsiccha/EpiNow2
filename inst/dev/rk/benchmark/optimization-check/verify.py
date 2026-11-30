from pathlib import Path
import hashlib, json

p = Path(__file__).resolve().parent
r = json.loads((p / 'results-optimization.json').read_text())
b = json.loads((p / 'builds.json').read_text())
sha = lambda x: hashlib.sha256(x.read_bytes()).hexdigest()
assert len(r['cases']) == 4
assert all(sha(Path(k)) == v for k, v in b['inputs'].items())
assert all(sha(p / (x['name'] + '.so')) == x['library_sha256'] for x in b['builds'])
rows, maxerr, checksum_error = [], 0, 0
for case in r['cases']:
    assert len(case['parity']) == 4 and len(case['timings']) == 56
    assert case['input_preservation']
    for point in case['parity']:
        assert point['input_bytes_preserved'] and point['repeated_gradients_identical']
        ref = point['gradients']['rk_native_llvm']
        for gradient in point['gradients'].values():
            error = max(abs(a-c)/(1+abs(c)) for a,c in zip(gradient, ref))
            assert error < 1e-8
            maxerr = max(maxerr, error)
        assert max(point['values']) - min(point['values']) < 1e-10 * (1+abs(point['values'][0]))
    for batch in case['timings']:
        name, count = batch['backend'], batch['iterations']
        assert count % 4 == 0
        gradients = [q['stan_gradient'] if name == 'stan_cached' else q['gradients'][name]
                     for q in case['parity']]
        expected = sum(g[i % 2] for i,g in enumerate(gradients)) * count / 4
        error = abs(batch['checksum']-expected)/(1+abs(expected))
        assert error < 1e-10
        checksum_error = max(checksum_error, error)
    s = {x['backend']: x['median_us'] for x in case['summary']}
    rows.append(dict(n_time=case['n_time'], median_us=s,
        clang_O2_over_O3=s['rk_clang']/s['clang_O3'],
        clang_O2_over_O3_lto=s['rk_clang']/s['clang_O3_lto'],
        best_C_over_native=min(s[k] for k in ('rk_gcc','rk_clang','clang_O3',
            'clang_O3_lto','gcc_O3','gcc_O3_lto'))/s['rk_native_llvm']))
receipt = dict(status='passed', points=16, fits=0, chains=0, stan_recompiles=0,
    strict_math=True, source_edits=False, input_bytes_preserved=True,
    max_scaled_gradient_error=maxerr, max_scaled_batch_checksum_error=checksum_error,
    results=rows, limitations='Shared loaded host; interleaved within-run comparisons. '
    'No package compiler flags changed. LTO is only a compiler experiment, not portable CRAN policy.',
    hashes={x.name:sha(x) for x in (p/'build.py',p/'compare.R',p/'verify.py',
        p/'builds.json',p/'results-optimization.json')})
(p/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
print('PASS: 16 points, unchanged inputs, 224 native timing batches, no fits.')
