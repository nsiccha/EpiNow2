# Basis-input cut layout

The package generator no longer emits a full density cut that rebuilt the
data-only GP basis on every call. The density (`gp_staged`) and the seven
trajectory cuts take the basis that `gp_basis` prepares once per data set,
as native Stan does in `transformed data`.

`stage_gate.sh` staged this layout with RK 0.1.532 (`21238e52`), native
Enzyme `9b12ed29` and the recorded LLVM-CBE, built it with clang from the
optimised IR, and compiled the generated bridge and Rcpp exports against R's
and Rcpp's headers. `gate_basis_input.py` then compared it at the 354 retained
developer points with the accepted developer reference and with the same
RK/Enzyme generation in the earlier layout.

- **Density:** bit-identical to the earlier layout's staged density at all
  354 points. Against the accepted developer library, values are identical
  and gradients differ in the last bits at 191 points (maximum scaled error
  8.2e-14), exactly as RK 0.1.532 does in the earlier layout.
- **Trajectories:** all 2,478 calls (seven trajectories at 354 points) are
  bit-identical, in status, length and value, to the earlier trajectories
  that rebuilt the basis themselves.
- No nonzero status, repeat difference or input mutation.
- The generated C halves, from 49,954,289 to 24,862,095 bytes. The clang
  build from the optimised IR took 47 seconds with 425 MB peak memory and no
  warnings.

`receipt.json` records the summary, generated-file and tool hashes and the
run receipt. No package was installed and no fit or chain ran; the installed
package acceptance follows when the generation is adopted into `src/`. The
per-point results and the library are retained on gordito under
`~/scratch/kb-agent-artifacts/EpiNow2-rk/basis-input-layout/`.
