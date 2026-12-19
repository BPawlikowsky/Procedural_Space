#include "include/expect.h"

void expectFloat(float actual, float expected, unsigned int line, const char *file,
                 const char *func) {
    if (actual != expected) {
        printf("Actual: %f\nExpected: %f\n", actual, expected);
        __assert_rtn(func, file, line, "actual == expected");
    }
}

void expectDouble(double actual, double expected, unsigned int line, const char *file,
                  const char *func) {
    if (actual != expected) {
        printf("Actual: %f\nExpected: %f\n", actual, expected);
        __assert_rtn(func, file, line, "actual == expected");
    }
}
