# The emitted EpiNow2 model as WebAssembly, in Node and in browsers

> **Update (10 December 2026, todos `06a98n4` and `0hkp8b5`):** the local
> wasm32 build and harness glue from this diagnostic (`build_w32.sh`,
> `make_harness.py`, and `digamma.c`, together with `../../browser/model.mjs`)
> has been deleted after replacement by upstream ReactiveKernels' wasm32
> export (`benchmark/cpp_export/export.py --target wasm32-wasip1`),
> `cpp_wasm_bindings`, Boost.Math `digamma`, and ReactiveKernelMethods'
> `wasm_sources`/`runResumable` (see `../../browser/README.md`). `serve.py`
> and the dated diagnostic `results/` below remain for provenance.

Diagnostic for the browser question (brief `16yptc1`, todo `13z6nt3`), not a
delivery candidate. Run on gordito on 5 December 2026. No fits or chains.

**Input.** The staged prepared-normaliser generation (model `a8c18613`,
generator `74724488`, ReactiveKernels 0.1.532, static Enzyme `9b12ed29`
plugin SHA-256 `36090065…`). Points: the 354 accepted points of
`developer-fixed.json` (`normaliser-input/resume-inputs/`), serialised by
`make_harness.py`, which also generates `harness.c`: it binds a point to the
ABI and runs the density, its gradient and the seven trajectory cuts.

## Builds

| Build | From | Maths | Where it runs |
| --- | --- | --- | --- |
| `nat-pkg` | the exported C (`rk_kernel.c`, llvm-cbe `7066cb08…`), x86_64 | glibc, digamma = R's `Rf_digamma` (as the package) | native |
| `nat-olm` | the same C, x86_64 | openlibm 0.8.8, test `digamma.c` | native |
| `epinow2-w64.wasm` | the same C, `--target=wasm64-unknown-unknown` | openlibm 0.8.8 for wasm64, test `digamma.c`; `rt.c` allocator | Node, Chrome, Firefox |
| `epinow2-w32cpp.wasm` | the emitted **C++**, `build_w32.sh`: same commands as the staging with `--target=wasm32-wasip1`, same Enzyme pass and O2 pipeline, no llvm-cbe | openlibm 0.8.8 for wasm32, test `digamma.c`; wasi-libc 34 allocator | Node, Chrome, Firefox, WebKit |

The exported C itself cannot target wasm32: it keeps the x86_64 data layout,
and forcing `__LP64__` traps in `count_log_normaliser`. Building from the C++
gives wasm32 IR, with no change to ReactiveKernels. The sysroot is
`wasi-sysroot-34.0.tar.gz` (SHA-256 `9d813544…`, wasi-sdk 34 release).
Neither module imports anything. Sizes: wasm32 566 KB (169 KB gzip -9),
wasm64 748 KB (214 KB).

**One Enzyme defect, fixed in Enzyme `bd648461`.** Up to `d446e665`,
Enzyme's cache growth declares `realloc(ptr, i64)` on every target. On
wasm32, `size_t` is 32 bits, so wasm-ld replaces all 457 calls with traps. A
20-line reproducer shows the same declaration on i686 and armv7 and the trap
on wasm32 (`~/scratch/kb-agent-artifacts/EpiNow2-rk/enzyme-realloc-wasm32/`).
The fix landed on public `nsiccha/Enzyme` `dogfood` as `bd648461`, on top of
`d446e665`. It declares the size with the target's `size_t`. With a plugin
from before the fix, `build_w32.sh` stops, unless `RK_MEASURE_REALLOC_SHIM=1`
asks it to rename the calls to `realloc64_shim.c`'s wrapper. That only
reproduces the measurements below that used the shim. `build_w32.sh` also
writes `build.json` beside the module, recording what it was built from. Two compiler-rt 21.1.8 builtins (`ashlti3`, `lshrti3`) and
`fp_mode` complete the `long double` (fp128) helpers that `epinow2_r` needs.

## Results (`results/`)

**Density and gradient** (`compare-density.txt`, scaled error
`|x - y| / (1 + |y|)`):
- wasm64 is bit-identical to `nat-olm` at 354/354 points.
- wasm32 has identical values at all 354 points; its gradients agree within
  4.8e-15, and 122/354 points are bit-identical. It is compiled from wasm32 IR,
  not from the x86_64 C, so Enzyme's accumulation can differ in the last bit.
- Against the developer reference, both modules have the same error as
  `nat-olm`: 4.9e-15 (values), 2.9e-13 (gradients); openlibm, not
  WebAssembly, accounts for the difference from `nat-pkg` (8.2e-14).

**Trajectories** (`compare-trajectories.txt`): all seven cuts of both modules
are bit-identical to `nat-olm` at 354/354 points (66,795 values per build),
including `epinow2_r`'s `long double` check, which is fp128 on wasm. Against
`nat-pkg` they differ by at most 1.2e-14.

**ReactiveKernels 0.1.539** (`../rk0539-long-double/`), which removes `long
double`: its wasm32 build (Enzyme `d446e665`, 464 `realloc` calls renamed)
needs no fp128 helpers, is 560 KB (167 KB gzip -9), and its density, gradient
and trajectory outputs are byte-identical to the 0.1.532 module's.

**Enzyme's fix** (`enzyme-bd648461.txt`). It was measured before it landed,
with a plugin (SHA-256 `23cc32dc…`) built from `bd648461`, the same commit
that was then published. With it, all 464 cache-growth calls in the 0.1.539
build declare `realloc(ptr, i32)`. The module links without the shim, and
`wasm-ld` gives no warning. Its density, gradient and trajectory outputs are
byte-identical to the shimmed module's (354 points, 2,478 trajectory calls).
The browser page gives identical values and gradient bits in Chrome, Firefox
and WebKit.

**ReactiveKernels 0.1.541 with Enzyme `bd648461`** (`../rk0541-shared-slot/`).
This build (`ef5a46d6…`, 546 KB, 158 KB gzip -9) is the browser page's
module. Its density, gradient and trajectory outputs are byte-identical to
the 0.1.539 module's.

**Browsers** (`browsers.txt`, `run_browsers.sh`, `browser.html`,
`serve.py`): one page runs `core.mjs`, the same driver Node uses. Each
browser's density, gradient and trajectory output is byte-identical to
Node's run of the same module:
- Chrome for Testing 158 (headless shell): wasm32 and wasm64.
- Firefox 161 (headless): wasm32 and wasm64.
- WebKitGTK 2.52.6 MiniBrowser under Xvfb (WebKit/JavaScriptCore, Safari's
  engine family): wasm32 runs; wasm64 is refused with `Memory64 is not
  enabled`.

The stable Chrome 155 on this host never issued the page request in headless
mode (with or without its sandbox), so Chrome runs as Chrome for Testing's
headless shell (the same V8).

**Timing**, ns per gradient, median over rounds of the last in-process repeat.
Node runs are interleaved with the native builds (`timing-node.txt`, 7 rounds,
one-CPU token). Browser runs are 5 rounds after the check, in a separate run
(`timing-browsers.txt`), so their ratios to native carry more load noise.

| Point | native package | Node wasm32 | Node wasm64 | Chrome wasm32 | Firefox wasm32 | WebKit wasm32 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 24 `nb2_gp_off` (5 parameters) | 6,984 | 6,345 (0.91) | 7,206 (1.03) | 6,706 (0.96) | 6,219 (0.89) | 8,433 (1.21) |
| 102 `all_composed_SE_length100_basis16` (31) | 27,675 | 31,101 (1.12) | 32,213 (1.16) | 33,264 (1.20) | 33,570 (1.21) | 40,922 (1.48) |

In Node, the first repeat of a fresh module is 3–4.5× slower (V8's baseline
tier while the optimising tier compiles, on one CPU). In the browsers, timing
ran after the check had warmed the code.

Durable outputs (modules, all check and trajectory outputs, browser results,
the wasm32 IR): `~/scratch/kb-agent-artifacts/EpiNow2-rk/wasm-check/round2-20261205/`.
The first round (wasm64 only) is in `../` of that folder.
