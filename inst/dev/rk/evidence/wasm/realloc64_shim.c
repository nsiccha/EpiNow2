/* Measurement-only stand-in for an Enzyme fix, not part of any delivery.
   Enzyme's cache growth declares realloc(ptr, i64) on every target
   (CreateReAllocation, Utils.cpp); on wasm32 size_t is 32 bits, so wasm-ld
   turns those calls into traps. build_w32.sh renames them to this. */
#include <stdint.h>
#include <stdlib.h>

void *rk_measure_realloc64(void *p, uint64_t n) {
  return n > SIZE_MAX ? 0 : realloc(p, (size_t)n);
}
