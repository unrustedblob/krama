# D-065 — Emitted C compiles unchanged under every published C standard from C99 up

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1, architecture) · supersedes D-020

**Decided.**

- The C that kramac emits lies in the intersection of every published ISO C standard from C99
  upwards. C99 is the floor: `<stdint.h>` and `int32_t` arrived there.
- The compile check builds every fixture's C under `-std=c99`, `-std=c11`, `-std=c17` and
  `-std=c23`, each with `-pedantic-errors`. Only published standards, never `gnuNN` or drafts. A
  newly published standard joins once the toolchain supports it.
- The floor rises only by an entry naming the construct that forced it. A construct that can be
  written by hand below the floor (C23's `ckd_add`) never forces a rise on its own.

M1's emitted shape: `#include <stdint.h>`; `int main(void)` for the header; each `let` as
`const int32_t krmc_NAME = LITERAL;`; `return` passing its literal or mangled name through. No
`#line` directives yet.

**Rejected.**

- *C89.* Rejected: no exact-width types, so `i32` could only map to `int` or `long`, whose widths
  are minimums.
- *C23 only, matching kramac's own source* (D-019). Rejected: the emitted C should compile wherever
  C99 does, and nothing in it needs more.
- *Compiling under C99 alone.* Rejected: it misses anything a later standard removed or changed —
  C23's `()` meaning `(void)`, its new keywords, the end of K&R definitions.

**Why.** Build each C construct in as it is needed, from the oldest standard that holds it.
`-pedantic-errors` catches what is too new; the newer standards catch what was taken away.

**Consequences.**

- `main` returns `int`. POSIX guarantees `int` is at least 32 bits, so an `i32` passes through
  losslessly; the OS truncating the exit status to 0–255 is inherited and documented.
- `bool` waits for its milestone; `<stdbool.h>` works from C99 through C23.

**Revisit if.** A construct needed by the emitter is not available at the floor.

**Reference.** C23's changes in *Porting to GCC 15*; GCC's and Clang's C status pages.
