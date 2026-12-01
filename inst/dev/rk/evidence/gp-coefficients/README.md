# GP coefficients formed once

A speed change to the shared model, `../../generated/primary.jl`, found by the
gradient attribution against native Stan (todo `04ezv8o`). The GP draw
multiplied basis × spectral density × weight for every basis term and day, so
Enzyme's reverse pass accumulated two adjoints per term: at 100 days with 16
basis functions, 1,600 terms. Upstream's `update_gp` forms
`PHI * (diagSPD .* eta)`. The model now forms the 16 coefficients
`gp_spectral[j] * eta[j]` once (`gp_coefficients`) and sums
`basis × coefficient`, which leaves one adjoint per term.

Only the order of floating-point operations changes, so the model is accepted
by tolerance against every accepted result instead of bit for bit (`gate.sh`).
No fits or chains.

## Result: pass

- **Native Julia** (`native-check.log`): against the previous model
  (`09e9770a`, delays stage 4) at the 150 accepted points (30 combined NB2/GP,
  57 observation, 63 delay), every value is within 1.6e-16 scaled, and 149 are
  identical.
- **Native LLVM** with libEnzyme `71799732` (`llvm-results.json`,
  `receipt.json`): the 63 delay-stage-4 reference points pass every check of
  the delay increment. Density is within 2.3e-12 of the oracle, the gradient
  within 2.4e-8 (scaled) of finite differences, and Stan's raw gradient
  differences are explained by the growth attribution to 3.6e-8. Repeats,
  input preservation, malformed-input refusal and recovery also pass.
- **Against the saved accepted outputs** at all 150 points: values within
  3.2e-16 and gradients within 7.5e-15 (scaled); the 30 with the GP off are
  bit-identical.
- **Portable C:** GCC and Clang are bit-identical to native LLVM at all 63
  points. GCC prints no warnings.

The timing against Stan, before and after, is recorded separately.

## Reproduce

```sh
bash inst/dev/rk/evidence/gp-coefficients/gate.sh .cache/rk/gp-coefficients/run
```

The full run, including the emitted C++, IR, `kernel.c` and libraries, is in
`~/scratch/kb-agent-artifacts/EpiNow2-rk/gp-coefficients/`.
