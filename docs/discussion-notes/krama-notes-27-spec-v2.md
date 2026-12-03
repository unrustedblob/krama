# Krama — Spec v2 and the emitted-C comparison

**Date:** 2026-12-03
**Status:** Discussion record. **Not normative.** Follows `krama-notes-26`. Source note for D-071.
Also serves as the handover to the next chat: §6 says where to start.

> Where this and the spec or `docs/decisions/` disagree, those win.

---

## 1. How to read this

- **§2** — spec v2: how it was written and what it holds.
- **§3** — the emitted-C comparison (D-071).
- **§4** — what was deferred to implementation.
- **§5** — open items, numbered as in the session.
- **§6** — where the next chat starts.

---

## 2. Spec v2

- Written from the entries alone, D-048 to D-068. Every rule cites the decision it comes from; where
  the decisions are silent, the gap is an open item in its §11, not an invented rule.
- **Part I, the language** (§1–§8): principles, source text, lexical and syntactic grammar, types,
  bindings and names, errors, and the translation to C.
- **Part II, the transpiler** (§9–§10): invocation and exit codes, and testing.
- **The header stub** is the one place the parser compares an identifier's text (`main`). Accepted:
  it is a single comparison in a stub that goes away when functions arrive (D-063).
- **Testing (§10)** carries over what still holds from v1 §11.1: the corpus and its manifests, the
  stdlib driver, valid and rejected cases, the sanitized build. v1's "run it and diff stdout" as the
  primary gate does not carry over; D-050 replaced it.
- **Asserting a rejected case's diagnostic** waits on the diagnostic format (spec §11, item 3).
- The spec landed with v1 marked `[obsolete]` (title and an **Obsolete:** line, nothing else
  edited), and with CLAUDE.md 1.5, STYLE.md 1.11 and the decisions index pointing at v2.

---

## 3. The emitted-C comparison — D-071

- Both the emitted C and its expected file pass through clang-format-19 with the repository's
  `.clang-format`, then must match byte for byte. The emitter's own layout is not the contract.
- The repository's own `.clang-format` is enough: the aim is identical bytes, not a style.
- **The blind spot:** whatever the formatter rewrites, the comparison cannot see. Include order, and
  braces if `InsertBraces` is on, would match even when the emitter gets them wrong. The compile
  check or a dedicated case has to catch those.
- The compile check compiles the C as kramac wrote it, not the formatted copy.

---

## 4. Deferred to implementation

Build drives the spec (D-048). Spec v2 §11 item 1 records these as open:

- The output goes to a file in an output folder, not standard output. Candidate names were
  `krm-out` (visible, like Zig's `zig-out/`) and `.krmc` (hidden, like `.zig-cache/`).
- Where the folder sits (beside the source, or the current directory), whether it is created and
  old output overwritten, what a rejected run does to an old file, and how the `.c` file is named.
- The exit class for a rejected program (spec §11, item 2).

---

## 5. Open items

Numbers continue from `krama-notes-26` §5; items settled there are not repeated.

5. Sweep the decisions for clobbers of v1's language: D-008/009/012–017.
50. No COMMITS.md type fits a removal; `chore` was stretched.
62. ~~Draft spec v2~~ **Settled** — landed.
63. `[stale]` tags on notes 01–08 and 11.
64. The STYLE.md pass: arena rules, the "phase 2" drift, the "Final for milestone 1" header.
65. Confirm the arena issues are closed as *not planned*.
66. Confirm the `c23-constexpr` ledger row.
67. Install clang-19, when the harness's compile step is built.
68. Close-out: PROJECT.md **Current** and a log entry.
69. ~~The parser compares `main`'s text~~ **Settled** — accepted for the stub.
70. ~~Spec §10's first three open items~~ **Settled** — output deferred, D-071, exit class deferred.
71. ~~Testing section~~ **Settled** — spec v2 §10.
72. ~~The spec commit's bundle~~ **Settled** — landed.
73. ~~Where `krm-out/` sits~~ **Settled** — deferred to implementation.
74. ~~Overwriting and stale output~~ **Settled** — deferred to implementation.
75. ~~The `.c` file name~~ **Settled** — deferred to implementation.
76. ~~D-071's blind spot~~ **Settled** — recorded in D-071.
77. ~~D-071's Session~~ **Settled** — this note.
78. The decisions index's *Notes on use* still cites v1 §4.3 as an example; v2's equivalent is
    §4.2. Change with the STYLE.md pass or leave as a historical example.
79. ~~v1's own wording~~ **Settled** — frozen; the **Obsolete:** line overrides it.
80. `make check`'s last-green measure: the unit-test step left with the arena. Re-establish what it
    runs before the close-out.

---

## 6. Where the next chat starts

- Read PROJECT.md **Current**; its **Next up** lists the remaining `m1/descope` steps.
- **First: the v1 clobber sweep (item 5).** For each of D-008, D-009, D-012, D-013, D-014, D-015,
  D-016 and D-017, decide entry by entry: `Clobbered by D-048` (out of scope, not wrong), or
  superseded by its M1 replacement (D-012 by D-057, perhaps). D-012, D-013, D-015, D-016 and D-017
  are index-only, so only their rows change; D-009 and D-014 have files.
- Then items 63, 64 (with 78), 50, 80 and 68.
- After `m1/descope` merges: the harness remainder, then `m1/fatal-cleanup`.

No assessment changes and no `/ground-up` requests this session.
