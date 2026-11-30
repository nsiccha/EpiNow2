# Fixed-dispersion negative-binomial increment

The shared authored graph in `../generated/primary.jl` now selects
Poisson or NB2 through runtime data. NB2 calls the owned distribution law;
the model does not copy its stable rising-factorial implementation. Upstream
reporting overdispersion maps to `phi = 1 / dispersion^2`. The density has no
clamp or Poisson fallback; upstream applies those guards only in simulation.

The two active coordinates remain log mean Rt and initial log infections.
Dispersion is fixed data in this increment. There is no dispersion prior or
Jacobian. The driver configures the same graph with GP and breakpoints disabled
and an empty reporting-delay PMF. No fixed-Rt model equations are maintained
separately. Inferred dispersion remains subsequent work.

The retained evidence contains 36 native Julia densities from the fixed-Rt
graph at `b2e09a53` and direct full-Stan reference evaluations, all without
sampler chains. These predate consolidation. Fixtures cover the owned
law's count and concentration boundaries, zero and fractional likelihood
weights, runtime Poisson, and tiny and large means. The largest native/R
density error is 1.39e-9 near concentration 2^30, almost constant across active
coordinates; the maximum scaled error is 7.16e-12.

The full-Stan reference now covers 42 points, adding changed time, seed and
generation lengths, sparse observations and empty observations. The attempted
consolidated-graph run on compiler revision `3454280245` failed in native Julia
before emitting C++: the owned NB2 rising-factorial input check rejects its
integer count. The exact reference, failure log and hashes are retained in
`evidence/input-check-345428/`. This is separate from the compiler owner's
input-check lowering repair.

Compiler revision `b3990c5ae4` repairs the native count check. The unchanged
consolidated graph passes all 42 native density comparisons, with maximum
scaled error 7.16e-12. Its C++ emission then fails on a typed local declaration
in the breakpoint prior; no C++ or Enzyme artefact was produced. The exact
isolated source pin, native values and failed emission log are retained in
`evidence/typed-local-b399/`. `check_native.py` reproduces the density check.

Compiler revision `7ae4081078` (landed as `a0ac1d2b11`) emits the unchanged
graph, and ordinary Enzyme generates its reverse LLVM. The generated code calls
`digamma`, which `math_runtime.c` binds to R's `Rf_digamma`. The fixed-dispersion
gradient check then fails. The R comparison aborts with an invalid free before
writing any gradient comparison. AddressSanitizer reports a heap use-after-free
inside the generated reverse function, on memory allocated by its augmented
forward pass. The first failing call is the second evaluation at point 4
(dispersion 0.5, so phi 4). The three earlier points, at 20 repetitions each,
and the first call at point 4 passed every driver check. That is not an
acceptance claim. No portable C export, active-dispersion rerun or fit was
attempted. The exact source, LLVM, wrapper, ABI, first failing fixture and
sanitizer stacks are in `evidence/fixed-dispersion-7ae/`. The issue is reported
to the Enzyme owner, and its root cause is not established here.

The authored wrapper now requests ordinary static activity: it no longer passes
`enzyme_runtime_activity`. With libEnzyme `952fea4f`, which contains the
landed static repair for constant data, the same emitted source passes as
native LLVM. All 42 points pass the AddressSanitizer harness at 20 repetitions
each. The numerical comparison in R also passes: density within 1.39e-9 of the
oracle, gradients within 7.2e-9 (scaled) of independent finite differences, and
the full-Stan attribution residual within 3.8e-12 (scaled). Enzyme warns that
one constant buffer is assumed to have zero derivative; the finite-difference
agreement shows no effect at these points.

With the landed CBE `f7ca4611`, the portable C export of that IR failed. Built
by R with gcc, it aborted with a C stack overflow: CBE output gave the gradient
path multi-megabyte stack frames, above R's 7.97 MB C stack. gcc also warns of
undefined behaviour in one generated vector loop. The evidence, including the
stack-usage report, is in `evidence/fixed-dispersion-static-952f/`.

A repaired six-patch LLVM-CBE no longer copies the whole Enzyme tape structure
for every field it sets. Re-exporting the same IR with it passes. The largest
stack frame is 75 KB (162 KB over all functions). The gcc-built library passes
the full R comparison under R's normal C stack. Its densities and gradients
are bit-identical to the native LLVM build. The exported C also passes the
AddressSanitizer harness at 42 points and 20 repetitions each. Every build ran
under explicit time and memory limits. The gcc loop warning remains. The
evidence is in `evidence/fixed-dispersion-static-c6/`.

The runtime-activity repair is a separate Enzyme change, later landed as
libEnzyme `94b786e4`, and is not validated here.

Current acceptance status:

- **Fixed dispersion, native LLVM, static activity: accepted** on the emitted
  source above (`12bdb394`, compiler `7ae4081078`).
- **Fixed dispersion, portable C, static activity: accepted** with the
  six-patch exporter, on the same emitted source. The earlier export with CBE
  `f7ca4611` overflowed R's C stack.
- **Fixed dispersion, runtime activity: not accepted** with the Enzyme builds
  tested here. The separate runtime-activity repair is not yet validated here.
- **Fixed dispersion combined with the GP, breakpoints and a reporting delay,
  static activity: accepted** as native LLVM and portable C with libEnzyme
  `404f3acb`, on the frozen GP output queries of the current graph
  (`../evidence/combined-nb2-gp/`).
- **Active dispersion: not accepted.** The owner's active-concentration probe
  found an incorrect gradient and memory corruption, and no dispersion prior,
  Jacobian or active-dispersion run of the full model exists here.
- **Current graph, fixed dispersion, static activity: accepted** as native
  LLVM and portable C with libEnzyme `404f3acb`. The current `primary.jl`
  (`8277d46c`) emitted by the inlining compiler failed Enzyme gradient
  generation with libEnzyme `952fea4f` (below).

No model maths or input-check workaround is substituted downstream.

Re-emitting the current `primary.jl` (`8277d46c`) with the landed inlining
compiler `b20a54ee` reproduces all 42 native densities. The static Enzyme pass
then aborts in the inlined status function on an integer subtraction it cannot
differentiate ("cannot handle unknown binary operator"). The historical model
`12bdb394` emitted by the same compiler fails identically, while its
`7ae4081078` emission passes. So the trigger is the compiler change, not the GP
basis recipe. No gradient, sanitizer or C stage could run. The evidence and
bisection are in `evidence/current-model-b20a/`.

The cause was in libEnzyme's type analysis. The Enzyme owner's repair,
published as libEnzyme `404f3acb`, makes an integer field of an aggregate that
a call returns an integer when every value taken from it stays one. With an
LLVM 21 build of it, the same emitted source passes with static activity:

- AddressSanitizer passes at 42 points and 20 repetitions each.
- The R comparison passes: density within 1.39e-9 of the oracle, gradients
  within 7.2e-9 (scaled) of finite differences, and the full-Stan attribution
  residual within 3.8e-12 (scaled).
- Exported with the six-patch LLVM-CBE, the largest C stack frame is 2.9 KB.
  The gcc-built library passes the same R comparison, bit-identical to native
  code. The compiler owner's read-only check compares all 126 saved values as
  IEEE 754 bits, signed zeros included (`saved-output-bits.json`).
- The densities equal those of the accepted `12bdb394` emission at all 42
  points; the gradients at four points differ by at most 1.1e-16.

Enzyme still warns five times about mismatched activity, for constant array
lengths placed in an active array value; an integer has no derivative, so the
gradient is unaffected. C was not rerun under AddressSanitizer. The evidence is
in `evidence/current-model-404f/`.

To reproduce the full compiled comparison after that support is available,
set the toolchain variables documented by `run.sh`, then run from the EpiNow2
repository root:

```sh
bash inst/dev/rk/nb2/run.sh .cache/rk/nb2-reproduction \
  .cache/rk/reference-model.rds
```

The reference RDS is the compiled full upstream model from
`../check_reference.R`. The driver evaluates matched unconstrained points with
zero chains. It records ordinary Enzyme gradients, independent R and compiled
finite differences, and a diagnostic attribution of upstream's implicit-root
gradient difference. No diagnostic derivative replaces the emitted gradient.
Set `RK_EXPORT_FORMAT=llvm` to use the preserved ordinary-Enzyme LLVM driver
without invoking CBE; this route does not establish portable C acceptance.
Both routes run the standalone safety check after the numerical comparison.

The probe ABI adds family and fixed dispersion after the previous packed data
payload. It is internal evaluation scaffolding, not a public backend API.
The C adapter validates these fields, creates the single breakpoint level and
marshals inputs. The Enzyme wrapper supplies the fixed configuration settings
to the full emitted graph. Neither contains model equations or derivative
formulas. R's registered `.Call` interface supplies direct density and gradient
evaluation without a sampler dependency.

`check_sanitizer.sh` checks the same reference points through the actual packed
adapter, with 20 repetitions and byte comparisons of every input and repeated
output. It instruments every defined function in the post-AD LLVM with
AddressSanitizer. UBSan covers the C adapter and test driver; it does not add
source-level arithmetic checks to LLVM generated earlier. The original LLVM
remains unchanged. Syntax checks and a deliberately invalid-read probe verify
the harness instrumentation; these do not establish model memory safety.
