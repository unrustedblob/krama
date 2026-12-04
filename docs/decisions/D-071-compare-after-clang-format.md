# D-071 — Emitted C is compared after clang-format normalizes both sides

**Status:** Decided · **Session:** 27 · **Spec:** v2 §8.4 · refines D-050

**Decided.** Before comparison, the emitted C and its expected file are each passed through
clang-format-19 with the repository's `.clang-format`. The two results must then match byte for
byte: the same characters and the same whitespace. The emitter's own layout is not part of the
contract. D-050 stays `Decided`; this says how its comparison is made.

**Rejected.**

- *Comparing the raw emitted text.* No extra tool in the loop. Rejected: every indentation or
  blank-line choice in the emitter becomes part of the contract, which is v1 §11.1's brittleness
  objection to golden C text.
- *A separate `.clang-format` for emitted C.* Rejected: the aim is identical bytes on both sides,
  not a particular style, and one configuration already gives that.
- *Normalizing whitespace with a script.* Rejected: it reimplements part of a formatter, worse.
- *Comparing tokens or a parsed form of the C.* Rejected: it needs a C parser in the harness.

**Why.** It keeps D-050's golden comparison while removing its cost: layout changes in the emitter
no longer rewrite every expected file.

**Consequences.**

- The harness needs clang-format-19, at the version D-067 pins, beside the compilers it already
  runs. Both sides pass through the same binary, so changing the configuration or the version never
  breaks a comparison on its own.
- Expected files may be stored in any layout.
- **What the formatter rewrites, the comparison cannot see.** If the configuration reorders includes
  or inserts braces, an emitter that gets either wrong still matches. Such a difference has to be
  caught by the compile check, or by a case written for it.
- The compile check (D-065, D-066) compiles the emitted C as kramac wrote it, not the formatted
  copy.

**Revisit if.** The formatter hides an emitter bug that a case should have caught.

**Reference.** `krama-notes-27`; D-050; v1 §11.1.
