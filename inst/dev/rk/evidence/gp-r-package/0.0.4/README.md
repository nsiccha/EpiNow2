# Standalone GP evaluator package 0.0.4

`rkgpeval` 0.0.4 evaluates the current authored model, `primary.jl`
`cdb0adb9`, including the observation components accepted in
`../../observation-params/`: an estimated negative-binomial dispersion, the
day-of-week effect and reporting-fraction scaling. Its kernel is built with
libEnzyme `6290f193`. The package source is `../source/rkgpeval/`.

## What changed from 0.0.3

- **Sources, regenerated from the one model** by `development/emit_package.jl`
  (ReactiveKernels `b20a54ee`, the emitter of the accepted observation cut):
  - the full and staged density cuts and the basis query;
  - the three trajectory queries, with the inputs they need found by
    planning trials (`development/kernel/emission.txt`). They now read 26
    inputs: the 19 of 0.0.3 plus the parameter bounds, the week and day
    inputs and the fraction inputs.
  - The full cut is the accepted observation cut with only its function
    renamed; the basis query is byte-identical to 0.0.3's.
- **Kernel:** `development/make_wrapper.py` writes the ordinary static Enzyme
  wrapper. `development/build.sh` builds it with libEnzyme `6290f193` at
  default options and the eight-patch LLVM-CBE. `src/kernel.c` (`a433626f`)
  is the CBE output, copied byte for byte.
- **R interface:**
  - `gp_evaluate()` and `gp_trajectories()` accept the nine new observation
    fields. Any that is left out takes the value that switches its component
    off, so data written for 0.0.3 evaluate the same model as before.
  - `q` continues with the estimated parameters and the week-simplex
    coordinates.
- **The `original` mode is retired.** It evaluated a frozen copy of the model
  from before the basis became a recipe (`12bdb394`), which has none of the
  new inputs. `full` is now the default mode; `full` and `staged` remain.
- **Bridge and headers:** `development/make_bridge.py` generates
  `src/bridge.c`, `src/model_abi.h` and `src/trajectory_abi.h` from the
  emission schema. Fed 0.0.3's schema, it reproduces 0.0.3's files exactly,
  apart from the retired mode.
- **Provenance:** `development/assemble.py` copies every generated file and
  writes `inst/provenance/package-inputs.json`.
- **Tests:**
  - `tests/observation.R` checks the 57 observation points
    (`inst/test-data/observation.R`, from
    `development/make_observation_fixtures.R`).
  - The earlier tests drop the `original` mode.
  - The independent 0.0.2 review scripts are reused with that one change
    (`development/review/`).

## Kernel checks (`development/kernel/`)

Native LLVM and the GCC and Clang builds of `kernel.c`:

- The full cut passes the observation gate at all 57 points and equals the
  accepted stage 3 results (`../../observation-params/stage3-enzyme-6290f193/`)
  bit for bit. The 30-point combined regression is bit-identical.
- The staged cut, given the prepared basis, equals the full cut bit for bit
  at all 87 points (57 observation and 30 combined). A basis one entry short
  is refused, and inputs and basis are unchanged.

## Result: pass, with one recorded warning

From source, on Linux x86_64 with R 4.5.2 and GCC 15.2
(`acceptance/source-validation/`):

- **R CMD check:** `--no-manual --no-vignettes` reports **Status: 1
  WARNING**. GCC's `-Wstringop-overflow` fires on four `memcpy` calls in
  libEnzyme `6290f193`'s new cache-growth code in `kernel.c`: the copy length
  `capacity << 3` has no bound the compiler can see. 0.0.3, built with
  `404f3acb`, was Status OK. The warning is reported to Enzyme as snag
  `packed-cache-gro-086964ef`. The driver records it and fails on any other
  finding. Nothing is silenced, and the generated C is not edited.
- **The 57 observation points through the R API:**
  - values within 2e-12 and gradients within 2e-11 (scaled) of the accepted
    compiled results;
  - within 1e-9 of the oracle density and 2e-7 (scaled) of its finite
    differences;
  - staged identical to full;
  - trajectories within 2.0e-15 (scaled) of the oracle's;
  - 342 repeated evaluations identical, with inputs and basis unchanged;
  - malformed inputs refused (a short `q`, short bounds, a short or
    out-of-range `day_of_week`, a fraction index past the parameters), with
    recovery.
- **Earlier tests, unchanged in what they check:**
  - 22 Poisson fixtures;
  - 22 trajectory fixtures, within 2.2e-15 of 0.0.2's saved outputs;
  - the 30 combined points;
  - the independent review: 27 and 40 assertions.

From the binary archive (`acceptance/binary-validation/`):

- It was installed in a fresh private library, under a read-only host
  filesystem and a separate network namespace, with 15 compiler and generator
  executables blocked. An audit of 103 program executions recorded no attempt
  to run any of them.
- The installed shared library (`d2979737`) is byte-identical to the source
  build, and all the tests above pass.

No fits or chains ran. The Enzyme pass, LLVM-CBE and the C compilers ran only
to generate the kernel, before packaging.

## Limits

- Gradients are with respect to `q` only. A fixed dispersion and every other
  input are data.
- Acceptance is for Linux x86_64 with R 4.5.2. No binary release is published,
  and this is not an EpiNow2 or CRAN delivery.
- Enzyme's IR text differs between runs for one input (snags
  `enzyme-plugin-de-611083fc` and `static-enzyme-pl-f03e0cba`). Regenerating
  this kernel is therefore checked by its outputs, not by its bytes.

## Files

- `development/` holds the generators, drivers and kernel checks.
- `acceptance/` holds the receipts, logs, R CMD check records and isolation
  controls.
- `preservation.json` lists every file the runs wrote, with its hash and where
  it is kept. The full runs, including the archives and libraries, are in
  `/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/gp-r-package-004`
  (`manifest.sha256`).
