/* Native driver: check mode prints one line per point (index, status, then
   value, normaliser and gradient as little-endian hex); traj mode prints one
   line per point and trajectory (index, trajectory number, status, length,
   values as hex); time mode prints the nanoseconds per gradient for each
   repeat. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

uint32_t run_point(const uint8_t *blob, double *out);
double repeat_gradient(const uint8_t *blob, double *grad, uint64_t n);
uint32_t trajectory_count(void);
uint32_t run_trajectory(const uint8_t *blob, uint32_t port, double *out, uint64_t capacity,
                        uint64_t *length);

static void hex(const double *x, size_t n) {
  const unsigned char *b = (const unsigned char *)x;
  for (size_t i = 0; i < 8 * n; i++) printf("%02x", b[i]);
}

int main(int argc, char **argv) {
  FILE *f = fopen(argv[1], "rb");
  fseek(f, 0, SEEK_END);
  long size = ftell(f);
  fseek(f, 0, SEEK_SET);
  uint8_t *all = aligned_alloc(16, (size + 15) & ~15L);
  if (fread(all, 1, size, f) != (size_t)size) return 2;
  uint64_t n;
  memcpy(&n, all, 8);
  uint8_t **blob = malloc(n * sizeof *blob);
  uint64_t off = 8;
  for (uint64_t i = 0; i < n; i++) {
    uint64_t len;
    memcpy(&len, all + off, 8);
    blob[i] = all + off + 8;
    off += 8 + len;
  }
  double out[4096];
  if (!strcmp(argv[2], "check")) {
    for (uint64_t i = 0; i < n; i++) {
      uint64_t q_n;
      memcpy(&q_n, blob[i], 8);
      uint32_t s = run_point(blob[i], out);
      printf("%llu %u ", (unsigned long long)i, s);
      hex(out, 2);
      printf(" ");
      hex(out + 2, q_n);
      printf("\n");
    }
  } else if (!strcmp(argv[2], "traj")) {
    for (uint64_t i = 0; i < n; i++)
      for (uint32_t port = 0; port < trajectory_count(); port++) {
        uint64_t length = 0;
        uint32_t s = run_trajectory(blob[i], port, out, 4096, &length);
        printf("%llu %u %u %llu ", (unsigned long long)i, port, s, (unsigned long long)length);
        hex(out, s ? 0 : length);
        printf("\n");
      }
  } else {
    uint64_t i = strtoull(argv[3], 0, 10), iters = strtoull(argv[4], 0, 10);
    int reps = atoi(argv[5]);
    for (int r = 0; r < reps; r++) {
      struct timespec a, b;
      clock_gettime(CLOCK_MONOTONIC, &a);
      volatile double acc = repeat_gradient(blob[i], out, iters);
      clock_gettime(CLOCK_MONOTONIC, &b);
      (void)acc;
      printf("%.1f\n", ((b.tv_sec - a.tv_sec) * 1e9 + (b.tv_nsec - a.tv_nsec)) / iters);
    }
  }
  return 0;
}
