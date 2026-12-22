#include "include/expect.h"
#include <stdlib.h>

static void _assertion(const char *file, const char *func, unsigned int line) {
    fprintf(stderr, "Assertion failed at: %s:%u:%s()\n", file, line, func);
    abort();
}

void expectFloat(
    float actual,
    float expected,
    unsigned int line,
    const char *file,
    const char *func) {
    if (actual != expected) {
        printf("Actual: %f\nExpected: %f\n", actual, expected);
        _assertion(file, func, line);
    }
}

void expectDouble(
    double actual,
    double expected,
    unsigned int line,
    const char *file,
    const char *func) {
    if (actual != expected) {
        printf("Actual: %f\nExpected: %f\n", actual, expected);
        _assertion(file, func, line);
    }
}
