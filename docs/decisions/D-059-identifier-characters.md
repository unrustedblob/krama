# D-059 — Identifiers are ASCII letters, digits and `_`, not starting with a digit

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1)

**Decided.** An identifier starts with an ASCII letter or `_`, followed by any number of ASCII
letters, digits or `_` — C's rule. `x`, `x1`, `_x` and `_9x` are identifiers; `2x` is not.

**Rejected.**

- *Unicode identifiers* (UAX #31, as Rust, Go, Python and C23 allow). Rejected for now: widening
  later is additive, narrowing would break programs.
- *Emoji in identifiers* (Swift, Julia). Not in UAX #31, so it would be a rule beyond it —
  permissive, needing a record. C++23 tightened emoji out after compilers had accepted them, the
  direction D-049 forbids.
- *No digits anywhere.* Rejected: needlessly narrow, and `i32` itself contains digits.

**Why.** Krama emits C, and C's own identifier rule is the narrowest useful one. Every C compiler
accepts it.

**Consequences.**

- `2x` lexes as one malformed literal (D-061), not as a number followed by a name.
- C's reserved identifiers (`_X`, `__x`) and keywords are valid Krama names; the emitted name never
  collides with them (D-060).

**Revisit if.** Identifiers widen past ASCII — then UAX #31, normalization and confusables
(Trojan Source) come with it. Or number syntax grows towards `2x` meaning something (Julia's
`2x` as `2 * x`, C's suffixes).

**Reference.** UAX #31; WG14 N2836 (C23); C++23 P1949.
