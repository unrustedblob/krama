# D-061 — Integer literals are decimal, with no leading zero

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1)

**Decided.** An integer literal is a run of decimal digits with no leading zero, except `0` itself.
`010` is a lexical error. A digit run with letters or `_` attached (`2x`, `2u`) is one malformed
literal, also a lexical error.

**Rejected.**

- *C's octal reading of `010`.* Rejected: it gives 8, a long-standing trap.
- *Hex, binary, digit separators and suffixes in M1.* Rejected: nothing in M1 needs them, and each
  can arrive additively.
- *Splitting `2x` into a literal and a name.* Rejected: the error would surface in the parser as
  something confusing; scanning the whole word gives a clear lexical error.

**Why.** Principle 4: the strictest form first. Leading zeros and attached letters are rejected now
so that either can later be given a meaning without reinterpreting a program.

**Consequences.** Range checking against `i32` stays parked until kramac transpiles.

**Revisit if.** Another radix, a separator or a suffix is needed.

**Reference.** Maximal munch (Dragon Book §3.5); C's "invalid suffix on integer constant".
