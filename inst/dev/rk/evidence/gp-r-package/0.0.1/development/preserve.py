from pathlib import Path
import datetime, hashlib, json, shutil, tarfile

p = Path(__file__).parent
d = Path('/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/gp-r-package-06lomu8')
d.mkdir()
sha = lambda x: hashlib.sha256(Path(x).read_bytes()).hexdigest()
source = json.loads((p/'final-source-validation/receipt.json').read_text())
binary = json.loads((p/'binary-isolated-final/receipt.json').read_text())
assert source['status'] == binary['status'] == 'PASS'
assert source['check_status_lines'] == ['Status: OK']
assert binary['exec_audit']['compiler_generator_attempts'] == []
assert len(binary['controls']['blocked_tools']) == 14
package = p/'rkgpeval'
current = {str(f.relative_to(package)): sha(f) for f in package.rglob('*') if f.is_file()}
assert current == source['source_sha256']
assert current['src/kernel.c'] == '9a581015fa4e8affe91097fa9f5226d408fda7a908660c6fbcc54ccfa1b84859'

def copyfile(src, rel):
    target = d/rel
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(src, target)
    assert sha(src) == sha(target)

for f in package.rglob('*'):
    if f.is_file(): copyfile(f, Path('source/rkgpeval')/f.relative_to(package))

for name in ['final-source-validation', 'binary-isolated-final',
             'source-validation', 'final-validation', 'binary-isolated']:
    src = p/name
    base = Path('acceptance' if name in ['final-source-validation', 'binary-isolated-final']
                else 'superseded')/name
    for f in src.rglob('*'):
        rel = f.relative_to(src)
        if not f.is_file() or rel.parts[0] == 'library': continue
        if len(rel.parts)>1 and rel.parts[0]=='rkgpeval.Rcheck' and rel.parts[1]=='rkgpeval': continue
        copyfile(f, base/rel)

review = p.parent/'gp-r-package-review'
for name in ['review.R', 'fixtures.R', 'boundary-review.json']:
    copyfile(review/name, Path('independent-review')/name)
for f in p.iterdir():
    if f.is_file() and f.suffix in ['.py', '.sh', '.log', '.json', '.md']:
        copyfile(f, Path('development')/f.name)

archive = d/'acceptance/final-source-validation'/Path(source['source_archive']['path']).name
assert sha(archive) == source['source_archive']['sha256']
archive_hashes = {}
with tarfile.open(archive) as t:
    for n, h in current.items():
        data = t.extractfile('rkgpeval/'+n).read()
        archive_hashes[n] = hashlib.sha256(data).hexdigest()
        if n == 'DESCRIPTION':
            assert data.startswith((package/n).read_bytes())
        else: assert archive_hashes[n] == h, n

summary = {
    'status': 'PASS',
    'preserved_utc': datetime.datetime.now(datetime.timezone.utc).isoformat(),
    'scope': 'Standalone developer R evaluator; Poisson path, q-active, original/full/staged plus data-only GP basis. No sampler, fits, chains, CRAN submission or whole EpiNow2 acceptance.',
    'unsupported_acceptance': 'NB2 gradients for this current artifact remain unaccepted; no new observation-family policy is imposed by the ABI binding.',
    'platform': 'Linux x86_64; R 4.5.2; GCC 15.2.0 using ordinary R GNU C17 compilation flags. This run establishes no native macOS/Windows acceptance.',
    'generation': 'Generated kernel.c and Rmath bridge are verbatim accepted inputs. Package validation compiles those C sources normally; it does not regenerate Julia/model source, run Enzyme/CBE, or recompile Stan.',
    'authoritative_source': 'source/rkgpeval and acceptance/final-source-validation/rkgpeval_0.0.1.tar.gz. Historical assemble.py and prepare_tests.py are not final-source reconstruction scripts.',
    'source_receipt': {'path': 'acceptance/final-source-validation/receipt.json', 'sha256': sha(d/'acceptance/final-source-validation/receipt.json')},
    'binary_receipt': {'path': 'acceptance/binary-isolated-final/receipt.json', 'sha256': sha(d/'acceptance/binary-isolated-final/receipt.json')},
    'source_archive': {'path': str(archive.relative_to(d)), 'sha256': sha(archive)},
    'binary_archive': {'path': 'acceptance/final-source-validation/'+Path(source['binary_archive']['path']).name, 'sha256': source['binary_archive']['sha256']},
    'source_files': current,
    'source_archive_files': archive_hashes,
    'source_archive_difference': 'Only DESCRIPTION differs: ordinary R CMD build appended Packaged/Author/Maintainer metadata.',
    'check_status': 'Status: OK (zero R CMD check errors, warnings and notes)',
    'numerical_checks': {'fixtures': 22, 'fixture_groups': 'original16 plus long6', 'cuts': ['original', 'full', 'staged'], 'same_buffer_repeated_evaluations_per_validation': 198, 'independent_boundary_assertions': 38, 'input_and_basis_bytes_preserved': True},
    'binary_isolation': {'network_namespace_separate': True, 'live_host_loopback_rejected': True, 'resolved_blocked_tools': 14, 'blocker_control_exit': 97, 'execve_events': binary['exec_audit']['events'], 'unique_programs': binary['exec_audit']['unique_programs'], 'compiler_generator_attempts': [], 'installed_shared_library_sha256': binary['installed_shared_library_sha256'], 'matches_source_built_stripped_library': True},
    'warnings': 'Full compiler/check logs retained. GCC emits one informational 128-byte vector ABI note in source compilation; R CMD check reports Status: OK.',
    'superseded_attempts': {
        'source-validation': 'Fixture rendering mistakenly retained numeric Inf as a string; failed before model evaluation. Corrected fixture in final archive.',
        'final-validation': 'All evaluator/boundary checks and examples passed; check had one NOTE for missing Rd descriptions. Descriptions added without interface/model changes.',
        'binary-isolated': 'bwrap setup failed creating /work under read-only /. No package executable ran. Final uses /tmp/work under private tmpfs; isolation unchanged.'
    },
    'compute_bounds': {
        'final_source': {'token': 'tok4', 'work_budget_seconds': 600, 'memory_gib': 6, 'min_host_available_gib': 10, 'reported_elapsed_seconds': 66.84, 'reported_peak_anon_gib': 0.52, 'reported_peak_total_gib': 0.55},
        'final_binary': {'token': 'tok1', 'work_budget_seconds': 300, 'memory_gib': 4, 'min_host_available_gib': 10, 'reported_elapsed_seconds': 2.38, 'reported_peak_anon_gib': 0.07, 'reported_peak_total_gib': 0.09}
    }
}
(d/'README.md').write_text('''# Standalone compiled GP evaluator evidence

`source/rkgpeval` and the complete source archive under `acceptance/final-source-validation` are authoritative. They include the unchanged generated C, reviewed registered `.Call` adapter, R API, documentation/examples, 22 fixtures, provenance and full attribution/license texts. Ordinary source installation needs the R C toolchain only. There are no generator executables or sampler exports.

Source installation and `R CMD check --no-manual --no-vignettes` passed on Linux x86_64, R 4.5.2, GCC 15.2.0. The final package check reports `Status: OK`. The stripped binary archive was installed into a fresh private library under a separate network namespace. A live host-loopback control failed from that namespace; 14 resolved compiler/generator executable blockers returned exit97; the 55-event execution audit recorded no compiler/generator attempt. The installed shared library matches the source-built stripped library byte for byte.

Both installations passed the existing original16+long6 fixtures, all three density/gradient cuts, 198 same-buffer repeated evaluations, and 38 independent boundary assertions. Numerical acceptance covers the Poisson path with q active. NB2 gradients for this artifact remain unaccepted; this binding adds no observation-family restriction. No fits/chains, Julia/model regeneration, Enzyme/CBE run or Stan recompilation occurred. Native macOS/Windows and a whole EpiNow2 installation are outside this result.

To rebuild, extract `acceptance/final-source-validation/rkgpeval_0.0.1.tar.gz`, create a private library, then run `R CMD INSTALL --build --strip --library=PATH rkgpeval_0.0.1.tar.gz`. Run `R CMD check --no-manual --no-vignettes rkgpeval_0.0.1.tar.gz`. Set `R_LIBS_USER=PATH` when running the preserved `source/rkgpeval/tests/evaluator.R` or independent `review.R rkgpeval REVIEW_DIRECTORY`. The installed help example loads a supplied fixture in a private environment, prepares its basis and evaluates the staged cut.

`development/assemble.py` and `development/prepare_tests.py` are historical scaffolding, not reproductions of the final source. They are unnecessary for installation. The accepted complete source tree/archive avoids any dependency on later scratch-only edits. Other development drivers retain original scratch paths for audit; the exact executed argv, environment/mount controls and output hashes are recorded in the acceptance receipts. Superseded attempts are retained and explicitly described in `receipt.json`.

`manifest.json` hashes every preserved payload file except itself and the summary receipt. Historical receipts retain their original paths; their outputs are copied here without rewriting them. The summary receipt links the current relative paths and hashes. Full compiler logs, R check/examples/test output, network/tool controls and execution audit are included.
''')
manifest = {str(f.relative_to(d)): sha(f) for f in d.rglob('*') if f.is_file()}
(d/'manifest.json').write_text(json.dumps(manifest, indent=2)+'\n')
summary['preservation'] = {'files': len(manifest), 'manifest_sha256': sha(d/'manifest.json'), 'all_copies_verified': True}
(d/'receipt.json').write_text(json.dumps(summary, indent=2)+'\n')
for n, h in manifest.items(): assert sha(d/n) == h, n
print(json.dumps({'directory': str(d), 'receipt_sha256': sha(d/'receipt.json'), 'manifest_sha256': sha(d/'manifest.json'), 'files': len(manifest)}, indent=2))
