# Standalone GP evaluator package 0.0.3

`rkgpeval` 0.0.3 swaps in the portable C accepted by the combined check
(`../../combined-nb2-gp/`). Its density and `q` gradients are now accepted for
Poisson and fixed-dispersion NB2 observations, together with the GP,
breakpoints and reporting delay. The package source is `../source/rkgpeval/`.

## What changed from 0.0.2

- `src/kernel.c` is the accepted C `53c5b329`, copied byte for byte. It
  replaces `9a581015`. Both come from the same frozen output queries of model
  `8277d46c` (compiler `cec2f758`) and the same static wrapper. The new one
  was built with libEnzyme `404f3acb` and the six-patch LLVM-CBE. Its exported
  symbols, prototypes and external math calls are the same as before, so
  `model_abi.h`, `bridge.c` and the Rmath binding are unchanged.
- The version is 0.0.3. `DESCRIPTION`, `inst/NOTICE` and `gp_evaluate.Rd` now
  state the NB2 acceptance. The dispersion (`reporting_overdispersion`) is
  data, and no derivative with respect to it is returned. No new
  observation-family or domain restriction is added.
- `inst/provenance/accepted-c-receipt.json` is now the combined check's
  receipt. `package-inputs.json` records the new kernel, plugin, LLVM-CBE and
  IR hashes, and every file hash.
- `tests/combined.R` and `inst/test-data/combined.R` add the 30 combined
  points. They test against saved compiled values and gradients and against
  the independent oracle and its finite differences. `make_combined_fixtures.py`
  generates the data from the committed combined records.
- The R API, the trajectory sources and the other tests are unchanged.

## Result: pass

From source, on Linux x86_64 with R 4.5.2 and GCC 15.2
(`acceptance/source-validation/`):

- `R CMD check --no-manual --no-vignettes` reports Status OK.
- The 30 combined points pass through the R API:
  - values within 2e-12 and gradients within 2e-11 of the saved compiled
    results, both scaled as |a - b| / (1 + |b|);
  - within 1e-9 of the oracle density and 2e-7 (scaled) of its finite
    differences;
  - original, full and staged cuts consistent, with a reused basis;
  - 270 repeated evaluations, identical, with inputs and basis unchanged;
  - in each of the 10 configurations, a short `q`, short breakpoints and (with
    the GP on) a short basis raise an error, and the next call reproduces the
    earlier result.
- The existing regressions pass with the new kernel:
  - 22 Poisson fixtures with 198 repeated evaluations;
  - 22 trajectory fixtures with 66 repeats;
  - the 38 and 40 independent boundary assertions (`../0.0.2/independent-review/`).

From the binary archive (`acceptance/binary-validation/`):

- It was installed in a fresh private library, under a read-only host
  filesystem and a separate network namespace. A live host loopback server
  refused the connection from inside.
- 14 compiler and generator executables were blocked, each confirmed with exit
  status 97. An audit of 91 program executions recorded no attempt to run any
  of them.
- The installed shared library (`e2bb99c0`) is byte-identical to the one built
  from source. All the tests above pass.

No model emission, Enzyme pass, LLVM-CBE run, Stan compilation, fits or chains
were involved: the kernel and every reference were saved earlier.

## Limits

The gradient is with respect to `q` only; dispersion is fixed data. Acceptance
is for Linux x86_64 with R 4.5.2. No binary release is published, and this is
not an EpiNow2 or CRAN delivery.

## Files

- `development/` holds the drivers. They are adapted from the compiler owner's
  0.0.2 drivers to take paths as arguments and to run the combined test.
  `development/` also holds the fixture generator and the run logs.
- `acceptance/` holds the receipts, logs, isolation controls and execution
  audit.
- Not kept here, and listed with their hashes in `preservation.json`:
  - the source and binary archives (`a6d4f6b9`, `32784659`);
  - the installed libraries;
  - R CMD check's copies of the package;
  - copies of test and review scripts identical to files elsewhere in this
    directory tree.

  The full runs are kept in
  `/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/gp-r-package-003`.
