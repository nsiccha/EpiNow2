# Combined GP, breakpoint, delay and NB2 gradients

Before this run, the accepted gradients covered the parts of the shared model
separately:
- GP, breakpoints and reporting delay with Poisson observations
  (`../gp-static-portable-c/`);
- fixed-dispersion NB2 with the GP and breakpoints switched off and no delay
  (`../../nb2/`).

No earlier point combined NB2 with any of the others. This run checks the
combination through the unchanged model `../../generated/primary.jl`
(`8277d46c`). It reuses the frozen C++ output queries from compiler `cec2f758`
(original, full, staged and basis) and the static Enzyme wrapper. Only `q` is
active: the log mean Rt, initial infections, breakpoint and GP coordinates.
Dispersion and all other data are constant. The toolchain is:
- libEnzyme `404f3acb` (plugin `4354bd1a`);
- the six-patch LLVM-CBE `c2a0d305`;
- LLVM 21 and GCC 15.2.

## Points

There are 10 configurations with 3 parameter points each, 30 points in all.
They are built from existing GP fixtures (`../gp-covariance/fixtures.json`):

| Configuration | Family (dispersion) | GP | Breakpoints | Delay length | Days |
|---|---|---|---|---|---|
| `nb2_stationary_matern32` | NB2 (0.25) | Matérn 3/2, 4 basis | 2 | 3 | 15 |
| `nb2_SE_stationary` | NB2 (0.25) | squared exponential | 2 | 3 | 15 |
| `nb2_nonstationary_hold` | NB2 (0.25) | nonstationary, held forecast | 2 | 3 | 15 |
| `nb2_default_GP_phi4` | NB2 (0.5) | nonstationary, bounded length scale | 2 | 3 | 15 |
| `nb2_weighted_more_basis` | NB2 (0.25), weight 0.4 | 12 basis | 2 | 3 | 15 |
| `nb2_extended_held_forecast` | NB2 (0.25) | held forecast | 2 | 3 | 30 |
| `nb2_SE_length100_basis16_phi100` | NB2 (0.1) | squared exponential, 16 basis | 2 | 3 | 100 |
| `nb2_empty_observations` | NB2 (0.25), no observations | Matérn 3/2 | 2 | 3 | 15 |
| `nb2_gp_off` | NB2 (0.25) | off | 2 | 3 | 15 |
| `poisson_control_stationary_matern32` | Poisson | Matérn 3/2 | 2 | 3 | 15 |

## References (`make_reference.R`)

- **Oracle.** The existing GP oracle (`../gp-covariance/reference.R`) supplies
  the latent trajectory and priors. NB2 adds R's `dnbinom` with
  `phi = 1 / dispersion^2`, the same law as `../../nb2/reference.R`. Gradients
  are fourth-order central differences of that oracle.
- **Full Stan.** The cached upstream model is evaluated with zero chains. Its
  data mapping is the GP mapping plus the fixed reporting-overdispersion
  parameter of the NB2 mapping. The coordinate permutation is checked by
  perturbation.
  - Stan and the oracle differ by a constant within each configuration, with
    a spread of at most 5.9e-12. This confirms that Stan received the NB2
    likelihood.
  - Generated quantities were not run, and nothing was compiled.
- **Attribution.** The known difference between Stan's implicit-root growth
  derivative and the differentiated finite Newton iteration is predicted as in
  `../gp-covariance/upstream-comparison/diagnose_growth.R`. Raw Stan
  differences are kept separately.

## Results (`receipt.json`, `llvm-results.json`)

Native LLVM passes at all 30 points:

- Densities are within 1.4e-12 of the oracle.
- Gradients are within 1.3e-8 (scaled) of the oracle's finite differences.
- Raw gradient differences from Stan reach 1.3e-3. The attribution explains
  them to within 2.9e-9 absolute (9.1e-11 scaled).
- The full and staged gradients equal the original cut's exactly. Their
  values agree with the original value within the run's check of 3e-10; only
  the original value is saved. Each cut repeats three times with identical
  results and unchanged input bytes, and a surplus basis tail is ignored.
- In every configuration, a short `q`, short breakpoints and (with the GP on)
  a short basis return status 3 without writing any output. The next valid
  call then reproduces the earlier result.

Portable C from the six-patch LLVM-CBE also passes:

- The largest stack frame is 8.3 KB, and there are no CBE warnings.
- At all 30 points, the saved values (the original cut's) and the original,
  full and staged gradients equal native LLVM bit for bit: 1,146 IEEE 754
  entries, signed zeros included. The compiler owner's independent comparison
  is `review/combined-nb2-gp-ec9d747a.json`.

The Poisson control's starting point reproduces the accepted static GP build
(libEnzyme `952fea4f`) bit for bit. Enzyme prints three warnings about
mismatched activity for constant array lengths (`export/enzyme.log`). The
derivative is unaffected; Enzyme todo `0rcdcjo` tracks the warning class.

## Limits

Dispersion is fixed, and no derivative with respect to it is claimed.
AddressSanitizer was not run on these libraries; the static NB2 memory checks
are in `../../nb2/evidence/current-model-404f/`. Native Julia was not rerun. No
fits, chains, runtime activity or model change were involved.

## Files

- Scripts: `make_reference.R`, `check_compiled.py` and `stage.sh`.
- `reference.json` holds the oracle and Stan values for every point.
- `llvm-results.json` holds the native LLVM results.
- `review/` holds the compiler owner's read-only review of the first candidate.
- Logs, the export manifest and commands, the C stack report and the build
  logs are also kept.
- Not kept here: the IR, the generated C, the libraries and the C results file
  (identical to `llvm-results.json` apart from the library path and hash).
  `receipt.json` pins them by hash, and they are in
  `/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/combined-nb2-gp-404f`.
