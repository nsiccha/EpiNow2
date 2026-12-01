# Standalone GP evaluator package 0.0.6

`rkgpeval` 0.0.6 is 0.0.5 with its kernel rebuilt by a newer static Enzyme,
libEnzyme `71799732`. Its generated C no longer draws GCC's
`-Wstringop-overflow`, so R CMD check reports Status OK where 0.0.4 and 0.0.5
reported one WARNING. Nothing else about the package changed.

## What changed from 0.0.5

- **Kernel.** `src/kernel.c` (`0d2e51ce`) was rebuilt from 0.0.4's emission
  (model `cdb0adb9`, ReactiveKernels `b20a54ee`;
  `../0.0.4/development/kernel/emission.txt`), not re-emitted, by
  `../0.0.4/development/build.sh` with the LLVM 21 plugin of libEnzyme
  `71799732` (sha256 `c455823b3786d4915aff37e6a906b2c3b1034216f2245013cd934a7635b8f02b`)
  at default options, and the same eight-patch LLVM-CBE.
  - `71799732` is `a7119af7`, Enzyme's repair of the cache-growth code (snag
    `packed-cache-gro-086964ef`), plus seven commits that make the derivative
    IR deterministic (snags `enzyme-plugin-de-611083fc` and
    `static-enzyme-pl-f03e0cba`).
  - The translation unit and the primal IR are byte-identical to 0.0.4's; only
    the Enzyme pass and what follows it changed.
- **Provenance.** `inst/provenance/package-inputs.json` names libEnzyme
  `71799732`, the plugin hash, the new IR hashes and the new file hashes;
  `inst/NOTICE` names the same commit and plugin. The accepted-results receipt
  is still libEnzyme `6290f193`'s stage 3 receipt, whose values and gradients
  the new kernel reproduces bit for bit.
- The version is 0.0.6. The R code, the bridge and headers, the trajectory
  sources, the tests and the fixtures are unchanged.
- **Drivers.** `../0.0.4/development/` remains the one copy. Its scripts now
  take as inputs what 0.0.4 fixed, with 0.0.4's values as defaults:
  - `build.sh`: the plugin and its expected sha256;
  - `assemble.py`: the authored model, the libEnzyme commit, the plugin hash
    (checked against the build), the receipt, and `--reproducible-export`. The
    repository's `primary.jl` has since gained inputs, so this run passed
    `cdb0adb9` from commit `591241f2`.
  - `run_source.py`: R CMD check must report Status OK. The 0.0.4 and 0.0.5
    tolerance of the one Enzyme warning now needs
    `--tolerate-enzyme-6290f193-warning`.
  - `collect.py`: where the kernel records go, and an earlier, byte-identical
    copy of the emission records to point at.

## Kernel gate (`acceptance/kernel/`)

`check.sh`, before assembly, for the native LLVM library and the GCC and Clang
builds of `kernel.c` (`check.log`, `gate.json`):

- The full cut passes the observation gate at all 57 points, and the 30-point
  combined regression is bit-identical.
- Bit for bit, the full cut equals 0.0.4's kernel at 57 of 57 points and the
  accepted stage 3 results (libEnzyme `6290f193`) at 57 of 57; the staged cut
  equals 0.0.4's at 87 of 87 and the full cut at 87 of 87. The largest scaled
  difference is 0.
- GCC 15.2 builds `kernel.c` with no warnings (0.0.4: four
  `-Wstringop-overflow`). Clang 21.1.8 reports 788, all from the CBE's style
  (786 `-Wparentheses-equality`, 2 `-Wincompatible-library-redeclaration`;
  0.0.4: 754 and 2).
- **Reproducible export.** `kernel.sh` built the export twice at the same path
  (`build-first.log`, then `build.log`). Every file compared was
  byte-identical (`determinism.log`): `enzyme.ll` (`887a886e`),
  `optimized.ll`, `kernel.c`, the GCC and Clang objects and the three
  libraries.

The comparison was first run on 0.0.4's own libraries, which passed, and on
0.0.4's results with one gradient moved by one ulp and one staged value by a
relative 1e-9, both of which it reported (`gate-controls/` in the durable copy).

## Result: pass, R CMD check Status OK

From source, on Linux x86_64 with R 4.5.2 and GCC 15.2
(`acceptance/source-validation/`), with `run_source.py` at its default, which
requires Status OK:

- **R CMD check** `--no-manual --no-vignettes` reports **Status: OK**. The
  installation compiles `kernel.c` without a warning.
- All tests pass, unchanged in what they check: 22 Poisson fixtures, 22
  trajectory fixtures, 30 combined points, the 57 observation points with the
  missing-field refusals, and the independent review, 27 and 40 assertions.

From the binary archive (`acceptance/binary-validation/`):

- It was installed in a fresh private library, under a read-only host
  filesystem and a separate network namespace, with 15 compiler and generator
  executables blocked. An audit of 103 program executions recorded no attempt
  to run any of them.
- The installed shared library (`c1af3bbc`) is byte-identical to the source
  build, and all the tests above pass.

No fits or chains ran. The Enzyme pass, LLVM-CBE and the C compilers ran only
to generate the kernel, before packaging.

## Limits

- As for 0.0.5: gradients are with respect to `q` only, and a fixed
  dispersion and every other input are data. Acceptance is for Linux x86_64
  with R 4.5.2. No binary release is published, and this is not an EpiNow2 or
  CRAN delivery.
- The kernel's numerical acceptance is 0.0.4's: it reproduces those results
  bit for bit at the 57 observation and 30 combined points, and the package
  tests repeat the oracle comparisons.
- Byte-for-byte reproduction was shown for two exports on one host with the
  same LLVM 21.1.8, LLVM-CBE binary and plugin, not across hosts or
  toolchains.
- The package evaluates model `cdb0adb9`. The repository's model has since
  gained inputs that this package does not have.

## Runs and files

From the repository root, each run under a compute token. `RUN` is the run
directory, kept whole as the durable copy (`DURABLE`); `PACKAGE` is
`../source/rkgpeval/`; the drivers are in `../0.0.4/development/`.

1. `bash RUN/kernel.sh RUN`: `build.sh` twice with the plugin and its sha256,
   the comparison of the two builds, then `check.sh`.
2. `assemble.py RUN/emit RUN/build PACKAGE --model
   RUN/model/primary.jl --libenzyme-commit
   71799732e057ce3a5e3810f3dca419559d35107c --enzyme-plugin-sha256
   c455823b3786d4915aff37e6a906b2c3b1034216f2245013cd934a7635b8f02b
   --receipt observation-params/stage3-enzyme-6290f193/receipt.json
   --reproducible-export`, after the version and `NOTICE` were edited.
3. `bash RUN/acceptance.sh RUN`: `run_source.py` (no tolerance), then
   `run_binary.py`.
4. `collect.py RUN <this directory> DURABLE --kernel-records acceptance/kernel
   --emission-records ../0.0.4/development/kernel`, with `--gate` for each
   gate file.

`kernel.sh` and `check.sh` are kept in `acceptance/kernel/`; `acceptance.sh`
is in the durable copy.

- `acceptance/kernel/` holds the two build logs, the Enzyme, CBE and compiler
  logs, the export manifest, the gate and its results, and the comparison of
  the two builds; `acceptance/source-validation/` and
  `acceptance/binary-validation/` hold the receipts, logs, R CMD check records
  and isolation controls.
- `preservation.json` lists all 316 files the runs wrote, with their hashes
  and where each is kept; the emission record and schema are those in
  `../0.0.4/development/kernel/`. The full runs, including both builds, the
  archives, the libraries and the gate's controls, are in
  `/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/gp-r-package-006`
  (`manifest.sha256`).
