// LD_PRELOAD allocation counter by call site (diagnostic only). Same hooks
// and output as enzyme-9b12ed29-adoption/timing-scripts/alloc_counter.c; in
// addition every malloc/calloc/realloc made between alloc_counter_begin() and
// alloc_counter_end() is tallied by its caller's return address, and
// alloc_counter_end() appends one block per call to $ALLOC_SITES_OUT:
//   "# end <sequence>" then lines "<kind> <count> <object> <offset-hex>".
// Single-threaded use only.
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static long counts[8];
static volatile int active = 0;
static int sequence = 0;
extern void* __libc_malloc(size_t);
extern void* __libc_calloc(size_t, size_t);
extern void* __libc_realloc(void*, size_t);
extern void* __libc_memalign(size_t, size_t);
extern void __libc_free(void*);

#define SITES 4096
static struct { void* at; int kind; long n; } sites[SITES];
static void tally(void* at, int kind) {
  size_t h = ((uintptr_t)at * 2654435761u + kind) % SITES;
  for (size_t k = 0; k < SITES; k++, h = (h + 1) % SITES) {
    if (sites[h].n && (sites[h].at != at || sites[h].kind != kind)) continue;
    sites[h].at = at; sites[h].kind = kind; sites[h].n++;
    return;
  }
}

void* malloc(size_t n) {
  if (active) { counts[0]++; counts[4] += n; tally(__builtin_return_address(0), 0); }
  return __libc_malloc(n);
}
void* calloc(size_t a, size_t b) {
  if (active) { counts[1]++; counts[7] += a * b; tally(__builtin_return_address(0), 1); }
  return __libc_calloc(a, b);
}
void* realloc(void* p, size_t n) {
  if (active) { counts[2]++; counts[5] += n; tally(__builtin_return_address(0), 2); }
  return __libc_realloc(p, n);
}
void free(void* p) { if (active && p) counts[3]++; __libc_free(p); }
void* memalign(size_t a, size_t n) { if (active) counts[6]++; return __libc_memalign(a, n); }
void* aligned_alloc(size_t a, size_t n) { if (active) counts[6]++; return __libc_memalign(a, n); }
int posix_memalign(void** out, size_t a, size_t n) {
  if (active) counts[6]++;
  void* p = __libc_memalign(a, n);
  if (!p && n) return ENOMEM;
  *out = p;
  return 0;
}
void alloc_counter_begin(void) {
  memset(counts, 0, sizeof counts);
  memset(sites, 0, sizeof sites);
  active = 1;
}
void alloc_counter_end(long* out) {
  active = 0;
  memcpy(out, counts, sizeof counts);
  const char* path = getenv("ALLOC_SITES_OUT");
  if (!path) return;
  FILE* f = fopen(path, "a");
  if (!f) return;
  static const char* kinds[] = {"malloc", "calloc", "realloc"};
  fprintf(f, "# end %d\n", sequence++);
  for (size_t k = 0; k < SITES; k++) {
    if (!sites[k].n) continue;
    Dl_info info;
    if (dladdr(sites[k].at, &info) && info.dli_fname)
      fprintf(f, "%s %ld %s %lx\n", kinds[sites[k].kind], sites[k].n, info.dli_fname,
              (unsigned long)((uintptr_t)sites[k].at - (uintptr_t)info.dli_fbase));
    else
      fprintf(f, "%s %ld ? %lx\n", kinds[sites[k].kind], sites[k].n, (unsigned long)(uintptr_t)sites[k].at);
  }
  fclose(f);
}
