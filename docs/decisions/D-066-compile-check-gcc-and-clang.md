# D-066 — The compile check runs both GCC and Clang

**Status:** Decided · **Session:** 26 · **Spec:** n/a (testing)

**Decided.** Every fixture's emitted C is compiled by GCC and by Clang, each under every standard
D-065 names — eight compiles per fixture at M1. The compilers used are the floor versions (D-067).
Compiler commands are configuration, not names hardcoded in the harness.

**Rejected.**

- *Whatever `cc` is on the machine.* One compile per standard. Rejected: GCC and Clang differ in
  what `-pedantic-errors` diagnoses, so passing one proves nothing about the other.
- *Only the two ends of the standards range.* Fewer compiles. Rejected for now: the strict form
  first; narrowing to the ends later is a relaxation.

**Why.** "Compiles under C99 to C23" is a claim about compilers, not about one compiler.

**Consequences.**

- Debian names Clang by version (`clang-19`); hardcoding `clang` would break on the next machine,
  as D-037 warned.
- Eight compiles per fixture is cheap at M1's size; the cost grows with the corpus.

**Revisit if.** The compile check becomes the slowest part of `make check`.

**Reference.** D-037; `krama-notes-26`.
