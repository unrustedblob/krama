// Implementation of the fatal exit paths

#include "fatal.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "exit_codes.h"

[[noreturn]] void fatal(enum FatalPath action, enum KRMExitStatus ecode, const char *msg, ...)
{
        va_list args;
        va_start(args, msg);
        vfprintf(stderr, msg, args);
        va_end(args);
        fprintf(stderr, "\n");

        if (action == FATAL_PATH_ABORT) {
                abort();
        }
        exit(ecode);
}
