// Dumps exit codes to stdout in a specific format consumed by the test harness

#include "exit_codes.h"

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the stringified enum name
static const char *exit_codes_to_str_(enum KRMExitStatus exit_code);

// Dump exit codes to stdout
[[noreturn]] void exit_codes_dump(void)
{
#define X(_1, _2, VAL) \
        static_assert(KRAMA_SUCCESS == 0, KRAMA_STR(SUCCESS) "=" KRAMA_STR(VAL) "; should be 0");
        KRAMA_XSUCCESS
#undef X

#define X(_1, _2, VAL)                            \
        static_assert(KRAMA_ERR(USAGE) == 2, /**/ \
                      KRAMA_ERR_STR(USAGE) "=" KRAMA_STR(VAL) "; should be 2");
        KRAMA_XUSAGE
#undef X

        // Test harness treats exit code 1 as a sanitizer error so kramac doesn't
        // use it
#define X(CODES, LABEL, ...)      \
        static_assert(CODES != 1, \
                      LABEL "=1; reserved, test harness reports 1 as a sanitizer error");
        KRAMA_EXIT_CODES
#undef X

        // UNKNOWN must be the enumerator with the largest value. The switch in
        // `exit_codes_tostr_` ensures no other enumerator has the same value
#define X(CODES, LABEL, ...) \
        static_assert(CODES <= KRAMA_ERR(UNKNOWN), "Found " LABEL " after " KRAMA_ERR_STR(UNKNOWN));
        KRAMA_EXIT_CODES
#undef X

        // Dump error codes to stdout, the format is `<VALUE> <STRING>`, the test
        // harness reads this output to build the map for its checks.
        // Should the format change, the harness would need to be updated as well
        //
        // NOTE:
        // Label could have been used directly, the call to `tostr` gives a way
        // to check for duplicates at comppile time and reports the duplicates
        // by name
#define X(CODES, ...) printf("%d %s\n", CODES, exit_codes_to_str_(CODES));
        KRAMA_EXIT_CODES
#undef X

        // The test harness depends on this output being correct. A quiet
        // fail to write leads to an incorrect map there so checking for
        // issues
        fflush(stdout);
        if (ferror(stdout) != 0) {
                fprintf(stderr, "Error %d: %s\n", errno, strerror(errno));
                exit(KRAMA_ERR(ENV));
        }

        exit(KRAMA_SUCCESS);
}

// Returns the stringified enum name
static const char *exit_codes_to_str_(enum KRMExitStatus exit_code)
{
        switch (exit_code) {
#define X(CODES, LABEL, ...) \
        case CODES:          \
                return LABEL;
                KRAMA_EXIT_CODES
#undef X
        }

        // Should be unreachable, any exit codes after UNKNOWN are checked at
        // compile time
        fprintf(stderr, "%s::%s::%d : Unknown/unhandled exit code: %" PRIu32 "\n", __FILE__,
                __func__, __LINE__, (uint32_t)exit_code);
        abort();
}
