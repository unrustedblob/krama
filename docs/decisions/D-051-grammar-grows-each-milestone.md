# D-051 — The grammar grows each milestone

**Status:** Decided · **Session:** A-02 · **Spec:** supersedes D-018; empties v1 §12's restriction table

**Decided.** The lexer and parser know only the current milestone's constructs. Anything from a later
milestone is an error at the first phase able to see it: `*` in M1 source is an unknown character, a
lexical error, not an unimplemented feature rejected by the checker. Supersedes D-018.

**Rejected.**

- *D-018: the full grammar, with milestone restrictions enforced in the checker.* One grammar
  written once, every milestone gate in one place, no grammar churn between milestones. Rejected
  because, with milestones as small as D-048 makes them, it means building the whole parser and then
  rejecting most of it in the checker — the opposite of descoping.
- *"Not yet implemented" diagnostics for later constructs.* Friendlier messages. Rejected: they claim
  a feature the language does not have yet. Under D-048 there is no future language to point at,
  only the one built so far.

**Why.** A phase rejects what it is the first able to see. If the grammar holds only what exists, the
lexer and parser say exactly what the language is at each milestone, and nothing is built ahead of
its need.

**Consequences.**

- A fixture asserting that a construct is rejected fails the day the construct arrives. That is the
  corpus reporting that the language moved (D-050), not a broken test.
- Each milestone's grammar change is a spec v2 edit.
- CLAUDE.md §6's D-018 bullet is replaced in the same commit, so the rulebook never tells Claude to
  keep restrictions in the checker while the decisions say otherwise.
- D-018 has no entry file, so only its index row changes status.

**Revisit if.** A milestone needs to reject a construct it can parse but does not yet support — then
a checker-side gate returns for that case alone.

**Reference.** `aside-notes-02` §4.2, `aside-notes-04` §9; the phase rule from `krama-notes-11`.
