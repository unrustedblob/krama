# Krama — The descope sweep: clobbers, the STYLE cut, commit vocabulary

**Date:** 2026-12-04
**Status:** Discussion record. **Not normative.** Follows `krama-notes-27`. Source note for D-072,
D-073 and D-074. Also serves as the handover to the next chat: §10 says where to start.

> Where this and the spec or `docs/decisions/` disagree, those win.

---

## 1. How to read this

- **§2** — the v1 clobber sweep, and D-072.
- **§3** — stale notes.
- **§4** — STYLE.md 1.12, and D-073.
- **§5** — COMMITS.md: `cull`, the scope trim, D-074.
- **§6** — `src/`, the gate and the editor.
- **§7** — open items, numbered as in `krama-notes-27`.
- **§8** — owed decisions. **§9** — assessment. **§10** — where the next chat starts.

---

## 2. The v1 clobber sweep — D-072

- **Ten entries, not eight.** D-010 was missing from `krama-notes-27` §6 and PROJECT.md; D-006 and
  D-007 surfaced on a pass over D-001–D-011.
- **Statuses:** D-006 by D-050, D-007 by D-049, D-012 by D-057; D-008, D-009, D-010, D-013–D-017
  by D-048. D-001, D-002, D-004, D-005 and D-011 stand.
- **D-047's boundary failed.** D-012, D-007 and D-006 were each removed by a decision on their own
  ground that gave no new answer, so "same ground or different" filed them as neither status.
- **The removal test replaced it (D-072).** Clobbered: removing the entry leaves everything built
  and maintained true. Superseded: removing it loses the reasoning or how the answer evolved. A
  clobbered entry is not consulted when its ground returns; under D-048 the construct is decided
  again from what is built.
- **History.** `b73b4a0` (the eight-entry sweep, citing D-047) and `cf6a67e` (ten entries, citing
  D-072) both landed, the first before D-072 existed. Pushed, so it stands. `76af255` fixed
  D-047's own status and two duplicated index rows.

---

## 3. Stale notes

- 01–08 and 11 are tagged per `aside-notes-04` §6: `[stale]` in the title, and a **Stale:** line
  with the date and the reason, as spec v1's **Obsolete:** line does. No notes index exists.

---

## 4. STYLE.md 1.12 — D-073

- **The planned pass was overtaken.** `aside-notes-04` §4 kept rules for the next stage and every
  example. STYLE.md now holds formatting, the reservations C and POSIX make, and the conventions
  the code in the tree exercises. A rule returns through a review finding or a `/ground-up`
  packet, so it arrives with its reason.
- **Explanations of C semantics leave**: reading declarations, unsigned wraparound, `const` against
  `constexpr`, shallow `const`. **Reservations stay**: `_t`, a leading `_`.
- **Section numbers are stable.** A gap is a removed rule; 1.11 in git is prior art.
- **Examples come from `src/`**: `fatal.h`, `fatal.c`, `exit_codes.h`, `main.c`.
- **§2.4 grows as code adds short forms.** `msg` and `arg`/`args` joined; a bare form may end a
  compound name (`box_msg`). A name short because its scope is short is not an abbreviation.
- **§11** keeps only the split `fatal` implements; diagnostics return with the sink (D-033).
- **§12** gains `-Wformat-signedness` and describes `make check` as it runs. **§13** is the
  Python row plus "anything not written here is undecided".
- **CLAUDE.md 1.6.** §5.3 no longer cites STYLE.md §9.2; §6 cites spec §11, v2's open items.

---

## 5. COMMITS.md

- **`cull`** names a removal with no replacement: behaviour shrinks, nothing is rewritten. D-052's
  own word. Rejected: `drop`, a `rebase -i` command; `trunc`, which means shortening. The hook
  gains it.
- **D-074: scopes follow the tree.** The table is `cli` and `test`. Nine phase scopes named no
  code; `spec` went unused after the first weeks, and `docs` covers it. A scope enters as a row and
  a hook entry in its first commit; an entry only when its name is contested.
- **Examples come from the history**: `00a1671`, `3f89726`, `6876e1d`, `1dc1f66`, `0380a11`,
  `9b3aaae`. `d350b75` is left out: its comma-listed `Closes:` is the mistake the one-per-issue
  rule exists to prevent.
- **Considered, not adopted:** "the first commit that adds a scope is a `feat`". A `refactor` that
  extracts a module is the counterexample; revisit after a few scopes have landed.
- **`fix` or `feat` for an improvement:** `fix` when the old behaviour broke a stated rule — the
  spec, STYLE.md, an exit class; `feat` when it met them and the new behaviour does more.

---

## 6. `src/`, the gate and the editor

- **`make check`** runs `fmt_check`, `all` and `san_build`; not the harness, not either binary. On
  an up-to-date `build/` it compiles nothing, so a green is recorded only after `make clean`.
- **`src/` against STYLE 1.12:** `exit_codes.h` markers; `path` declared where assigned; the
  `st_size` cast commented, with `S_ISREG` ruling out a negative size and a `static_assert` that
  `off_t` is no wider than `size_t` covering the width; `FATAL` parenthesises `fatal_path` and
  says it reads it twice.
- **`FATAL` has no caller**, so the compiler has never expanded it. The build proves nothing about
  its body until its first use.
- **Last green:** 2026-12-04, `make fmt && make clean && make check`.
- **Helix read `.h` as C++**, so format-on-save never ran on headers. A project-local
  `.helix/languages.toml` claims `h` for C.

---

## 7. Open items

Numbers continue from `krama-notes-27` §5.

5. ~~The v1 clobber sweep~~ **Settled** — ten entries; D-072.
50. ~~No type fits a removal~~ **Settled** — `cull`.
63. ~~`[stale]` tags~~ **Settled.**
64. ~~The STYLE.md pass~~ **Settled** — D-073, STYLE.md 1.12.
65. Confirm the arena issues are closed as *not planned*.
66. ~~The `c23-constexpr` ledger row~~ **Settled** — present in `learn/README.md`.
67. Install clang-19, when the harness's compile step is built.
68. Close-out: PROJECT.md **Current** and a log entry.
78. ~~*Notes on use* cites spec §4.3~~ **Settled** — left as is for now.
80. ~~`make check`'s last green~~ **Settled** — §6.
81. `fatal`'s commit scope — `m1/fatal-cleanup`.
82. `KRMExitStatus`'s tag spelling — `m1/fatal-cleanup`.
83. `fatal` has no caller, and its exit path always exits `KRM_EXIT_ERR_INTERNAL` —
    `m1/fatal-cleanup`.
84. `.helix/`: commit it or ignore it.
85. Helix formats with `clang-format-22`; `make fmt` runs plain `clang-format`. Point both at one
    binary so the editor and the gate agree.

---

## 8. Owed decisions

| Owed | Decision |
|---|---|
| DR-OWED-28-01 → **D-072** | Clobbered means removable; superseded means the reasoning carries on |
| DR-OWED-28-02 → **D-073** | STYLE.md records only what the code exercises |
| DR-OWED-28-03 → **D-074** | Commit scopes name only parts of the tree that exist |

---

## 9. Assessment record (CLAUDE.md §8.1)

| Concept | Score | Evidence |
|---|---|---|
| Integer conversion, signed to unsigned | 7 | Stated unprompted that a non-negative value survives the conversion and a negative one does not; applied it to the width question and chose a compile-time check. A request at 4 was raised on a misreading of that statement and withdrawn |

No `/ground-up` requests stand.

---

## 10. Where the next chat starts

- **Item 68 first.** PROJECT.md **Current** and one log entry. *Friction* candidates: the double
  sweep (`b73b4a0`); `3de285e`'s unscoped `docs:` on the spec; `.h` read as C++; Claude's
  `git log -1` command, the `-Wconversion` claim and the misread conversion statement. Fold in
  item 65 and the `ground-up` merge confirmations PROJECT.md still lists.
- **Then merge `m1/descope`.** After it: the harness remainder, then `m1/fatal-cleanup`
  (items 81–83).
