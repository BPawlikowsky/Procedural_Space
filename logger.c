#include "include/logger.h"
#include <stdarg.h>
#include <stdio.h>

void logDebug(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    vprintf(fmt, args);

    va_end(args);
}
