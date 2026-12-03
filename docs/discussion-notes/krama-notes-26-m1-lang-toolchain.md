# Krama — Decisions split, arena cull, M1's language and toolchain

**Date:** 2026-11-30 / 2026-12-03
**Status:** Discussion record. **Not normative.** Follows `krama-notes-25`. Covers the work on
`m1/descope` from the decisions split (D-046) to the last owed entry (D-070). Every decision reached
here is already recorded as an entry; this note keeps the reasoning and the open list.

> Where this and the spec or `docs/decisions/` disagree, those win.

---

## 1. How to read this

- **§2** — the branch and the records: one branch, the decisions split, D-046 to D-052.
- **§3** — M1's language: D-053 to D-064.
- **§4** — emitted C, compilers and the spec's shape: D-065 to D-068.
- **§5** — open items, numbered as in the session.
- **§6** — corrections made along the way.
- **§7** — assessment record and `/ground-up`.
- **§8** — prior art named.

---

## 2. The branch and the records

### 2.1 `m1/descope`

- Everything lands on one branch, `m1/descope`, as a long run of commits. The commit sequence is not
  recorded anywhere: the history is the sequence.
- `m1-descope` was the wrong spelling; stage branches are `m<N>/<stage>`, which the hook checks.
- The first commit was PROJECT.md **Current**; the second brought in `krama-notes-25` and asides 02,
  04 and 05.
- Handover notes exist only to carry context between chats; deleted once read, never committed.

### 2.2 The decisions split (D-046)

- `docs/DECISIONS.md` became `docs/decisions/`: one `D-NNN-<slug>.md` per entry, and a hand-kept
  index in `README.md` holding the precedence rule, IDs, design principles, template and *Notes on
  use*.
- The old file left the repository; the programmer's copy sits in an untracked `.archive/`.
- Three commits: a mechanical split (done by Claude Code), the entry, then the pointer changes.
- Sixteen index rows (D-001–008, D-010–013, D-015–018) have no body and so no file.
- References to decisions are the bare ID; a sentence naming the place uses `docs/decisions/`.
- A generated index (the `make-dr` idea) is deferred until hand-keeping drifts or gets tedious.

### 2.3 Entries D-047 to D-052

| Entry | Decision |
|---|---|
| D-047 | `Clobbered by D-###`: removed from scope by a decision about different ground, not judged wrong |
| D-048 | M1 descoped; the spec is built, not designed up front; v1 frozen as `[obsolete]` |
| D-049 | Two principle sets: the language's in the spec, the four design principles atop the index |
| D-050 | Tests compare the emitted C, which must compile |
| D-051 | The grammar grows each milestone; supersedes D-018 |
| D-052 | The arena is culled; D-003, D-024–029 clobbered by it; tagged `archive/arena-1` |

- An owed decision that stops being relevant is struck in its source note, never superseded or
  clobbered — it never had an entry. The *Notes on use* line records it.
- Removing unused code went in as `chore`; no COMMITS.md type fits a removal cleanly (item 50).

---

## 3. M1's language

### 3.1 The program

```
fn main() i32:
    let x i32 = 10
    return x;
```

- The header is a **stub** (D-063): the emitted C needs somewhere to land. It is matched as tokens,
  only whitespace may precede it, and `main` is not reserved.
- A bare `let` with an implied `main` was rejected: when functions arrive, top-level statements
  would either stay as a second form or be removed, breaking every M1 program.
- An empty file is an error — accepting it now would be a tightening later, exit 0 promises C was
  produced, and it would be Krama's first warning. No special rule: the parser expects `fn`.

### 3.2 Lexical rules

- **Identifiers** (D-059): C's rule — a letter or `_`, then letters, digits or `_`. Unicode and
  emoji wait; `2x` as a name waits on number syntax.
- **Literals** (D-061): decimal, no leading zero but `0`; `2x` and `010` are lexical errors. The
  lexer scans the whole word, then classifies it (maximal munch).
- **Source** (D-062): ASCII; whitespace is space, tab, LF; CR and control bytes are errors; a
  non-empty file ends with LF, POSIX's meaning of a line.

### 3.3 Names

- **Prefix** (D-060): every Krama name is emitted as `krmc_NAME`. Deterministic, because D-050
  compares emitted text. `KRM_` stays the runtime's; `KRMC_` is reserved for later.
- **Checks** (D-064): every name read is declared, and every binding is read. Valid Krama must emit
  C that compiles, and an unread `krmc_x` fails `-Werror`. This pulled undeclared names out of the
  parked list and adds a small checker phase.

---

## 4. Emitted C, compilers and the spec's shape

### 4.1 Emitted C (D-065, supersedes D-020)

- The floor is C99, forced by `int32_t`. The C must compile unchanged under every published standard
  from there up: C99, C11, C17 and C23, each with `-pedantic-errors`.
- `-pedantic-errors` catches what is too new, not what was removed; only compiling under the newer
  standards catches that. C23's `()` as `(void)`, its new keywords, and the end of K&R definitions
  are the hazards.
- The `krmc_` prefix means no future C keyword can collide with a Krama name.
- The floor rises only by an entry naming the construct; `ckd_add` can be hand-written, so it never
  forces a rise, while `[[maybe_unused]]` would.

### 4.2 Compilers (D-066, D-067)

- The compile check runs GCC and Clang under all four standards — eight compiles per fixture — at
  the floor versions, with compiler commands as configuration.
- kramac's own floor is the oldest pair providing what `src/` uses: GCC 14 and Clang 19, forced by
  `constexpr` (N3018). Supersedes D-019's "Clang 18".
- Neither compiler claims full C23; GCC 15 and Clang 21 come closest. A floor set by unused features
  was rejected.
- C23 `constexpr` allows only null pointers, so a string table is `char[N][W]`, not
  `const char *[]`. Its compound-literal form needs N2819 (Clang 21) — confirmed by compiling
  with clang-19.
- clang-22 stays for clangd; the format gate uses clang-format-19.

### 4.3 Spec v2's shape (D-068)

One document, with the language and the architecture as separate top-level parts; each describes
only what is built. It splits at the first architecture change that would bump the spec's version
without a language change.

---

## 5. Open items

Numbers carry over from the session; settled items stay, struck through.

1. ~~Principle 4's reinterpretation clause~~ **Settled** — D-049.
2. ~~Spec v1 frozen~~ **Settled** — D-048.
3. ~~Types outside keyword slots~~ **Settled** — parked (D-058's *Revisit if*).
4. ~~Re-grading `aside-notes-05`~~ **Settled** — drift, `krama-notes-25` §4.
5. Sweep the decisions for clobbers of v1's language — D-008/009/013–017, and now D-012 (`#`
   comments, removed by D-057).
6. ~~Arena review~~ **Settled** — D-052.
7. ~~Layout~~ **Settled** — D-069.
8. Spec v1 references, with spec v2: CLAUDE.md §1's v1 row, STYLE.md's header, and the decisions
   index's opening line.
9. ~~Asides under `claude/`~~ **Settled.**
10. ~~Branch order~~ **Settled** — one branch.
11. ~~The arc in D-042~~ **Settled** — D-070.
12. ~~Layout review~~ **Settled.**
13. ~~Context with two repositories~~ **Settled** — D-069.
14. ~~`learn/` vs `krama-book`~~ **Settled** — D-070.
15. ~~`krama-docs`~~ **Settled** — parked.
16. ~~Lapsed owed decisions~~ **Settled** — *Notes on use*.
17. ~~The decisions layout~~ **Settled** — D-046.
18. ~~Entry file names~~ **Settled** — ID plus slug.
19. ~~The old file~~ **Settled** — removed; untracked `.archive/` copy.
20. ~~Preamble and template~~ **Settled** — index README.
21. ~~The split itself~~ **Settled** — Claude Code, mechanical.
22. ~~Pointer changes~~ **Settled** — their own commit.
23. ~~Sixteen index-only rows~~ **Settled** — noted in D-046.
24. ~~The D-023 pointer~~ **Settled.**
25. ~~Staged set~~ **Settled.**
26. ~~Old file out of the context~~ **Settled.**
27. ~~D-046's Session~~ **Settled** — this note.
28. ~~D-046's Rejected list~~ **Settled.**
29. ~~Index-only rows' substance~~ **Settled.**
30. ~~D-046's index row~~ **Settled.**
31. ~~D-047's wording~~ **Settled.**
32. ~~The append-only bullet~~ **Settled** — left as is.
33. ~~D-048's Revisit if~~ **Settled.**
34. ~~D-049's Session~~ **Settled.**
35. ~~D-050's rejected alternative~~ **Settled.**
36. ~~Principle 4's wording~~ **Settled.**
37. ~~Who D-048 clobbers~~ **Settled.**
38. ~~CLAUDE.md's D-051 bullet~~ **Settled.**
39. ~~D-051's Revisit if~~ **Settled.**
40. ~~CLAUDE.md 1.4~~ **Settled.**
41. ~~D-003~~ to 47. ~~D-029~~ **Settled** — all seven clobbered by D-052.
48. ~~Abort-paths row~~ **Settled.**
49. ~~`m1/fatal-cleanup` bullet~~ **Settled.**
50. No COMMITS.md type fits a removal; `chore` stretched. For the COMMITS.md pass.
51. ~~Identifiers~~ **Settled** — D-059, D-060.
52. ~~Literals~~ **Settled** — D-061.
53. ~~Source text and final newline~~ **Settled** — D-062.
54. ~~`main`~~ **Settled** — D-063.
55. ~~Emitted C~~ **Settled** — D-064, D-065.
56. ~~Spec v2's contents~~ **Settled** — D-068.
57. ~~Header matched as tokens~~ **Settled** — D-063.
58. ~~Redeclaration rejected~~ **Settled** — D-064.
59. ~~Partial supersedes~~ **Settled** — D-019, D-042 stay `Decided`.
60. ~~Check at the floor versions~~ **Settled** — D-066.
61. ~~D-012~~ **Settled** — folded into item 5.
62. Spec v2: draft it — the next step.
63. `[stale]` tags on notes 01–08 and 11.
64. The STYLE.md pass: arena rules (§9.2; §3.6, §9.1, §9.5, §14) and the "phase 2" drift.
65. Confirm the arena issues (#11 and any others) are closed as *not planned*.
66. Confirm the `c23-constexpr` ledger row is in `learn/README.md`.
67. Install clang-19 for the build and compile check, when the harness's compile step is built.
68. Close-out: PROJECT.md **Current** and a log entry.

---

## 6. Corrections made along the way

- **"Making `main` a keyword would be a tightening to undo later"** — backwards. Dropping a keyword
  accepts more, so undoing it is a relaxation.
- **"A `constexpr` exit-code table is ill-formed in C23"** — true only for an array of pointers. A
  `char[N][W]` table holds no pointers.
- **Clang 18 as the floor** — it has `-std=c23` but not C23 `constexpr`; the floor is 19.
- **Claude Code's split** passed its count check with 29 files against 45 rows and did not report
  the gap, as the instructions asked. A check reporting success without checking, again.

---

## 7. Assessment record (CLAUDE.md §8.1)

| Concept | Score | Evidence |
|---|---|---|
| Name mangling | 6 | Proposed prefixing every emitted name unprompted, decoupling Krama from C's keywords and reserved names. The first spelling was random, which breaks D-050, and reused the runtime's `KRM_` |
| C23 `constexpr` | 6 (from 4) | Planned a table of `const char *`, which C23 forbids; found the pointer-free form, then tested the N2819 prediction with clang-19 and chose the plain `constexpr` array |
| Compatibility asymmetry | 8 (held) | Applied again: the empty file, emoji identifiers, raising the floor |

**`/ground-up` requests — both accepted, reading scope, queued behind `portability-layers`:**

- `name-mangling` — the Itanium C++ ABI's mangling, Cython's `__pyx_` prefixes.
- `c23-constexpr` — N3018's rationale, set against C++ `constexpr`.

---

## 8. Prior art named

Architecture Decision Records (Nygard 2011, adr-tools) · Rust RFCs and PEPs · UAX #31 and C23's
N2836 · C++23 P1949 · Trojan Source · Julia's numeric coefficients · name mangling (Itanium C++ ABI,
Cython) · maximal munch · C11 5.1.1.2 and POSIX lines · C# 9 top-level statements, Swift's
`main.swift` · Go's blank identifier, Zig's `_ = x;` · GCC's `-pedantic` empty translation unit · Go
and Zig keeping the spec in the main repository · WG14 N3018 and N2819 · *Modern C*'s compound
literals · *Porting to GCC 15*.
