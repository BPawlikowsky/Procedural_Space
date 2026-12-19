#include "include/logger.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

static void getTimeStr(char *buffer) {
    struct timeval tp;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 50, "[%d-%m-%Y][%H:%M:%S", t);

    gettimeofday(&tp, NULL);

    long milis = (tp.tv_sec * 1000 + tp.tv_usec / 1000) - (now * 1000);

    sprintf(buffer, "%s:%04ld]", buffer, milis);
}

void logDebug(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    char buffer[50];

    getTimeStr(buffer);

    printf("%s[DEBUG] ", buffer);
    vprintf(fmt, args);

    va_end(args);
}
