# D-074 — Commit scopes name only parts of the tree that exist

**Status:** Decided · **Session:** 28 · **Spec:** n/a (process) — detailed in COMMITS.md

**Decided.** COMMITS.md's *Scopes* table lists only scopes the code and history use: `cli` and
`test`. A new scope arrives as a row in the same commit as the first code it names, and the
`commit-msg` hook's copy gains it in that commit. An entry is written only when a scope's name or
boundary is contested.

**Rejected.**

- *Scopes listed ahead of the code* — the table until now: `lex`, `parse`, `ast`, `check`,
  `codegen`, `interp`, `rt`, `arena`, `diag`. One table, settled once, and searches consistent
  from the first commit. Rejected: three of the nine named code later culled or clobbered, and the
  rest name phases whose boundaries are not yet known. `diag` already fails to fit `fatal`, the
  first code that reports a failure.
- *An entry for every new scope.* Every addition recorded. Rejected: most scope names are obvious
  when their code lands, and the index keeps entries for choices a reasonable person could have
  made otherwise (*Notes on use*).

**Why.** D-073 applied to the commit vocabulary: a scope names part of the tree, so it follows the
tree (D-048).

**Consequences.**

- *Scopes* drops `lex`, `parse`, `ast`, `check`, `codegen`, `interp`, `rt`, `arena` and `diag`,
  which name no code, and `spec`, which names documents the `docs` type already covers. `spec` was
  used in the first weeks alongside `docs(style)` and `docs(decisions)`, and every documentation
  commit since has been plain `docs:`. The hook's copy is trimmed in the same commit.
- COMMITS.md's examples are drawn from the history, since examples using removed scopes would fail
  the hook.
- `fatal`'s scope is settled on `m1/fatal-cleanup`; its commits are scope-less until then (D-031).
- D-031 stands: the vocabulary is still closed. This decides only when a word enters it.

**Revisit if.** Commits land scope-less because a phase's row was missed, twice.

**Reference.** D-031; D-048; D-073; `krama-notes-23` §5.
