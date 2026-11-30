# D-046 — Decisions live one per file, indexed by a hand-kept README

**Status:** Decided · **Session:** 26 · **Spec:** n/a (process)

**Decided.** `docs/DECISIONS.md` is split into `docs/decisions/`. Each entry is its own file, named
`D-NNN-<slug>.md` with the slug taken from its title. `README.md` holds everything else: the
precedence rule, IDs, the index table, the template and *Notes on use*. The index is kept by hand.
IDs do not change, so every `D-###` in code, commits and trailers still resolves.

**Rejected.**

- *Keeping one file.* Nothing moves and every citation stays valid. Rejected because at 105 KB the
  file can no longer be read whole in one pass by the assistant, while the project context has to
  mirror the repository (`krama-notes-24` §7). Uploading the folder was a stopgap, not a fix.
- *Splitting by area — language, process, tooling.* Fewer files than one per entry. Rejected because
  decisions span areas (D-042 is process and layout at once), so the partition would become an
  argument of its own on every entry.
- *A generated index.* A `tools/` script building the index from each entry's header would keep a
  status in one place. Deferred rather than rejected: it is built when hand-keeping first drifts or
  gets tedious, not before.
- *Files named by ID alone (`D-014.md`).* Shorter, and immune to a title changing. Rejected: titles
  never change once decided, and a slug makes the folder listing read like the index.
- *Leaving `docs/DECISIONS.md` as a pointer to the folder.* Keeps old references readable. Rejected:
  no file is carried that nothing needs, and the notes cite IDs, which the index resolves.

**Why.** The record is read when a decision is cited. One file per entry means a session reads only
the entries it cites, and each file mirrors cleanly. The cost — a status held in two places — is
accepted while the index is a few dozen rows kept by hand, because the fix, generating it, is cheap
to add once it is needed.

**Consequences.**

- The split commit is mechanical: entries verbatim, headings promoted from `###` to `#`, nothing
  else. History from before the split is `git log -- docs/DECISIONS.md`; git does not follow one file
  into many.
- Sixteen index rows have no body and so no file: D-001–D-008, D-010–D-013 and D-015–D-018. They
  predate full entries; their substance is recorded in spec v1 and the early notes.
- A status change touches two files, the entry's **Status** line and its index row, in the same
  commit.
- Pointers to the old file change where they are pointers: CLAUDE.md §1 and §6, STYLE.md's header
  and §3.1, COMMITS.md's `docs` type, PROJECT.md, and file pointers inside entries — D-032's rename
  set the precedent that pointers change while prose stays as written. Notes are records and keep
  their wording.
- A new decision is a new file plus an index row.

**Revisit if.** The index and an entry disagree on a status once — then generate the index from the
entries. Or the folder outgrows a flat listing.

**Reference.** Architecture Decision Records: Michael Nygard, *Documenting Architecture Decisions*
(2011), and adr-tools' `NNNN-slug.md` naming. Rust's RFCs and Python's PEPs at a larger scale.
`krama-notes-24` §7.
