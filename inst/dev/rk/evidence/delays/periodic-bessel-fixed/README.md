# Periodic GP comparison with the Stan Math Bessel repair

All 33 periodic points pass the existing density and gradient bounds with
the published Stan Math repair. The original-header control reproduces the
saved reference, including its shortest-scale discrepancy. No RK equation,
generated library or acceptance tolerance changed.

| Maximum across 33 points | Original header | Fixed header | Bound |
| --- | ---: | ---: | ---: |
| Density-offset variation within a configuration | 8.68e-8 | 1.05e-11 | 1e-9 |
| Gradient residual, absolute | 3.46e-6 | 9.66e-8 | 5e-7 |
| Gradient residual, scaled | 4.63e-8 | 2.23e-8 | 2e-7 |

The residual uses the established attribution of Stan's implicit growth
derivative versus the RK model's finite Newton iteration. The raw maximum
gradient difference remains 0.610; it is retained in the result. This check
does not claim that those two growth differentiation algorithms are equal.

The full model uses StanHeaders 2.39.1 with only
`log_modified_bessel_first_kind.hpp` replaced by the exact published header
from `nsiccha/math` commit `f4a13d61fe7f63cb60b4b47a074feb1295c0133d`
(reviewed fix `d3a2b39f910b456502cef6ec9620c9a1717af7ed`). Its SHA256 is
`e1112121cebedea39b3c79c5d0b0d2e3636037ccce7130fc6c40058c404f9f35`.
The forced include and header guard select that implementation before any
other Stan header is read. The installed R packages remain unchanged.
The exception is removed only from this directory's
`reference-accepted.json`. Historical references, and references built with
the original installed header, retain it.

The control differs from the saved Stan reference by at most 1.14e-13 in
density and 1.14e-12 in gradients. The current compiled RK library is
bit-identical in both value and gradient to the accepted periodic library
at all 33 points. Its independent R-oracle error is at most 8.53e-13 and
its finite-difference gradient error is at most 1.87e-8 scaled. Repeated
calls, input preservation, malformed-input refusal and recovery pass.
There were no fits, chains or generated-quantity evaluations.

## Reproduce

From the repository root, prepare the existing model inputs and installed
headers on a host with R. The second argument names the directory containing
Stan's vendored `rapidjson/` headers, here from BridgeStan 2.9.0:

```sh
here=inst/dev/rk/evidence/delays/periodic-bessel-fixed
bash "$here/prepare.sh" .cache/rk/bessel-input \
  "$BRIDGESTAN/stan/lib/rapidjson_1.1.0"
```

`prepare.R` reads the existing cached full-model RDS. It removes only the
RStan services include and relocates the EpiNow2 external-header include;
the numerical model code is unchanged. The existing delay-data mapping
produces the JSON input for each configuration. The archive records all
input hashes and the exact installed dependency versions.

Under one compute token, run the two full-model builds and comparison. The
archive travels with the command; the target needs C++17 and Python, not R:

```sh
bash "$here/run.sh" .cache/rk/bessel-input.tar.gz .cache/rk/bessel-check
```

Each executable calls the existing benchmark's
`stan::model::log_prob_grad<true, true>` at the saved unconstrained points.
Separate processes evaluate the two header variants and repeat every call.
`compare.py` checks the original control and all fixed-header points before
writing the new reference without the Bessel exception.

Finally use `../check_compiled.py` with the current RK library and schema,
`--reference .cache/rk/bessel-check/reference-accepted.json`, and a fresh
`--output` file. No RK regeneration is needed for this reference repair.

The successful fleet job was `17e3954fb6904a45` on strato2, using GCC 15.2.0.
Both builds produced no warnings. This was an accuracy comparison, not a
performance benchmark or an R-package build-cost measurement. The receipt
and raw results are beside this file; `preservation.json` identifies the
complete durable inputs, executables and logs, including the first attempt
that stopped before evaluation because RapidJSON had not been staged.
