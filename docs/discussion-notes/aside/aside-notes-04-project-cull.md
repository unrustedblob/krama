# Krama — Project-level changes: culling, staleness, layout

**Date:** 2026-10-23
**Status:** Discussion record. **Not normative.** Held as an aside so it does not collide with the
ongoing `m1/cli-args` work; upgraded to a `krama-notes` entry when the timing is right. Decision IDs
are assigned only when recorded.

> Where this and `DECISIONS.md` / `STYLE.md` / `COMMITS.md` / `CLAUDE.md` disagree, those win until
> the decisions here are recorded.

Follows `aside-notes-02-m1-descope` (the new M1) and `aside-notes-03-workflow-2` (pushing branches).

---

## 1. How to read this

- **§2** — the test applied: the two design principles turned on the project itself.
- **§3** — the arena cull and what it takes with it.
- **§4** — STYLE.md cleanup.
- **§5** — the spec.
- **§6** — stale notes.
- **§7** — layout: `spec/`, `story/`, `docs/`.
- **§8** — CLAUDE.md: keep it, and where.
- **§9** — sequencing.
- **§10** — decided on encounter.
- **§11** — conclusions.
- **§12** — standing lists: workflow 2.0 and the M1 descope.

---

## 2. The test

The two design principles from the descope, applied to what already exists:

- **Build drives the spec.** Nothing stays because it might be needed; it stays because something
  built needs it.
- **Follow the straight and narrow until we hit a fork.** No machinery ahead of its first use.

**What survives the test:**

| Element | Verdict | Why |
|---|---|---|
| Arena | **Cull** | Built and tested, but never initialized or used. The need has not arrived |
| Test harness | Stays | `main` takes a path argument, and that contract needs testing |
| Exit codes, `main`'s argument handling | Stay | In use; would have come regardless of language scope |
| Makefile | Stays, **with one edit** (§3.1) | |
| DECISIONS.md, PROJECT.md, STYLE.md, COMMITS.md | Stay, with edits | Valid with modifications, not stale |
| Spec v1 | Replaced by v2, kept frozen (§5) | |
| Notes | Some stale (§6) | |

---

## 3. The arena cull

### 3.1 What it takes with it

- **The unit test goes too.** `tests/unit_tests/test_arena.c` is the only unit test, and `make check`
  runs its binary. Removing the arena leaves the unit-test step with nothing to run, so **the
  Makefile does change** — the step is dropped. (The first plan assumed the Makefile stayed as it
  was; this was the gap.)
- **`fatal` stays.** Its largest caller goes, but `main` still `malloc`s the source buffer, so the
  OOM path and its exit class remain.
- **PROJECT.md *Deliberately incomplete*:** six rows go with it — block size, mark/release,
  alignment, ASan poisoning, test 2's capacity check, and the `CHECK` macro.
- **GitHub issues:** open arena issues (#11 has no recorded resolution) are **closed as "not
  planned"**, not left dangling.
- **Recovery:** removed code stays in history regardless; the last commit holding the arena is
  **tagged** first (for example `archive/arena-1`) so bringing it back is one command rather than a
  search.

### 3.2 Unit tests — parked

Wanted: a model far less verbose than the current one, ideally living in the same file as the
implementation. Not discussed now; taken up whenever unit tests are next needed.

Prior art for that discussion: Zig's `test` blocks and Rust's `#[cfg(test)]` modules both sit beside
the code they test. The existing `KRAMA_TEST_SUITE` guard is C's nearest equivalent.

### 3.3 Decisions likely clobbered — pending review

D-003 (arena), D-024 (fixed initial capacity), D-025 (`CHECK` stays a macro — it exists only in
`test_arena.c`), D-026 (`arena_reset` deferred), D-027 (separate header and buffer), D-028 (pointer
cursor), D-029 (zero-size aborts). **The programmer reviews before any is marked.**

### 3.4 `m1/fatal-cleanup`

A planned branch, left until it comes up. Noted only that its "make the arena's allocation failure
exit `OOM`" item disappears with the arena; the rename and prefix-convention items are unaffected.

---

## 4. STYLE.md cleanup

**The test:** a rule stays if code in the tree, or the next stage, obeys it.

**Goes or changes:**

- §9.2, the arena, in full.
- Arena references in the rules: §9.1 ("most phases allocate from the arena"), §9.5's `arena`
  lifetime word, §3.6's "Decided so far: `struct Arena` opaque", §14's checklist line.

**Stays:** examples that name things not yet in the tree (`arena_alloc`, `struct Arena` in §2,
§2.4, §3.5, §3.6). They illustrate a rule; they do not state one.

**Existing drift, fixed in the same pass** (at least for now):

- §12 calls target chains and format gates "phase 2"; `make check` and `fmt_check` already exist.
- §13's "Build tooling — Phase 2" row, likewise.
- The version header's "Final for milestone 1".

---

## 5. The spec

v2 describes only the new M1 (`aside-notes-02` §8). **v1 stays in the repository, frozen** —
"dead" means not authoritative, not deleted. DECISIONS entries cite v1 by section (D-014's
*Spec: §7*, D-036's §11.1), and those citations must keep resolving.

---

## 6. Stale notes

### 6.1 What stale means

A stale note keeps its number and stays readable, but is not quotable as authority — it is read
only to review a past discussion. Anything still needed is **brought back from the dead** as a new,
valid note.

### 6.2 How it is marked

**A `[stale]` tag in the note's header, and in an index if one exists.** Paths never change.

**Rejected: a `stale/` folder.** Visible in a listing, but moving a note changes its path and breaks
every reference to it — D-032's rename showed that a stale pointer is a dead link — and bringing a
note back would change its path a second time. Using both a tag and a folder was also rejected: two
mechanisms for one fact.

### 6.3 Classification

| Notes | State | Why |
|---|---|---|
| 01–06 | `[stale]` | Consolidated into spec v1, which is replaced |
| 07, 08 | `[stale]` | "Milestone 2" now means something else entirely |
| 09 | Valid | Modified by workflow 2.0 |
| 10 | Valid | The rename |
| 11 | `[stale]` | §8 reconciles against v1's token set, which is gone |
| 12–20 | Valid | The harness |
| Asides 01–04 | Valid | |

**Note 11's live parts** — the token-buffer bound, the first-character rule, the error format,
stop-at-first — come back as a new note when the lexer stage needs them. That avoided inventing a
"partly stale" state.

The 12–20 classification rests on partial reading; any note found to depend on v1's language scope
gets the tag when found.

---

## 7. Layout

```
README.md            stays at the root
spec/                its own folder, as today — v2, with v1 frozen
story/
  notes/             krama-notes-NN-…
    aside/           aside-notes-NN-…
  DECISIONS.md
  STYLE.md
  COMMITS.md
  PROJECT.md
  CLAUDE.md
docs/                the story arc, published with GitHub Pages and Jekyll
```

- **`spec/` stays separate** from `story/`: normative versus the record, the split STYLE.md §3.1
  already argues for.
- **`README.md` stays at the root.** GitHub shows a README on the repository's front page only from
  the root, `.github/` or `docs/`; inside `story/` it would not render.
- **`docs/` for the story arc.** Blogging separately (Hashnode) was considered first; the arc now
  stays in the repository instead. The name fits: GitHub Pages publishes from a branch's root or its
  `/docs` folder, and anywhere else needs an Actions workflow. **Supersedes the GitHub-wiki choice
  in DR-OWED-A01-01** (`/ground-up`, `aside-notes-01` §8.4) for *Road to Krama*. Like the wiki, Pages on a free account needs the repository to
  stay public.
- **This project's context uses the repository's paths**, so a path written in a note resolves in
  both places. Flat upload names would make every cross-reference right in one place and wrong in the
  other.

**Paths that ripple:** CLAUDE.md §1's document table, STYLE.md §3.1's layout, cross-references
inside the notes, the project instructions, and this project's context.

---

## 8. CLAUDE.md — keep it, and where

All code review happens in this project, not through Claude Code. **Keep it anyway:**

- **The content is what matters, not the tool.** It is the rulebook Claude works under here — the
  ladder, the roles, `/ground-up` — reaching Claude through this project's context, pointed at by
  the project instructions.
- **DR-OWED-A01-02's reason is tool-independent.** It is tracked for transparency, as evidence of the rules
  the code was written under.
- **Correction:** an earlier reply said it must stay at the root "where it's found when a session
  starts". That is true only for Claude Code. It moves into `story/`.
- **Keep the name.** It is cited in the project instructions, D-023, and the owed
  DR-OWED-A01-01 / -02. Moving costs
  only path edits; renaming would cost those citations for no benefit.

---

## 9. Sequencing

- **Everything here lands after `m1/cli-args`.** The aside exists so this does not churn the branch
  in progress.
- **CLAUDE.md §6's D-018 bullet changes in the same commit as the grammar-grows decision.** The bullet
  tells Claude to keep milestone restrictions in the checker and not to propose grammar changes; once
  the grammar grows each milestone, that instructs against the decision. Separate commits would leave
  a window where the rulebook contradicts the spec.
- **Branch order** — decided later. Leaning: the arena cull, then the move to `story/` (mechanical,
  like `m1/rename`), then spec v2 with the note statuses.

---

## 10. Decided on encounter

| Item | When |
|---|---|
| The clobbered list (§3.3) | After the programmer's review |
| `m1/fatal-cleanup` scope (§3.4) | When the branch comes up |
| Branch order (§9) | After `m1/cli-args` merges |
| Unit-test model (§3.2) | When unit tests are next needed |

---

## 11. Conclusions — what we are going ahead with

1. **Cull the arena** with its unit test and the unit-test step in `make check`. Tag first; close its
   issues as not planned.
2. **STYLE.md:** a rule stays only if code in the tree or the next stage obeys it. Examples stay.
   Existing drift is fixed in the same pass.
3. **Spec v1 stays, frozen**, so citations resolve.
4. **Stale notes get a `[stale]` tag**, in the header and any index. No folder; paths never change.
   01–08 and 11 are stale.
5. **Layout:** `spec/` separate; `story/` for notes, asides and the governing documents, CLAUDE.md
   and PROJECT.md included; `README.md` at the root; `docs/` for the Pages and Jekyll story arc,
   superseding the wiki.
6. **This project's context mirrors the repository's paths.**
7. **CLAUDE.md is kept and moves**, name unchanged.
8. **The D-018 bullet in CLAUDE.md §6 changes with the grammar-grows decision**, in one commit.

---

## 12. Standing lists

### 12.1 Workflow 2.0 (`aside-notes-03`)

**Open:**

- Rule 4 scope.
- Force-push policy.
- When `Refs:` trailers go in.
- PRs and merging.
- Remote branch deletion and `git fetch --prune`.
- The entry superseding D-030.

**On hold:** the remote-tracking `/ground-up`. The one-active-detour conflict with
`portability-layers` is unresolved.

### 12.2 M1 descope (`aside-notes-02`)

**Accepted:**

- Descope under "build drives the spec".
- The grammar grows each milestone.
- Tests compare the emitted C, which must compile.
- The `Clobbered by <decision>` status.
- Two principle sets.
- `let` is an immutable binding, with a mandatory type and initializer.
- M1 is `fn main(): i32`, `let`, `return` and `#` comments.

**Parked:** undeclared-name checking, literal range, property tests, `--interpret`, `mut` / `set` and
shadowing, defining "strong", and the design principles update to DECISIONS.

### 12.3 Owed

- `learning/LEDGER.md` row and a PROJECT.md **Didn't** line for the declined
  incremental-compilation detour (`aside-notes-02` §11.1).
