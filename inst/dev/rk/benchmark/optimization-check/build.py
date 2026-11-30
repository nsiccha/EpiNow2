from pathlib import Path
import hashlib, json, subprocess, time

out = Path(__file__).resolve().parent
prior = out.parent / 'compiler-comparison-rpackage'
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
sources = [prior / 'rk_raw.c', prior / 'rk_adapter.c', prior / 'model_api.h']
expected = ['ab85b4af4835b7c52d15f953188f85051e80a4f7ffb65326b5c9a5d3aeaeab6c',
            '0b196447894cf2c58797bc03eeeadf24e7c1ec3afadd069335958eefc547613b']
assert [sha(p) for p in sources[:2]] == expected
record = {'inputs': {str(p): sha(p) for p in sources}, 'builds': []}
for name, cc, flags in [('clang_O3', 'clang-21', ['-O3']),
                        ('clang_O3_lto', 'clang-21', ['-O3', '-flto', '-fuse-ld=lld']),
                        ('gcc_O3', 'gcc', ['-O3']),
                        ('gcc_O3_lto', 'gcc', ['-O3', '-flto'])]:
    lib = out / (name + '.so')
    assert not lib.exists()
    cmd = [cc, '-std=c17', *flags, '-fPIC', '-shared', '-I'+str(prior),
           str(sources[0]), str(sources[1]), '-lm', '-o', str(lib)]
    start = time.monotonic()
    proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    (out / (name + '.log')).write_bytes(proc.stdout)
    entry = dict(name=name, command=cmd, exit_code=proc.returncode,
                 elapsed_seconds=time.monotonic()-start,
                 compiler=subprocess.check_output([cc, '--version'], text=True).splitlines()[0])
    record['builds'].append(entry)
    (out / 'builds.json').write_text(json.dumps(record, indent=2)+'\n')
    if proc.returncode:
        raise RuntimeError(f'{name} failed; inspect its complete log')
    entry['library_sha256'] = sha(lib)
assert all(sha(Path(p)) == value for p, value in record['inputs'].items())
(out / 'builds.json').write_text(json.dumps(record, indent=2)+'\n')
print('Built four strict-math optimization variants from unchanged source.')
