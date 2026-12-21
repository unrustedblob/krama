// ---------------
// Public Contract
// ---------------
// kramac's exit statuses — the contract between this binary and whatever runs
// it

#ifndef KRAMA_EXIT_CODES_H
#define KRAMA_EXIT_CODES_H

#define KRAMA_CONCAT_IMPL(A, B) A##B
#define KRAMA_CONCAT(A, B) KRAMA_CONCAT_IMPL(A, B)

#define KRAMA_STR_IMPL(E) #E
#define KRAMA_STR(E) KRAMA_STR_IMPL(E)

// The prefix to every exit code
#define KRAMA_PREFIX KRM_EXIT_

// Prefix for the error exit codes
#define KRAMA_ERR_PREFIX KRAMA_CONCAT(KRAMA_PREFIX, ERR_)

// Generate the success enum, it has the distinct pattern while (so far)
// the remaining exit codes are of the `ERR` variety
#define KRAMA_SUCCESS KRAMA_CONCAT(KRAMA_PREFIX, SUCCESS)

// Generate the error enum
#define KRAMA_ERR(E) KRAMA_CONCAT(KRAMA_ERR_PREFIX, E)

// Stringify the enum name
#define KRAMA_ERR_STR(E) KRAMA_STR(KRAMA_ERR(E))

// Produce X macros for explicitly assigned exit codes
#define KRAMA_XSUCCESS X(KRAMA_SUCCESS, KRAMA_STR(KRAMA_SUCCESS), 0)
#define KRAMA_XUSAGE X(KRAMA_ERR(USAGE), KRAMA_ERR_STR(USAGE), 2)

// Produce X macros for exit codes with derived values Example:
//     XERR(NOOP) => X($PREFIX$ERR_NOOP, "$PREFIX$ERR_NOOP")
// Read `$PREFIX$` as whatever PREFIX expands to
#define KRAMA_XERR(E) X(KRAMA_ERR(E), KRAMA_ERR_STR(E))

// Generates the X macros for the exit codes. The exit codes are:
//     SUCCESS: exited successfully or on expected path
//     USAGE: kramac invoked incorrectly e.g., with an invalid option
//     INPUT: bad input to program e.g., providing a non-existent file
//     OOM: allocation failure
//     ENV: machine/environment failure e.g., could not `stat` file
//     INTERNAL: bug in kramac e.g., returning from outside an expected exhaustive
//               switch
//     UNKNOWN: Sentinel, using this is a good indicator a new class of exit code
//              is needed
#define KRAMA_EXIT_CODES                                \
        KRAMA_XSUCCESS                                  \
        KRAMA_XUSAGE                                    \
        KRAMA_XERR(INPUT)                               \
        KRAMA_XERR(OOM)                                 \
        KRAMA_XERR(ENV)                                 \
        KRAMA_XERR(INTERNAL)                            \
        /* ------------------------------------------   \
           Add any new exit codes before this comment   \
           UNKNOWN should be the last enumerator in the \
           list                                         \
         */                                             \
        KRAMA_XERR(UNKNOWN)

enum KRMExitStatus {
#define X(CODES, LABEL, ...) CODES __VA_OPT__(=) __VA_ARGS__,
        KRAMA_EXIT_CODES
#undef X
};

// Dump exit codes to stdout and exit
// Compile time checks:
//     1. SUCCESS exits 0
//     2. USAGE error exits 2
//     3. None of the exit codes are 1
//     4. UNKNOWN is the last exit code in the list
[[noreturn]] void exit_codes_dump(void);

#endif // KRAMA_EXIT_CODES_H
