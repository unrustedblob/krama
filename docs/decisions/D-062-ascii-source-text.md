# D-062 — Source text is ASCII, and a non-empty file ends with a newline

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1)

**Decided.**

- Source text is ASCII. Any byte above 127 is a lexical error.
- Whitespace is space, tab and LF. CR, NUL and every other control byte are lexical errors, so CRLF
  line endings are rejected.
- A non-empty source file ends with LF.
- A printable character no token uses (`@`, `$`, a backtick) is an unknown character (D-051).

**Rejected.**

- *UTF-8 source* (C23). The eventual direction. Rejected for now: widening later is additive.
- *Accepting CRLF.* Pragmatic. Rejected: the toolchain is POSIX-only, and accepting CRLF later is a
  permitted relaxation.
- *Accepting a missing final newline* (C++11). Rejected: POSIX defines a line as ending in LF, and C
  requires it (C11 5.1.1.2). Editors can be configured; a language rule is the contract.

**Why.** Line the source up with C and POSIX, starting from the strictest form.

**Consequences.** The final-LF rule covers only non-empty files; an empty file is handled by
D-063.

**Revisit if.** Source needs to come from a non-POSIX toolchain, or identifiers widen past ASCII
(D-059).

**Reference.** C11 5.1.1.2; POSIX's definition of a line.
