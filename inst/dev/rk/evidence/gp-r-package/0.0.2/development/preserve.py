from pathlib import Path
import datetime, hashlib, json, shutil, tarfile

p = Path(__file__).parent
d = Path('/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/gp-r-package-trajectories-0oxum7g')
d.mkdir()
sha = lambda x: hashlib.sha256(Path(x).read_bytes()).hexdigest()
source = json.loads((p/'source-validation/receipt.json').read_text())
binary = json.loads((p/'binary-validation/receipt.json').read_text())
assert source['status'] == binary['status'] == 'PASS'
assert source['check_status_lines'] == ['Status: OK']
assert not binary['exec_audit']['compiler_generator_attempts']
package = p/'rkgpeval'
current = {str(f.relative_to(package)): sha(f) for f in package.rglob('*') if f.is_file()}
assert current == source['source_sha256']
baseline = json.loads((p/'baseline.json').read_text())
old = Path(baseline['baseline_artifact'])
for n, h in baseline['baseline_files'].items(): assert sha(old/'source/rkgpeval'/n) == h
for n in ['src/kernel.c', 'src/rmath_bridge.c', 'src/model_abi.h', 'R/evaluate.R', 'inst/test-data/fixtures.R']:
    assert current[n] == baseline['baseline_files'][n], n
worker = p.parent/'gp-trajectories'
for name in ['R', 'infections', 'reports']:
    n = 'epinow2_'+name+'.cpp'
    assert sha(worker/'emitted'/n) == current['src/'+n]

def copyfile(src, rel):
    target = d/rel
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(src, target)
    assert sha(src) == sha(target)

for f in package.rglob('*'):
    if f.is_file(): copyfile(f, Path('source/rkgpeval')/f.relative_to(package))
for name in ['source-validation', 'binary-validation']:
    src = p/name
    for f in src.rglob('*'):
        rel = f.relative_to(src)
        if not f.is_file() or rel.parts[0] == 'library': continue
        if len(rel.parts)>1 and rel.parts[0]=='rkgpeval.Rcheck' and rel.parts[1]=='rkgpeval': continue
        copyfile(f, Path('acceptance')/name/rel)
for name in ['review.R', 'boundary-review.json']:
    copyfile(p.parent/'gp-trajectories-review'/name, Path('independent-review/trajectories')/name)
for name in ['review.R', 'fixtures.R', 'boundary-review.json']:
    copyfile(p.parent/'gp-r-package-review'/name, Path('independent-review/evaluator')/name)
for name in ['receipt.json', 'compiled-results.json', 'oracle-results.json',
             'historical-reference.R', 'oracle.R', 'check_compiled.py',
             'run_compiled.py', 'emit_native.jl', 'run_native.py',
             'native.log', 'cpp-build.log', 'native-code.txt']:
    copyfile(worker/name, Path('upstream-trajectory')/name)
for f in p.iterdir():
    if f.is_file() and f.suffix in ['.py', '.sh', '.log', '.json', '.md']:
        copyfile(f, Path('development')/f.name)

archive = d/'acceptance/source-validation'/Path(source['source_archive']['path']).name
assert sha(archive) == source['source_archive']['sha256']
archive_hashes = {}
with tarfile.open(archive) as t:
    for n, h in current.items():
        data = t.extractfile('rkgpeval/'+n).read()
        archive_hashes[n] = hashlib.sha256(data).hexdigest()
        if n == 'DESCRIPTION': assert data.startswith((package/n).read_bytes())
        else: assert archive_hashes[n] == h, n

summary = {
    'status': 'PASS',
    'preserved_utc': datetime.datetime.now(datetime.timezone.utc).isoformat(),
    'scope': 'Standalone developer rkgpeval0.0.2 adds deterministic R, infections, expected_reports outputs from unchanged model8277d46c. No sampler, fits, chains, CRAN submission or whole EpiNow2 acceptance.',
    'baseline_preserved': baseline,
    'model_sha256': current['inst/provenance/primary.jl'],
    'trajectory_compiler_commit': 'cec2f75896841d9ef62f6d68096d7b94f5884537',
    'upstream_trajectory_receipt': {'path': 'upstream-trajectory/receipt.json', 'sha256': sha(d/'upstream-trajectory/receipt.json')},
    'generation': 'Exact worker-generated portable C++ trajectories and prior accepted C density/gradient are compiled by ordinary R C17/C++17 toolchains. This package run does not regenerate Julia/model source, run Enzyme/CBE, or recompile Stan.',
    'trajectory_inputs': json.loads((p/'trajectory-schema-used.json').read_text()),
    'output_indexing': {'R': 'Model days1..n_time', 'infections': 'Length seeding_time+n_time; first seeding_time entries cover relative days1-seeding_time..0, remainder model days1..n_time', 'expected_reports': 'Model days1..n_time; deterministic reporting-delay transformation'},
    'source_receipt': {'path': 'acceptance/source-validation/receipt.json', 'sha256': sha(d/'acceptance/source-validation/receipt.json')},
    'binary_receipt': {'path': 'acceptance/binary-validation/receipt.json', 'sha256': sha(d/'acceptance/binary-validation/receipt.json')},
    'source_archive': {'path': str(archive.relative_to(d)), 'sha256': sha(archive)},
    'binary_archive': {'path': 'acceptance/source-validation/'+Path(source['binary_archive']['path']).name, 'sha256': source['binary_archive']['sha256']},
    'source_files': current,
    'source_archive_files': archive_hashes,
    'source_archive_difference': 'Only DESCRIPTION differs: ordinary R CMD build appended Packaged/Author/Maintainer metadata.',
    'check_status': 'Status: OK (zero R CMD check errors, warnings and notes)',
    'validation_logs': {
        'trajectory_fixtures': (p/'source-validation/trajectories.log').read_text().strip(),
        'trajectory_boundary': (p/'source-validation/independent-trajectories.log').read_text().strip(),
        'existing_evaluator_boundary': (p/'source-validation/independent-boundary.log').read_text().strip(),
        'binary_trajectory_fixtures': (p/'binary-validation/trajectories.log').read_text().strip(),
        'binary_existing_evaluator': (p/'binary-validation/fixtures.log').read_text().strip()
    },
    'binary_isolation': {'separate_network_namespace': True, 'live_host_loopback_rejected': True, 'resolved_blocked_tools': len(binary['controls']['blocked_tools']), 'blocker_control_exit': 97, 'execve_events': binary['exec_audit']['events'], 'unique_programs': binary['exec_audit']['unique_programs'], 'compiler_generator_attempts': [], 'installed_shared_library_sha256': binary['installed_shared_library_sha256'], 'matches_source_built_stripped_library': True},
    'acceptance_limits': 'Linux x86_64/R4.5.2/GCC15.2 only. Existing density/gradient numerical acceptance remains Poisson/q-active; current NB2 gradients remain unaccepted. Trajectory WANTs do not depend on observation-family or prior-only recipes. No native macOS/Windows, sampler, or whole EpiNow2 acceptance.',
    'compute_bounds': json.loads((p/'compute-bounds.json').read_text()),
    'warnings': 'Full compiler/check logs retained without suppression. Source compilation emits the existing generated-C vector ABI note; see logs for exact diagnostics.'
}
(d/'README.md').write_text('''# Deterministic trajectories in the developer R evaluator

`rkgpeval`0.0.2 adds `gp_trajectories(q, data)`, returning named `R`, `infections`, and `expected_reports` vectors. The three numerical C++ files are exact public output queries of maintained model8277d46c, generated with pinned compilercec2. The adapter contains only scalar/pointer marshalling and status/allocation handling. It reads the shared19-input dependency set (q and18data fields); likelihood/prior-only fields may be omitted and are not coerced. Existing density/gradient C, CBE header, Rmath binding and evaluate.R remain unchanged.

R and expected reports cover model days1..n_time. Infections contains seeding_time+n_time entries: seed-history days1-seeding_time..0, followed by model days1..n_time. These are deterministic trajectories, not predictive draws or fitted summaries.

The complete `source/rkgpeval` tree and source archive under `acceptance/source-validation` are authoritative, self-contained package sources. Ordinary source installation needs C17/C++17 compilers and base R, with no Julia, LLVM, Enzyme or generator executable. Historical development scripts are retained for audit and are not a reconstruction requirement. The previous0.0.1 artifact bundle remains unchanged.

Source installation and `R CMD check --no-manual --no-vignettes` passed on Linuxx86_64/R4.5.2/GCC15.2. The stripped binary was installed into a fresh private library with a read-only host filesystem, separate network namespace, live-loopback negative control, positive compiler/generator blockers and execution audit. Both installations passed trajectory fixtures and independent boundary checks, including dependency omission, prior-only q[3] NaN, inactive GP settings, recovery after short q/breakpoints, output indexing/ownership and empty-delay identity. Existing evaluator tests also pass. Exact counts/errors, logs, commands and hashes are in receipt.json and its linked acceptance receipts.

To rebuild, create a private library and run `R CMD INSTALL --build --strip --library=PATH acceptance/source-validation/rkgpeval_0.0.2.tar.gz`. Run `R CMD check --no-manual --no-vignettes` on that archive. Set `R_LIBS_USER=PATH` when running the preserved tests. Installed help includes a runnable fixture example. No generated sources need modification.

This establishes a developer evaluator increment only. No sampler/fits/chains, new AD/CBE run, Stan recompilation, CRAN submission or native macOS/Windows check occurred. Existing current-model NB2 gradients remain unaccepted. The model worker's native/direct-C++ oracle evidence is separately pinned in inst/provenance/trajectories; it is not represented as a new full-Stan transformed-output comparison.

manifest.json hashes all preserved payload files except itself and the summary receipt. Historical receipts retain their original paths; the summary maps the final relative paths and hashes. Complete source and binary archives, generated sources, fixtures, licenses, compiler/check warnings and isolation audit are retained.
''')
manifest = {str(f.relative_to(d)): sha(f) for f in d.rglob('*') if f.is_file()}
(d/'manifest.json').write_text(json.dumps(manifest, indent=2)+'\n')
summary['preservation'] = {'files': len(manifest), 'manifest_sha256': sha(d/'manifest.json'), 'all_copies_verified': True}
(d/'receipt.json').write_text(json.dumps(summary, indent=2)+'\n')
for n, h in manifest.items(): assert sha(d/n) == h, n
print(json.dumps({'directory': str(d), 'receipt_sha256': sha(d/'receipt.json'), 'manifest_sha256': sha(d/'manifest.json'), 'files': len(manifest)}, indent=2))
