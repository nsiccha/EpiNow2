/* Minimal C runtime for the freestanding WebAssembly check: a size-class
   allocator over linear memory, memcpy/memset via bulk-memory, abort.
   Signatures follow the emitted kernel's own declarations (uint64_t sizes). */
#include <stdint.h>

extern unsigned char __heap_base;
static uintptr_t heap_top, heap_end;
static void *free_lists[64];

static void *morecore(uint64_t n) {
  if (!heap_top) {
    heap_top = ((uintptr_t)&__heap_base + 15) & ~(uintptr_t)15;
    heap_end = (uintptr_t)__builtin_wasm_memory_size(0) * 65536;
  }
  if (heap_top + n > heap_end) {
    uint64_t need = heap_top + n - heap_end;
    uint64_t pages = (need + 65535) / 65536;
    if (__builtin_wasm_memory_grow(0, pages) == (__SIZE_TYPE__)-1) return 0;
    heap_end += pages * 65536;
  }
  void *p = (void *)heap_top;
  heap_top += n;
  return p;
}

static int size_class(uint64_t n) {
  int c = 5;
  while (((uint64_t)1 << c) < n + 16) c++;
  return c;
}

void *malloc(uint64_t n) {
  int c = size_class(n);
  unsigned char *p = free_lists[c];
  if (p) free_lists[c] = *(void **)p;
  else if (!(p = morecore((uint64_t)1 << c))) return 0;
  *(uint64_t *)p = (uint64_t)c;
  return p + 16;
}

void free(void *q) {
  if (!q) return;
  unsigned char *p = (unsigned char *)q - 16;
  int c = (int)*(uint64_t *)p;
  *(void **)p = free_lists[c];
  free_lists[c] = p;
}

void *memset(void *d, uint32_t v, uint64_t n) {
  __builtin_memset(d, (int)v, (__SIZE_TYPE__)n);
  return d;
}

void *memcpy(void *d, void *s, uint64_t n) {
  __builtin_memcpy(d, s, (__SIZE_TYPE__)n);
  return d;
}

void *calloc(uint64_t n, uint64_t size) {
  void *p = malloc(n * size);
  if (p) __builtin_memset(p, 0, (__SIZE_TYPE__)(n * size));
  return p;
}

void *realloc(void *q, uint64_t n) {
  if (!q) return malloc(n);
  int c = (int)*(uint64_t *)((unsigned char *)q - 16);
  uint64_t have = ((uint64_t)1 << c) - 16;
  if (n <= have) return q;
  void *p = malloc(n);
  if (p) {
    __builtin_memcpy(p, q, (__SIZE_TYPE__)have);
    free(q);
  }
  return p;
}

void abort(void) { __builtin_trap(); }
