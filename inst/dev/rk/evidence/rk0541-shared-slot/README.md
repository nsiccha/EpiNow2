# ReactiveKernels 0.1.541: one shared rule result slot per type

This is the reporter's check of snag `registered-rules-b741a924` after its fix
landed (decision `1ws5995`). It is a diagnostic, not a delivery. It ran on
gordito on 5 December 2026 under one compute token for 1,118 s
(`stage_gate_count.sh a8c18613`). The log is
`~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0541-shared-slot.log`, and the
outputs are in `~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0541-shared-slot/`.

**Inputs:**
- ReactiveKernels 0.1.541: merge `cdacb9df`, reviewed tip `c2ae322b`; laws
  0.1.23.
- Static Enzyme `d446e665` (plugin SHA-256 `5ee5821e…`) and the same llvm-cbe
  as for 0.1.532–0.1.539.
- Model `a8c18613`, re-emitted from the model sources. RK's own check had used a
  text rewrite of our 0.1.538 emission instead.

**Emission:**
- The schema and ABI are identical to 0.1.532's.
- All 38 rule registrations are kept.
- There are 9 shared result-slot declarations and no per-call slots
  (`rk_rule_result_<n>`) left.
- No `long double` remains.

**Gate** (`gate-rk541-summary.json`, `../rk0538-struct-tape/gate_same_layout.py`),
against the RK 0.1.532 / Enzyme `9b12ed29` generation at the 354 developer
points:
- values identical at all 354 points;
- 0 gradient bit mismatches;
- all 2,478 trajectory calls bit-identical;
- no status failures, repeat failures or input mutations.

**Allocation calls per gradient** (`alloc.json`, LD_PRELOAD counter):

| Fixture | 0.1.532 | 0.1.539 | 0.1.541 | 0.1.538 without registrations |
| --- | ---: | ---: | ---: | ---: |
| `rep3_poisson_gp_off` | 157 | 158 | 133 | 135 |
| `gt2_rep2_nb2_matern32` | 171 | 171 | 146 | 148 |
| `all_composed_SE_length100_basis16` | 236 | 234 | 209 | 211 |
| `all_accumulated_SE_length100_basis16` | 276 | 276 | 251 | 253 |

These match RK's figures exactly: 25 `malloc` calls per gradient fewer than
0.1.539, and 2 fewer than the no-registration control. `calloc`, `realloc`
and their sizes are unchanged from 0.1.539. Timing was not measured; the host
load was about 18–21 on 16 cores.

**Enzyme's landed `realloc` fix** (`bd648461`, on `d446e665`) leaves this
native build unchanged. Re-running the staging's Enzyme pass and O2 on its
`primal.ll` with the `bd648461` plugin (SHA-256 `23cc32dc…`) gives
`enzyme.ll` and `optimized.ll` identical to the staged ones, apart from the
ModuleID line. On x86_64, `size_t` is already 64 bits. The package can take
`bd648461` without staging again.

The staged output is in `.cache/rk/package-integration/rk0541/`. Its durable
archive is `~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0541-shared-slot/staged-normaliser-input.tar.zst`
(SHA-256 `bc9be299…`).
