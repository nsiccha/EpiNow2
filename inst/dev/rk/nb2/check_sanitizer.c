/* Repeated full-model calls through the same bounded packed-data adapter. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "model_api.h"

typedef struct {
    double q[2];
    const double *data;
    int64_t length;
    double value;
    double gradient[2];
} fixture;

#include "sanitizer-fixtures.h"

static int close_to(double actual, double expected, double tolerance) {
    return isfinite(actual) && isfinite(expected) &&
        fabs(actual - expected) < tolerance * (1.0 + fabs(expected));
}

int main(void) {
    const size_t count = sizeof(fixtures) / sizeof(fixtures[0]);
    const int repetitions = 20;
    const int trace = getenv("RK_CHECK_TRACE") != NULL;
    for (size_t i = 0; i < count; ++i) {
        const fixture *f = &fixtures[i];
        const size_t bytes = (size_t)f->length * sizeof(double);
        double *data = malloc(bytes);
        double q[2], first_value = 0.0, first_gradient[2] = {0.0, 0.0};
        if (!data) return 2;
        memcpy(data, f->data, bytes);
        memcpy(q, f->q, sizeof(q));
        for (int repeat = 0; repeat < repetitions; ++repeat) {
            double gradient[2] = {0.0, 0.0};
            if (trace) {
                fprintf(stderr, "Point %zu repetition %d: density\n",
                        i + 1, repeat);
                fflush(stderr);
            }
            double value = smoke_log_density(q, 2, data, f->length);
            if (trace) {
                fprintf(stderr,
                    "Point %zu repetition %d: gradient; value %.17g\n",
                    i + 1, repeat, value);
                fflush(stderr);
            }
            smoke_log_density_gradient(q, 2, data, f->length, gradient);
            if (memcmp(q, f->q, sizeof(q)) || memcmp(data, f->data, bytes)) {
                fprintf(stderr, "Input mutation at point %zu\n", i + 1);
                free(data);
                return 3;
            }
            if (!close_to(value, f->value, 1e-10) ||
                !close_to(gradient[0], f->gradient[0], 2e-6) ||
                !close_to(gradient[1], f->gradient[1], 2e-6)) {
                fprintf(stderr,
                    "Numerical failure at point %zu: %.17g [%.17g, %.17g]\n",
                    i + 1, value, gradient[0], gradient[1]);
                free(data);
                return 4;
            }
            if (repeat == 0) {
                first_value = value;
                memcpy(first_gradient, gradient, sizeof(gradient));
            } else if (memcmp(&value, &first_value, sizeof(value)) ||
                       memcmp(gradient, first_gradient, sizeof(gradient))) {
                fprintf(stderr, "Repeat mismatch at point %zu\n", i + 1);
                free(data);
                return 5;
            }
        }
        free(data);
    }
    printf("{\"points\":%zu,\"repetitions\":%d,\"sampler_chains\":0,"
           "\"inputs_bitwise_preserved\":true,\"repeats_identical\":true}\n",
           count, repetitions);
    return 0;
}
