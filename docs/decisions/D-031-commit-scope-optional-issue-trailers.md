# D-031 — Commit scope is optional; issue numbers go in trailers only

**Status:** Decided · **Session:** ## · **Spec:** n/a (process) — detailed in COMMITS.md

**Decided.** A commit subject must have a type. A scope is included when the change sits within a
pipeline phase, and is drawn only from COMMITS.md's scope table. It is omitted when the type already
says where. Issue numbers never appear in the subject: `Refs: #N` marks a commit as part of the work
on an issue, and `Closes: #N` goes on the logical commit that finishes it.

**Rejected.**

- *Scope mandatory, as COMMITS.md previously stated.* Uniform and trivially checkable by a hook.
  Rejected because it produces `build(build): ...` and `test(test): ...`, which repeat the type and
  add nothing. COMMITS.md's own `build:` example already broke the rule, which is evidence the rule
  was wrong rather than the example.
- *Issue number as the scope — `fix(#2)`.* The style used in commits before this entry, and GitHub
  links it to the issue. Rejected because it gives scope two meanings and drops the phase, so the
  subject no longer says what was fixed. `git log --grep="(lex"` misses these commits.
- *Open scope vocabulary — any meaningful word, such as `feat(token)`.* More expressive. Rejected
  because search depends on consistent spelling; `token` and `lex` would split one phase's history
  in two. A new word needs a new table row.

**Why.** GitHub recognises issue references anywhere in the message, including trailers with a colon
(`Closes: #10`), so moving them to the end loses nothing. Keeping the subject to type and phase keeps
it short and searchable, and trailers already hold the decision references.

**Consequences.**

- COMMITS.md: the scope table loses its `build` row; the subject rules say type is mandatory and
  scope conditional; the trailer section distinguishes `Refs: #N` from `Closes: #N`.
- Earlier `fix(#N)` commits stay as they are (Rule 4). They remain linked on GitHub but are not
  found by phase searches.
- The deferred `commit-msg` hook's scope group becomes optional.

**Revisit if.** Phase searches turn out not to be used in practice, or a scope-less commit type
proves ambiguous often enough that a mandatory scope would have prevented real confusion.

**Reference.** GitHub Docs, "Linking a pull request to an issue" (closing keywords in commit
messages, optional colon).
