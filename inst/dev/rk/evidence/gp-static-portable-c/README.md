# Portable C for the static GP gradient

The compiler owner exported the accepted static-activity GP library
(`../gp-static-952fea/`, model `8277d46c`) to portable C again. The input was
the same post-Enzyme IR (`optimized.ll` `4ba130b4`), with no new emission,
Enzyme pass or IR edit. The exporter is LLVM-CBE rebuilt with five patches (RK
commit `2d8801bf`; binary `9e51b23e`). The previous failure on
`llvm.experimental.cttz.elts` (`../gp-static-952fea/`) remains recorded; this
export supersedes it for this artefact.

## Result: pass

The C was built with GCC 15.2 and with Clang 21, as C17 at `-O2`, under
explicit time and memory limits. Each build:

- passes the original 16 fixtures and 6 long points over three long fixtures
  (length 512, sparse breakpoints with the GP on, and 448 daily breakpoints
  with the GP on and off);
- reproduces the native values and gradients exactly: all 5,676 saved values
  and gradient entries match the native IEEE 754 bits, signed zeros included
  (`saved-output-bits.json`, a read-only comparison of the saved outputs);
- passes 468 repeated densities, 234 repeated gradients and 18 short-basis
  recoveries on reused buffers, with inputs, basis and outputs byte-checked;
- agrees with central finite differences on 50 selected coordinates of the
  long points (largest scaled error 4.31e-7).

## Coverage limits

Hardware breakpoints on the native library show that the dense-breakpoint
fixtures run the vectorised breakpoint loops (`coverage-assessment.json`). No
valid or invalid model input was found that reaches the late-lane early exit
of those loops: invalid inputs fail earlier, when breakpoint levels are built.
So that path relies on the exporter's own dedicated regression test, not on
this model (`boundary/`). Two short-`q` cases do return the bounds status and
recover on the same instance, matching native.

Only the Poisson path is covered, with only `q` active. This is evidence for
the developer evaluator, not a claim about the whole R package or GP inference.
Raw Stan gradient differences remain the documented finite-Newton versus
implicit-root gap.

## Files

Scripts, receipts, coverage records, fixtures and the GCC build log are kept
byte-for-byte; their paths refer to the owner's workspace. `llvm-cbe-tool/`
holds the exporter's build receipt, provenance and replay notes.
`build-clang-head.log` is the start of the Clang build log (865 warnings,
mostly redundant parentheses). `preservation.json` pins every original file,
including the generated C, both libraries, the large result files and the full
Clang log, and names the durable copy.
