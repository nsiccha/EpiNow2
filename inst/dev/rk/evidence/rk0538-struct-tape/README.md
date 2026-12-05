# ReactiveKernels 0.1.538 struct-tape rule adapters on the prepared-normaliser layout

Diagnostic for the performance task, not a delivery candidate. Run on gordito
on 5 December 2026 under one compute token (`stage_count.sh a8c18613`, log
`~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0538-struct-tape.log`; outputs in
`~/scratch/kb-agent-artifacts/EpiNow2-rk/rk0538-struct-tape/`).

**Inputs.** Model `a8c18613`, generator at this branch. ReactiveKernels
0.1.538 is `93191f52`, whose C++ rule adapters return two or more scalar
residuals as a struct tape by value. Static Enzyme is `d446e665`: LLVM 21
plugin SHA-256 `5ee5821e…`, the floor RK 0.1.538 names. llvm-cbe is the same
as for RK 0.1.532 (`7066cb08…`). The baseline is the RK 0.1.532 / Enzyme
`9b12ed29` generation of the same layout
(`normaliser-input/rk532-normaliser-input-9b12ed29.so`). The control is the
same 0.1.538 emission with its 38 rule registrations removed, so Enzyme
differentiates the rule primals itself.

**Gates** (`gate_same_layout.py`, a copy of the normaliser-input gate in which
the old library also takes the prepared normaliser). At the 354 developer
points:
- old against itself (positive control): 354 values bit-identical, 0 gradient
  mismatches;
- RK 0.1.538: 354 values and all gradients and trajectories bit-identical to
  RK 0.1.532;
- no-registration control: values identical, 189 points with gradient bits
  that differ, scaled error at most 8.9e-14 against the developer reference.

**Allocation calls per gradient** (`alloc.json`; `alloc_sites.c` and
`sites.py` attribute them to functions, `sites-table.txt`):

| Fixture | malloc 0.1.532 | malloc 0.1.538 | malloc without registrations | in `augmented_gp_staged`: 0.1.538 / control |
| --- | --- | --- | --- | --- |
| `rep3_poisson_gp_off` | 157 | 158 | 135 | 130 / 107 |
| `gt2_rep2_nb2_matern32` | 171 | 171 | 148 | 139 / 116 |
| `all_composed_SE_length100_basis16` | 236 | 234 | 211 | 189 / 166 |
| `all_accumulated_SE_length100_basis16` | 276 | 276 | 253 | 225 / 202 |

The struct tape removes the adapters' own allocations: `rk_affine_logistic`'s
augmented adapter made 2 `malloc` calls per gradient on the 100-day fixtures
under 0.1.532 and makes 0 under 0.1.538. The emitted C has no `malloc(24)`
site left (22 under 0.1.532). The registered build still makes 23 more
`malloc` calls per gradient than the control on every fixture. All of them are
in Enzyme's augmented forward of the density, `augmented_gp_staged`, and the
count is the same under 0.1.532. They are therefore not the adapters' heap
tape, which earlier notes had assumed.
