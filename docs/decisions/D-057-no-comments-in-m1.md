# D-057 — M1 has no comments, and `#` is left unclaimed

**Status:** Decided · **Session:** 25 · **Spec:** v2 (M1); v1 §3.3's comments do not carry over

**Decided.** M1 source has no comment syntax. `#` is an unknown character, a lexical error (D-051).
Comments return once the operator list has settled whether `#` is wanted as an operator.

**Rejected.**

- *`#` comments in M1* (v1, `aside-notes-02` §4). Rejected: no M1 program needs a comment, and
  comments arriving later are purely additive. Reserving `#` for a possible operator is a
  reservation, not the reason.

**Why.** Principle 2: nothing in M1 needs them.

**Consequences.** Fixtures are described by their case manifest (`krama-notes-18`), not by inline
comments.

**Revisit if.** The operator list settles, or a fixture genuinely needs annotation the manifest
cannot carry.

**Reference.** `krama-notes-25` §1.
