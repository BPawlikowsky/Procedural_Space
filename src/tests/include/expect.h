#pragma once
#include <assert.h>
#include <stdio.h>

#define isDouble(x) _Generic((&x), double *: 1, default: 0)
#define isFloat(x) _Generic((&x), float *: 1, default: 0)

#define expect(a, e)                                                                               \
    (isDouble(a) == 1  ? expectDouble(a, e, __LINE__, __FILE__, __func__)                          \
     : isFloat(a) == 1 ? expectFloat(a, e, __LINE__, __FILE__, __func__)                           \
                       : (void)0)

void expectFloat(float actual, float expected, unsigned int line, const char *file,
                 const char *func);
void expectDouble(double actual, double expected, unsigned int line, const char *file,
                  const char *func);
