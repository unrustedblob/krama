# D-073 — STYLE.md records only what the code exercises

**Status:** Decided · **Session:** 28 · **Spec:** n/a (implementation)

**Decided.** STYLE.md holds formatting, the reservations the C standard and POSIX make, and the
conventions the code in the tree exercises. Nothing ahead of the code. A rule enters with the
first code that needs it.

**Rejected.**

- *`aside-notes-04` §4's test: a rule stays if the tree or the next stage obeys it; examples stay.*
  It cut only the arena. Rejected: it kept rules for code not yet written, and examples naming
  things that do not exist.
- *STYLE.md 1.11 as an aspirational guide.* Complete, read from prior art. Rejected: a convention
  chosen before its trade-offs are met is a guess, and a guess cannot be reviewed against.

**Why.** The build drives the spec (D-048); it drives the style the same way. A convention is
understood by meeting the problem it solves.

**Consequences.**

- STYLE.md 1.12 cuts to formatting, reservations, and what `src/` does. Section numbers stay
  stable; a gap is a removed rule, and version 1.11 in git keeps it as prior art (design
  principle 3).
- Explanations of C semantics are not rules and leave STYLE.md.
- A rule returns through a review finding or a `/ground-up` packet, so it arrives with its reason.
- Examples in STYLE.md come from the tree.

**Revisit if.** Reviews repeatedly find the same problem with no rule to cite.

**Reference.** D-048; D-049; `aside-notes-04` §4.
