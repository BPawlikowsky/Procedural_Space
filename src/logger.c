#include "include/logger.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

static void getTimeStr(char *buffer, size_t size) {
    struct timeval tp;
    gettimeofday(&tp, NULL);
    struct tm *t = localtime(&tp.tv_sec);
    size_t n = strftime(buffer, size, "[%d-%m-%Y][%H:%M:%S", t);

    long milis = tp.tv_usec / 1000;

    snprintf(buffer + n, size - n, ":%04ld]", milis);
}

void logDebug(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    char buffer[50];

    getTimeStr(buffer, 50);

    printf("%s[DEBUG] ", buffer);
    vprintf(fmt, args);

    va_end(args);
}
