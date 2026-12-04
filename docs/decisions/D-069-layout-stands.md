# D-069 — The repository layout stays as it is; the story arc lives in `krama-book`

**Status:** Decided · **Session:** 25 · **Spec:** n/a (process)

**Decided.** No structural move. `docs/` holds the record; PROJECT.md and CLAUDE.md stay at the
root; `learn/`, `docs/review/`, `docs/quick-ref/` and `tools/hooks/` stay where they are. The story
arc is a separate repository, `krama-book`. Only `krama` reaches the project context.

**Rejected.**

- *`story/` for the record, `docs/` for a GitHub Pages arc* (`aside-notes-04` §7). Rejected:
  structural moves are messy at this point, and the repository had already grown its own layout.
- *The arc inside the repository.* Rejected: the arc is not the tool being built.

**Why.** The layout that exists works, and the arc is the programmer's informal record, not part of
the project's.

**Consequences.**

- The layout-move branch drops out of the descope's sequence.
- `krama-book` is opened in its own chat for blog review and never enters the context.
- If `krama-docs` is created and carries a copy of the spec, which copy is normative is decided
  then.

**Revisit if.** `docs/` needs to be published as a site.

**Reference.** `krama-notes-25` §1.
