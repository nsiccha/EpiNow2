# Allocation profile of the static GP gradient

The compiler owner counted heap allocations in the accepted static-activity GP
library (`../gp-static-952fea/`, model `8277d46c`, compiler `cec2f75896`,
libEnzyme `952fea4f`). An interposed allocator observer (`observe.c`) recorded
every allocation, reallocation and free the model library made. Nothing was
compiled for the model or the AD, nothing was timed, and no fits or chains
ran. Inputs and outputs were checked unchanged, and every tracked allocation
was freed.

## Findings

- **Allocation count:** in the largest staged case (length 100, 16 basis
  functions), one gradient makes 2,428 allocator requests, 2,370 of them
  reallocations. The primal makes 24. Cumulative requested bytes are 157,396,
  and peak live requested bytes are 90,512.
- **Where:** three nested GP tape buffers in the reverse pass each start empty
  and grow four times on each of 99 rows. Those three call sites account for
  1,188 reallocations. The tape also caches values read from the supplied basis
  (`gp-inner-tape.ll.txt`).
- **Basis preparation:** the public length query computes the basis and
  discards it, then the fill computes it again. This affects preparation only,
  not staged gradient calls.
- **Primal arrays:** the generated C++ uses separate owner and data allocations
  for each temporary array (12 arrays in the largest staged primal).

Requested bytes count every reallocation request. They are not copied bytes or
resident memory. How much of the 73.9 µs gradient time these allocations cost
is not measured, and Stan was not profiled, so no Stan-versus-RK allocation
ratio is claimed.

## Next steps (owner's proposal, not implemented here)

The primary owner is Enzyme's generic cache and loop-tape analysis. The
proposal is to use this inner loop as a reproducer for sizing tape from
runtime-known extents, and to avoid caching recomputable read-only values. A
possible change to how ReactiveKernels stores arrays comes second, after the
tape cause.

## Files

`findings.json` summarises the measurements. `receipt.json` holds commands,
limits and input/output hashes. `ir-inventory.json`, `symbols.txt` and the
three `gp-inner-*.txt` excerpts tie call sites to IR and source lines.
`observer-selftest-failure/` keeps the observer's first self-test failure and
its correction, made before any model was profiled. The two `observe.so` builds
and the 860 KB raw `allocations.json` are pinned by hash in `preservation.json`
and kept in the durable copy it names. Paths inside the files refer to the
owner's workspace.
