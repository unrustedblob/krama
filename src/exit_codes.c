// Dumps exit codes to stdout in a specific format consumed by the test harness

#include "exit_codes.h"

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the stringified enum name
static const char *exit_codes_tostr_(enum KRMExitStatus exit_code);

// Dump exit codes to stdout
[[noreturn]] void exit_codes_dump(void)
{
#define X(_1, _2, VAL) static_assert(SUCCESS == 0, STR(SUCCESS) "=" STR(VAL) "; should be 0");
        XSUCCESS
#undef X

#define X(_1, _2, VAL) static_assert(ERR(USAGE) == 2, ESTR(USAGE) "=" STR(VAL) "; should be 2");
        XUSAGE
#undef X

        // Test harness treats exit code 1 as a sanitizer error so kramac doesn't
        // use it
#define X(CODES, LABEL, ...)      \
        static_assert(CODES != 1, \
                      LABEL "=1; reserved, test harness reports 1 as a sanitizer error");
        EXIT_CODES
#undef X

#define X(CODES, LABEL, ...) \
        static_assert(CODES <= ERR(UNKNOWN), "Found " LABEL " after " ESTR(UNKNOWN));
        EXIT_CODES
#undef X

        // Dump error codes to stdout, the format is `<VALUE> <STRING>`, the test
        // harness reads this output to build the map for its checks.
        // Should the format change, the harness would need to be updated as well
        //
        // NOTE:
        // Label could have been used directly, the call to `tostr` gives
        //   * An escape from a for loop over values from 0..KRM_EXIT_ERR_UNKNOWN
        //     which would miss the case of a new code placed after UNKNOWN
        //   * Compile time check for duplicate values - this is true even if the
        //     call never happens but -Werror -Wall ...
        //   * Silences -Werror-unused-function
        //   * At some point could become an exposed function to other parts of
        //     the transpiler
#define X(CODES, ...) printf("%d %s\n", CODES, exit_codes_tostr_(CODES));
        EXIT_CODES
#undef X

        // The test harness depends on this output being correct. A quiet fail to
        // write leads to an incorrect map there so checking for issues
        fflush(stdout);
        if (ferror(stdout) != 0) {
                fprintf(stderr, "Error %d: %s\n", errno, strerror(errno));
                exit(ERR(ENV));
        }

        exit(SUCCESS);
}

// Returns the stringified enum name
static const char *exit_codes_tostr_(enum KRMExitStatus exit_code)
{
        switch (exit_code) {
#define X(CODES, LABEL, ...) \
        case CODES:          \
                return LABEL;
                EXIT_CODES
#undef X
        }

        // Should be unreachable, any exit codes after UNKNOWN are checked at
        // compile time
        fprintf(stderr, "%s::%s::%d : Unknown/unhandled exit code: %" PRIu32 "\n", __FILE__,
                __func__, __LINE__, (uint32_t)exit_code);
        abort();
}
