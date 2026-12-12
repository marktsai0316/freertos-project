#include <stdio.h>
#include <stdarg.h>

void vLoggingPrintf(const char *pcFormat, ...)
{
    va_list args;

    va_start(args, pcFormat);
    vprintf(pcFormat, args);
    va_end(args);

    fflush(stdout);
}