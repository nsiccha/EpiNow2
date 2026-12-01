# Standalone GP evaluator package 0.0.5

`rkgpeval` 0.0.5 fixes one defect in 0.0.4's R interface. An independent read
by ReactiveKernels:cran found it after 0.0.4 had landed.

## What changed from 0.0.4

- **The defect.** With `week_effect > 1` and no `day_of_week`, 0.0.4's
  `observation_defaults()` filled `day_of_week` with ones. Every day then sat at
  position 1 of the week: a different model, returned without an error.
- **Now:** `day_of_week` is filled only while `week_effect` is 1; otherwise
  `gp_evaluate()` and `gp_trajectories()` stop with
  `'day_of_week' is required when 'week_effect' is not 1`.
- `tests/observation.R` checks that a missing `day_of_week` is refused by both
  functions in every week-effect configuration.
- `gp_evaluate.Rd` and `gp_trajectories.Rd` say which field is required.
- The version is 0.0.5. The kernel, the generated sources and the bridge are
  unchanged (`kernel.c` `a433626f`; the kernel checks are in
  `../0.0.4/development/kernel/`). `inst/provenance/package-inputs.json` has
  the new file hashes.

## Result: pass, with the same recorded warning

The source and isolated binary runs used `../0.0.4/development/`'s drivers;
`run_source.py` and `collect.py` now read the version from `DESCRIPTION`.

- All tests pass from source (`acceptance/source-validation/`) and from the
  binary archive (`acceptance/binary-validation/`):
  - 22 Poisson fixtures, 22 trajectory fixtures, 30 combined points;
  - 57 observation points, now with the missing-field refusals;
  - the independent review, 27 and 40 assertions.
- R CMD check reports the same single warning as 0.0.4: GCC
  `-Wstringop-overflow` in Enzyme's cache-growth code, Enzyme snag
  `packed-cache-gro-086964ef`.
- The binary was installed with 15 compiler and generator executables blocked
  and no network. An audit of 103 executions shows no attempt to run any of
  them. The installed library (`b92f9874`) is byte-identical to the source
  build. It differs from 0.0.4's because the debug information records each
  build's temporary directory.

`preservation.json` lists every file the runs wrote. The full runs are in
`/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/gp-r-package-005`.

## Default mode

0.0.4 retired the `original` mode, so a call that names no mode now evaluates
the `full` cut (before 0.0.4 it evaluated `original`). For the same inputs both
gave the same density.
