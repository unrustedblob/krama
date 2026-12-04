# D-072 — Clobbered means removable; superseded means the reasoning carries on

**Status:** Decided · **Session:** 28 · **Spec:** n/a (process) — supersedes D-047

**Decided.** An entry leaving the record takes one of two statuses, decided by one test: what is
lost if the entry is removed.

| Status | Test | Example |
|---|---|---|
| `Clobbered by D-###` | Removing it leaves everything built and maintained true | D-012, removed by D-057 |
| `Superseded by D-###` | Removing it loses the reasoning, or how the current answer evolved | D-018, replaced by D-051 |

A clobbered entry is not consulted when its ground returns. A new decision there is the first on
its subject. The status names the decision that removed or replaced it.

**Rejected.**

- *D-047's boundary: same ground or different ground.* It sorted the descope's plain cases, such as
  D-014, which no M1 decision touches. Rejected because it misfiles a decision that removes a
  construct on the same ground without answering it: D-012 by D-057, D-007 by D-049, D-006 by
  D-050. Each is the same ground, yet none of the newer entries answers the old question, so
  `Superseded` would claim a replacement that does not exist. That is the claim D-047 itself
  rejected `Superseded` for.
- *D-047 kept, the three marked `Superseded`.* No new entry. Rejected for the same reason: the
  index would point at answers that were never given.
- *A clobbered entry as the first place to look when its ground returns* (D-047's **Why**).
  Rejected: the build drives the spec (D-048), so a returning construct is decided against what
  is built then, not resumed from an earlier answer. The entry stays readable; it is not the
  starting point.

**Why.** An entry earns its place in the index by explaining something true now, or how something
true now came to be. A clobbered entry does neither; a superseded one does the second.

**Consequences.**

- D-047 becomes `Superseded by` this entry, in its file and index row together.
- Carried over from D-047: an entry and its index row change status in the same commit (D-046); a
  clobbered or superseded entry's text is never edited, only its status.
- The status values are unchanged.
- The existing rows pass the test: D-003 and D-024–D-029 clobbered by D-052; D-018, D-020 and D-030
  superseded.
- The M1 sweep: D-006 by D-050, D-007 by D-049, D-012 by D-057; D-008, D-009, D-010, D-013, D-014,
  D-015, D-016, D-017 by D-048.

**Revisit if.** An entry whose removal leaves everything true still carries reasoning that a later
decision needs, twice.

**Reference.** D-047; `aside-notes-02` §7; `krama-notes-28`.
