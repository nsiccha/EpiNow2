# ReactiveKernels 0.1.539 (no long double) on the prepared-normaliser layout

Run on gordito on 5 December 2026 under one compute token
(`stage_gate.sh a8c18613`; log
`~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0539-long-double.log`; library,
full gate output and an archive of the staged emission in
`~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0539-long-double/`).

**Inputs.** Model `a8c18613`, generator at this branch, ReactiveKernels
0.1.539 at `d036f209` (merge of `eef19629`; checked float-to-integer
conversion in the source float type), static Enzyme `d446e665` (LLVM 21
plugin `5ee5821e…`), the same llvm-cbe as before (`7066cb08…`). Baseline: the
RK 0.1.532 / Enzyme `9b12ed29` generation of the same layout.

**Long double.** None is left: 0 lines with `x86_fp80`, `fp128` or
`ppc_fp128` in `primal.ll` or `optimized.ll`, and none with `long double` in
the exported C or the emitted C++ (RK 0.1.532's `primal.ll` had `x86_fp80` in
`epinow2_r`'s integer check).

**Gate** (`gate_same_layout.py` from `../rk0538-struct-tape/`;
`gate-rk539-summary.json`): at the 354 developer points, all values are
identical to RK 0.1.532 with 0 gradient bit mismatches, and all 2,478
trajectory calls (seven cuts, `epinow2_r` included) have the same status,
length and bits. The schema and the ABI header are identical to RK 0.1.532's.

**WebAssembly.** The wasm32 build of this emission (`../wasm/build_w32.sh`)
needs no fp128 helpers, and its density, gradient and trajectory outputs are
byte-identical to the RK 0.1.532 wasm32 module's (`../wasm/README.md`).
