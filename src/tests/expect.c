#pragma once
#include "include/expect.h"
#include <assert.h>
#include <stdio.h>

void expectFloat(float actual, float expected) {
    if (actual != expected) {
        printf("Actual: %f\nExpected: %f\n", actual, expected);
    }
    assert(actual == expected);
}
