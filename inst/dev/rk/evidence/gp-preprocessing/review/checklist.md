# GP basis staging: read-only review checklist

Base: downstream `inst/dev/rk/generated/primary.jl`, SHA256
`12bdb394acc271d941fcba60cf07285cc4f8212bbfb3dc9b66c39f3fb1afcdf0`.
Prototype owner: `/root/epinow2_model`; scratch `epinow2-gp-preprocessing`.
This reviewer has not edited models/compiler, run builds, tests, fits, or AD.
Execution acceptance belongs to the model worker and parent.

The public contract is RK's `docs/src/graphs.md` (an intermediate WANT can be
supplied as a later HAVE), `docs/src/bound-data.md` (refresh preparation when
bound data changes), and `docs/src/position-batching.md` (caller owns and refreshes
stage values). `docs/src/cpp.md` specifies borrowed contiguous vector inputs,
caller-owned outputs, runtime lengths, and separate ordinary-AD acceptance.

## One source and numerical order

- One named `gp_basis::Vector{Float64}` recipe contains the existing sine
  expression. The full density consumes that recipe; the staged density takes
  the same graph value through HAVE. No second authored density or derivative.
- Keep the basis expression's operation order and the existing `j` accumulation
  order: `value += basis * gp_spectral[j] * q[gp_offset + 2 + j]`.
- The data-only recipe must not depend on q, alpha/rho transforms, priors, cases,
  generation/reporting PMFs, breakpoints, or observation family. Its exact
  structural input list is `(gp_on, gp_M, gp_L, n_time, n_centre, gp_stationary,
  gp_future_fixed, gp_fixed_from)`.
- The same table serves Matérn 3/2 and squared-exponential spectra. Their spectral
  weights remain live model computation, as do all parameter-dependent terms.
- Ordinary q-gradient equivalence is the acceptance target. If a future caller
  differentiates gp_L or other preparation inputs, treating a supplied basis as
  constant does not include the derivative through preparation.

## Runtime grid and flattening

This is a structural explanation of the existing graph, not replacement source:

| GP state | Basis row count D |
|---|---|
| Off | 0 |
| Stationary, no future fixing | n_time |
| Nonstationary, no future fixing | n_time - 1 |
| Stationary, future fixing | n_centre + gp_fixed_from |
| Nonstationary, future fixing | n_centre - 1 + gp_fixed_from |

- Keep all sizes/flags/L as runtime inputs. The authored loops must not grow in
  source size when D or M changes.
- Flat index is `(t-1)*gp_M+j`, with time outer and basis index inner. First row
  occupies 1:M; row D ends at D*M. Producer and consumer must share this order.
- An independent R D×M matrix PHI maps to this vector as `as.vector(t(PHI))`,
  not `as.vector(PHI)`. This is an oracle-layout note, not authorization to copy
  the preprocessing into production R.
- With future fixing enabled, extending forecast n_time while holding n_centre
  and gp_fixed_from fixed preserves D and basis, while the forecast path grows.
  The stationary path repeats its last noise; the nonstationary path starts at
  zero, accumulates increments, then holds the last level.
- Preserve nonstationary centering over 1:n_centre in log_R. Basis grid length
  and this centering window are related but are not interchangeable.

## GP-off laziness

- Basis WANT returns an empty vector without evaluating sine, square root, or
  division by gp_L; without reading absent alpha/rho/eta q coordinates; and
  without evaluating an inactive D*M allocation request.
- Staged GP-off density must ignore all basis entries, including NaN entries
  and surplus storage. Invalid inactive GP numerical settings must not create
  a new error path merely because preprocessing is now a named recipe.
- Keep C ABI structural checks distinct: a nonempty vector with a null pointer
  or a negative length is an invalid descriptor even when its graph contents
  are unused. GP-off laziness does not waive the existing ABI contract.

## HAVE validation and storage

- The graph only reads its active D*M prefix. Too-short storage must fail at a
  required checked read; surplus entries are irrelevant. A cut that never reads
  the prefix should not reject it solely because of a new exact-size policy.
- Do not introduce global finiteness checks, parameter-domain restrictions,
  exact-size constraints or cache provenance validation without an existing
  contract or demonstrated semantic/technical necessity. Existing full-model
  wrapper/oracle domain assumptions do not automatically govern every public
  intermediate WANT/HAVE query.
- Supplying the typed intermediate must check its declared Vector{Float64}
  type; it must not silently convert a Float32 vector or view to satisfy HAVE.
  C ABI supplies a const-double pointer plus runtime length in selected HAVE
  order. Public C++ emission currently requires ordinary contiguous vectors.
- Native and compiled density/gradient must leave supplied basis and all other
  inputs unchanged, including after errors. The output of preprocessing belongs
  to the caller; a subsequent call must not release, overwrite, or retain a
  pointer into temporary call-owned storage as the cached basis.
- Bounds checks must remain before reads, and existing allocation guards must
  remain. Do not use a wrapped D*M product as proof of host buffer capacity or
  bypass guards/create dummy buffers to make a backend compile. Any new size
  restriction needs its own demonstrated necessity and scope.
- A sliced basis query validates what its selected graph actually requires.
  It must not acquire unrelated observation/likelihood inputs merely to perform
  whole-model validation. Conversely the full/staged density retains its own
  live input contracts.

## Refresh and review evidence (owned by model worker)

- Compare original/full/staged values and q gradients at matched points,
  including GP off, stationary/nonstationary, future fixing, M=1, larger M,
  different D and L, covariance choices, and empty observations where supported.
- Evaluate changed q with unchanged basis. Change each preparation dependency
  and regenerate when its effective grid changes. Do not bind data lengths or
  model values into generated source to make the staged program appear reusable.
- Reuse basis across changes to unrelated cases/PMFs/prior values/observation
  family; the rest of the density must still respond to those live inputs.
- Same-length stale bases cannot be detected from a raw vector. Document the
  caller's responsibility to refresh on preparation data changes; do not claim
  an automatic invalidation/cache mechanism that does not exist.
- Verify independent preparations can coexist and have independent storage.
  Preserve input bytes/repeats, and name any untested active observation branch.
- Inspect emitted basis and staged density: the former keeps runtime loops;
  the latter reads the supplied basis and does not recompute the sine table.

## Findings so far

Initial prototype `a6a440061a1ad4e874b0307bc1071f519be8b87a0c9487666db2005fba941a82`
keeps the original basis equation and accumulation order and correctly gates
GP-off work. It added an exact-length guard. Review initially endorsed that as
a proposed representation convention; parent correctly challenged its necessity.
That endorsement is withdrawn: checked prefix access supplies the required
safety, and surplus elements need not be rejected. The worker is revising the
prototype to prefix semantics.

The guarded prototype also used `throw(DimensionMismatch(...))`, which current
cpp_source cannot emit. This does not justify expanding the compiler merely to
support an unnecessary stronger constraint. No generic throw extension is
required for the revised prefix contract.

Final read-only review: revised source
`8277d46c602c1e5daae2f8b2fc7b54b5af16aafee1269bb79c3f8a364e7e1dab`, patch
`64360f2663e0f1f114af043d7c5ab0d10d4f3686005cd4654e4b34f0a18b2c65`.
No source-semantic blocker found. The revised patch introduces the named basis
producer and changes the consumer to an indexed read; it adds no validation
policy. The model worker's ordinary-Enzyme wrapper marks only q active and uses
the established runtime-activity option; supplied basis remains constant input.
Native/compiled numerical and ownership acceptance is pending that worker's
receipt. This review does not claim new active-NB2 evidence: its selected 16
fixtures exercise the Poisson branch, while the shared NB2 source remains intact.
