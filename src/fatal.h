// Fatal path handling for program vs system errors

#ifndef KRAMA_FATAL_H
#define KRAMA_FATAL_H

#include <stdio.h>

#include "exit_codes.h"

// Possible paths for the `fatal` function to take on encountering an error
enum FatalPath {
        FATAL_PATH_EXIT,
        FATAL_PATH_ABORT,
};

// Prints a message and exits the program based on `action` with status `ecode`.
// Best called indirectly using the `FATAL` macro
[[noreturn]] void fatal(enum FatalPath action, enum KRMExitStatus ecode, const char *msg, ...);

// Wrap the call to `fatal`; call-site capture + stringification; `fatal_path`
// read twice
#define FATAL(cond, fatal_path, ...)                                                   \
        do {                                                                           \
                if ((cond)) {                                                          \
                        fprintf(stderr, "%s::%s::%d :", __FILE__, __func__, __LINE__); \
                        if ((fatal_path) == FATAL_PATH_ABORT) {                        \
                                fprintf(stderr, "\nCondition: ( %s )\n", #cond);       \
                        }                                                              \
                        fatal((fatal_path), __VA_ARGS__);                              \
                }                                                                      \
        } while (false)

#endif // KRAMA_FATAL_H
