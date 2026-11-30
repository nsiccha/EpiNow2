# Standalone GP evaluator package 0.0.2

`rkgpeval` 0.0.2 adds `gp_trajectories(q, data)` to the 0.0.1 evaluator
(`../0.0.1/`). Its source is `../source/rkgpeval/` as of commit `33213a7a`;
the package has since moved to 0.0.3 (`../0.0.3/`).

The three new C++ files are portable output queries for `R`, infections and
expected reports. They come from the unchanged model `8277d46c` and compiler
`cec2f758`, with no AD and no LLVM-CBE export. The density and gradient C, the
Rmath binding and `R/evaluate.R` are unchanged from 0.0.1. The registered
`.Call` adapter (`src/bridge.c`) gains the trajectory entry point. It passes
data through, and handles status and output allocation.

## Result: pass

How the trajectory C++ was made (`upstream-trajectory/`):

- At 22 points it agrees with RK's native Julia outputs to within 2.2e-15
  (scaled), backed by 178 native assertions.
- It agrees with an independent manual R oracle to within 2.4e-15. That oracle
  is older equation code written separately from the model.
- Repeated calls give identical output bytes and leave inputs unchanged. Short
  `q` or breakpoints, and too-small output buffers, return a status and then
  recover.

From source, on Linux x86_64 with R 4.5.2 and GCC 15.2:

- `R CMD check --no-manual --no-vignettes` reports Status OK, with no errors,
  warnings or notes.
- The installed package passes 22 trajectory fixtures, within 2.2e-15 (scaled)
  of the saved outputs. 66 repeated evaluations give bit-identical results,
  with input bytes unchanged.
- A separate review script passes 40 assertions (`independent-review/trajectories/`).
  They cover output ownership, omitted inputs, output indexing and recovery.
- The 0.0.1 checks still pass: 22 fixtures, 198 repeated evaluations and 38
  boundary assertions.

From the binary archive:

- It was installed into a fresh private library under a read-only host
  filesystem and a separate network namespace. A live host loopback server
  refused the connection from inside.
- 14 compiler and generator executables were blocked, each confirmed with exit
  status 97. An audit of 79 program executions recorded no attempt to run them.
- The installed shared library (`6de460b3`) is byte-identical to the stripped
  library built from source. All the checks above pass.

No fits, chains, AD, LLVM-CBE export or Stan compilation ran.

## Limits

The trajectories are not compared with Stan. No cached Stan trajectory outputs
exist, and the generated-quantities path that would produce them was not used.
The other limits of 0.0.1 still apply: Linux x86_64 only, gradients accepted
for Poisson with `q` active, and no binary release.

## Layout

This directory mirrors the bundle (`receipt.json`, `manifest.json`), without
its source tree and without 57 files. `preservation.json` pins those 57 by
hash and names the durable copy:

- the source archive (`2fdb720c`);
- the binary archive, stored twice;
- R CMD check's copy of the package source, with its compiled objects;
- one example PDF.

Apart from `DESCRIPTION`, the 45 files of `../source/rkgpeval/` are
byte-identical to the source archive; `R CMD build` appended `Packaged`,
`Author` and `Maintainer` fields to `DESCRIPTION`.

- `acceptance/` holds the source and binary receipts, logs, controls and
  execution audit.
- `independent-review/` holds the 0.0.1 boundary script and the new trajectory
  review.
- `upstream-trajectory/` holds the generation and oracle evidence for the
  trajectory C++.
- `development/` holds the drivers. `render_boundary.py` is historical
  scaffolding (`SOURCE-AUTHORITY.md`).
- `bundle-README.md` is the bundle's own README. Paths inside these files
  refer to the owner's workspace.
