# Static Enzyme activity for the GP graph

This records the compiler owner's check of the current single model
(`../../generated/primary.jl`, `8277d46c`) with static Enzyme activity.
The C++ comes from compiler `cec2f75896`, which is numerically identical to
the landed `b20a54ee`. The Enzyme plugin is libEnzyme `952fea4f`, which contains
the landed static repair for constant data. The only source change is in the
Enzyme wrapper: `wrapper-static.patch` removes `enzyme_runtime_activity` from
the original, full and staged gradient requests. Only `q` is active; all data
and the supplied basis are constant.

## Native LLVM: pass

- 16 fixtures pass, covering the Poisson branch. The NB2 branch is in the same
  source but is not exercised here.
- The largest scaled difference from independent finite differences is
  1.81e-8.
- Original, full and staged gradients agree exactly.
- Repeated calls reuse the same caller buffers: 48 instances, 330 densities and
  158 gradients. Input bytes are checked after every call, and repeated outputs
  are byte-identical.
- 14 short-basis cases each return the bounds status, then recover on the same
  instance.
- The 306 native Julia assertions are inherited from the unchanged model,
  compiler and source, not rerun.

## Portable C: failed

LLVM-CBE (`f7ca4611`) aborts while lowering `diffegp_original`, on the
unsupported intrinsic `llvm.experimental.cttz.elts`. The compiler owner tracks
this in snag `llvm-cbe-cttz-el-810b5534`. Native acceptance does not carry over
to portable C. This failure record is kept unchanged. A later export of the
same IR with a repaired LLVM-CBE passes; see `../gp-static-portable-c/`.

## Timing (`benchmark-native/`)

Median warm gradient times in microseconds, five randomised rounds, with no
compilation, fits or chains:

| Fixture | Static staged | Runtime staged | Static original | Stan cached |
|---|---:|---:|---:|---:|
| `gp_off` | 9.0 | 10.1 | 8.7 | 7.1 |
| `default_GP_prior_settings` | 11.8 | 12.2 | 14.1 | 8.0 |
| `more_basis` | 14.7 | 16.0 | 21.7 | 7.8 |
| `SE_length100_basis16` | 73.9 | 77.9 | 121.1 | 16.5 |

Static and runtime gradients agree to 1.9e-15 (scaled). The static versus
runtime comparison mixes two changes, the plugin and the activity mode, so it
does not isolate either. These times use the inlining compiler, so they are not
comparable with the earlier staging table in `../../benchmark/README.md`. Raw
differences from Stan's implicit-root gradient remain recorded and are not
substituted.

## Files

Receipts, scripts, logs, the wrapper patch, the new `gp_basis` cut and the
benchmark are kept byte-for-byte. Their absolute paths refer to the owner's
workspace. `primary.jl`, `basis.patch` and `fixtures.json` are identical to the
repository copies. `preservation.json` pins every original file, including the
full-size emitted sources, IR and libraries that are not kept here, and names
the durable full copy. `benchmark-native/` holds the final run. `benchmark/`
holds an earlier variant of the script, which also planned portable C backends.
It has no results or run log.
