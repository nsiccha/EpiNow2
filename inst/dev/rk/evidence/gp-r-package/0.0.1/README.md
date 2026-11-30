# Standalone GP evaluator package 0.0.1 (historical)

This is the evidence for `rkgpeval` 0.0.1, landed as commit `8b62a802`. The
package has since moved to 0.0.2 (`../README.md`). Here, `source/rkgpeval/`
means `../source/rkgpeval/` as of `8b62a802`. To recover it into a scratch
directory `OLD`, run
`git archive 8b62a802 inst/dev/rk/evidence/gp-r-package/source/rkgpeval | tar -x -C OLD`.
The result matches every source hash in `manifest.json`. The receipts and logs
here are unchanged.

The compiler owner packaged the accepted static GP portable C
(`../../gp-static-portable-c/`, model `8277d46c`) as `rkgpeval`, a standalone
developer R package. It exports two functions:

- `gp_basis(data)` prepares the GP basis from the same graph;
- `gp_evaluate(q, data, mode, basis)` returns the density and the ordinary
  Enzyme gradient with respect to `q`, for the original, full or staged cut.

The generated `kernel.c` (`9a581015`) and the Rmath binding are the accepted
files, byte for byte. A registered `.Call` adapter (`src/bridge.c`) checks and
converts the R inputs. Installing from source needs only R's ordinary C
toolchain: no Julia, Enzyme, LLVM or LLVM-CBE runs. The package is an optional
developer evaluator. It has no inference or sampling functions, and it changes
neither `estimate_infections()` nor any EpiNow2 backend.

## Result: pass

From source, on Linux x86_64 with R 4.5.2 and GCC 15.2:

- `R CMD build`, `R CMD INSTALL --build --strip` and
  `R CMD check --no-manual --no-vignettes` pass. The check status is OK, with
  no errors, warnings or notes.
- The installed package passes the existing 22 fixtures (the original 16 and 6
  long points) in all three cuts. Values, gradients and the basis agree with
  the saved accepted outputs to within 2e-12, 2e-11 and 2e-14 (scaled). 198
  repeated evaluations give bit-identical results, and input and basis bytes
  are unchanged.
- A separate review script passes 38 boundary assertions:
  - integer and double storage of integral data give the same result;
  - invalid ABI representations are rejected by the adapter, and the native
    model status is checked before the raw gradient is called;
  - the original and full cuts ignore the basis argument;
  - a longer staged basis gives the same result and a shorter one is refused;
  - the basis needs only its eight declared inputs;
  - settings that a disabled GP does not use may be invalid;
  - valid evaluations still succeed after the refusal cases.

From the binary archive (`a3990862`):

- It was installed into a fresh private library inside a separate network
  namespace. A live loopback server on the host was reachable before isolation
  and refused the connection from inside.
- 14 compiler and generator executables were replaced by a blocker that exits
  with status 97, and each blocker was confirmed. They are GCC, Clang, `llc`,
  `opt`, `make`, `cmake`, `ninja`, the Julia launcher and both LLVM-CBE builds.
  An audit of 55 program executions recorded no attempt to run any of them.
- The installed shared library is byte-identical to the stripped library built
  from source (`29494398`). The same 22 fixtures, 198 repeated evaluations and
  38 boundary assertions pass. Only `gp_evaluate` and `gp_basis` are exported,
  and no Stan or Rcpp namespace is loaded.

No fits, chains, model or AD generation, LLVM-CBE export or Stan compilation
ran.

## Limits

Numerical acceptance covers only the Poisson path with `q` active. The NB2
gradients of this artefact are not accepted (`../../../nb2/README.md`), and the
adapter does not refuse that family either. The result is for Linux x86_64
only. It makes no macOS, Windows or CRAN claim, and says nothing about
installing EpiNow2 as a whole. The fixtures compare with the saved RK outputs;
Stan was not compared again here.

## Layout

This directory mirrors the compiler owner's durable bundle (`receipt.json`,
`manifest.json`), without the files git should not hold:

- `source/rkgpeval/` is the package source. Its files are byte-identical to the
  checked source archive (`accaa0b4`), except that `R CMD build` appended
  `Packaged`, `Author` and `Maintainer` fields to `DESCRIPTION`. The repository
  ignores `src` directories, so `.gitignore` re-includes this one.
- `acceptance/` holds the final source and binary receipts, logs, controls and
  execution audit.
- `independent-review/` holds the boundary review script and its fixtures.
- `superseded/` holds three earlier attempts:
  - the first source validation, whose fixture file stored infinity as a
    string and failed before any model evaluation;
  - a check with one NOTE for missing Rd descriptions, which were then added
    without interface or model changes;
  - a binary run in which the sandbox could not create its work directory, so
    no package code ran.
- `development/` holds the drivers. `assemble.py` and `prepare_tests.py` are
  historical scaffolding and do not reproduce the final source
  (`SOURCE-AUTHORITY.md`).
- `bundle-README.md` is the bundle's own README. Paths inside these files refer
  to the owner's workspace.

Not in git:

- the source archive, which would duplicate `source/rkgpeval/`;
- the three binary archives;
- R CMD check's copies of the package source together with their compiled
  objects;
- two example PDFs.

`preservation.json` lists all 72 omitted files with their hashes and names the
durable copy that keeps them.

`source/rkgpeval/inst/provenance/` records where the package came from. Its
`primary.jl` is byte-identical to `../../../generated/primary.jl`, and the emitted
C++ matches hashes already pinned in `../../gp-static-portable-c/`. These are
frozen copies, not maintained sources. The package licence is MIT. `inst/NOTICE`
and `inst/licenses/` carry the EpiNow2, Apache 2.0, LLVM-CBE and
ReactiveKernels terms. The maintainer field is a placeholder.

To rebuild 0.0.1, recover its source into `OLD` as above and use
`OLD/inst/dev/rk/evidence/gp-r-package/source/rkgpeval` in place of
`source/rkgpeval` below. From this directory, using a private library `LIB`:

```sh
R CMD build --no-build-vignettes --no-manual source/rkgpeval
R CMD INSTALL --library=LIB rkgpeval_0.0.1.tar.gz
R_LIBS_USER=LIB Rscript --vanilla source/rkgpeval/tests/evaluator.R
R_LIBS_USER=LIB Rscript --vanilla independent-review/review.R rkgpeval \
  independent-review
```
