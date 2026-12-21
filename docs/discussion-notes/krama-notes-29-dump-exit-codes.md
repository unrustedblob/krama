# Krama — `m1/dump-exit-codes`: the flag, the command-line convention, an X-macro list

**Date:** 2026-12-07 → 2026-12-21
**Status:** Discussion record. **Not normative.** Follows `krama-notes-28`. Source note for D-075
to D-081. §11 was the handover to the implementation chat; §12 records how the branch closed.

> Where this and the spec or `docs/decisions/` disagree, those win.

---

## 1. How to read this

- **§2** — the handover-28 confirmations and the editor items.
- **§3** — the "measured less than it looked" workout, folded into the harness.
- **§4** — `m1/dump-exit-codes` and D-075.
- **§5** — the command-line convention: the `cli/option-conventions` packet, D-076, D-077, D-078.
- **§6** — the exit-code table: the `constexpr` experiments.
- **§7** — the slot-1 guarantee, and the move to an X-macro list (DR-OWED-29-04).
- **§8** — open items, numbered on from `krama-notes-28` §7.
- **§9** — owed decisions. **§10** — assessment and log candidates. **§11** — where the next chat
  started.
- **§12** — the branch's close: item 91, the code review's style items, D-079 to D-081.

---

## 2. Handover-28 and the editor

- **Confirmed closed:** the arena issues (#11 and others, *not planned*); the D-041 issue; the
  remote `ground-up` branch; r001's #17–#20.
- **`.helix/` (item 84):** personal editor configuration. Ignored locally (`.git/info/exclude` or
  a global excludes file), not in the repository's `.gitignore`.
- **One clang-format (item 85):** Helix now runs `clang-format-19`. `make fmt` names it in
  Makefile part B, on the harness-remainder branch.

---

## 3. "A pass that measured less than it looked"

- In *Friction* twice (2026-09-18, 2026-12-04): a check exited 0 having run nothing, lost a
  failure, or read the wrong process's status.
- **Folded into the harness work**, not a standalone workout: each check gets a planted fault and is
  watched going red before its green is trusted. The technique is **mutation testing**; an entry
  was added to the `technique-index` skill (`references/compilers.md`, *Testing*).

---

## 4. `m1/dump-exit-codes` — D-075

- **Cut from `main` at `869d441`.** A short branch before the harness remainder: kramac gains
  `--dump-exit-codes`.
- **D-075 states the contract only:** one line per exit class, the value, a space, the full name,
  in ascending order of value; every value the one the compiler assigned. The cross-check lands
  before `--lex`. Implementation reasoning goes in the commit message — a standing preference:
  decision entries state contract and behaviour, not implementation.
- **Spec §9's edit lands with the build**, not with the documents.
- **Designated initializers** (`[KRM_EXIT_ERR_USAGE] = "…"`) were chosen over a positional list,
  so each name sits at the compiler's value. Overtaken by §7.

---

## 5. The command-line convention — D-078

- **Item 20 started it.** An unknown `--option` exited `KRM_EXIT_ERR_INPUT`, as a path, while the
  comment on `USAGE` claims "an option it does not accept".
- **Prior art:** POSIX §12.2 defines single-letter options only; GNU adds long options and three
  departures from POSIX (reordering, abbreviation, optional option-arguments); Sun's CLIP is GNU
  syntax without the POSIX conflicts. Tools checked: rustc, Go's `flag`, bash, Python, git, Odin,
  Zig, Hare.
- **`/ground-up` packet `cli/option-conventions`:** opened 2026-12-08 at 6, cleared 2026-12-16 at 9,
  in a separate chat (`review/r001.md`). `portability-layers` was paused 2026-12-11 for it
  (CLAUDE.md §8.7).
- **D-078:** POSIX.1-2008 §12.2 with three stated deviations — long options only (guideline 3), a
  bare `--` a usage error (10), a lone `-` a usage error (13). Options take no option-arguments; any
  other argument starting with `-` is a usage error; `./-x.krm` names such a file. None of GNU's
  three departures taken. The guideline-3 reasoning: one option exists, and it is long; short
  options would decide, before evidence, which options earn one, and bring grouping, attached
  arguments and `-W` with them.
- **The parser is handwritten.** POSIX `getopt` is short-only; `getopt_long` is GNU and outside
  D-038. Implementation, so it goes in the commit message.
- **From the packet:** D-076 (check-set questions in the packet README, answers in `check-set.md`)
  and D-077 (packet reviews in `review/rNNN.md`). CLAUDE.md 1.7 cites both; `docs/review/README.md`
  points packet reviews to the packet folder; the ledger cites the IDs.
- **`main` merged into the branch** with `--no-verify`, once, so the ledger labels could be updated
  here: the `commit-msg` hook has no label for merging `main` into a stage branch. A process for a
  packet's support documents is deferred, as a *Deliberately incomplete* row.

---

## 6. The exit-code table — `constexpr` experiments

Run on Compiler Explorer, GCC 14.2, `-std=c23`.

- **No `static_assert` on an element.** `name[1] == '\0'` on a `constexpr char[]` is not an integer
  constant expression: C23 allows `.` on a `constexpr` structure, not array subscripting. At `-O2`
  GCC still folds `name[1]` — an optimisation, not a constant expression.
- **`sizeof` a string literal** is the length plus one, at compile time; on a pointer it is the
  pointer's size.
- **Block scope copies.** A `constexpr char name[]` in a function is an automatic object; its address
  reaches `printf`, so its 22 bytes are written to the stack on every call (three overlapping 8-byte
  stores). `static`, or file scope, puts it in `.rodata` once. `-O2` folds `strlen` on a literal.
- **Conclusion:** `constexpr` adds nothing for these strings. Superseded in any case by §7: the table
  became a `switch`.

---

## 7. The slot-1 guarantee, and an X-macro list — DR-OWED-29-04

**The gap.** `static_assert` on named enumerators (`SUCCESS == 0`, `USAGE == 2`) cannot see an
explicit `= 1` on a later enumerator, or a new enumerator inserted before `USAGE`. C cannot count
the enumerators between two names. A run-time `FATAL` on slot 1 was considered; a broken table is
`INTERNAL`, not `UNKNOWN`.

**The reversal.** D-039 rejected X-macros as "machinery the project does not need for a handful of
classes", the Python side still needing a reader. Now the list buys every D-039 self-check at
compile time, and the dump becomes the reader:

- `SUCCESS` is 0, `USAGE` is 2 — a named `static_assert` each.
- No value is 1 — a `static_assert` per entry.
- Every value is at most `UNKNOWN` — a `static_assert` per entry (`<=`: `UNKNOWN` is itself an
  entry). With unique values, `UNKNOWN` is the one largest, as `krama-notes-16` §5.1 assumed.
- Names unique — the compiler's redeclaration error.
- Values unique — a `switch` with one `case` per entry; equal `case` values are a constraint
  violation.
- Ascending order — **open** (item 91). Settled in §12: dropped from the contract.

**Shape.** The `switch` lives in a function returning an enumerator's name, taking
`enum KRMExitStatus` (STYLE.md §7.1); it is called by the dump, so it is compiled and used, and
`-Wswitch` covers it. The `switch` *is* the table: the array, its size and duplicate designators go.
The dump visits the classes by one more expansion of the list, not by a loop to `UNKNOWN`, which
would miss an entry after it. D-075 has no `1 <null>` line: slot 1 is not a class.

**The harness** stops being a checker and stays a reader. Manifests name exit classes symbolically
(D-036), so it still needs the name→number map — now from the dump alone. `parse_c_int`, the header
parser and the self-check go. The compile-time checks get planted faults: a 1, two equal values, an
entry after `UNKNOWN`.

**Owed entry, DR-OWED-29-04 — draft points** (written when item 91 settles):

- **Decided:** the exit classes come from one X-macro list, expanded into the enum, the name
  function, the dump and the compile-time checks above. The harness reads its map only from
  `kramac --dump-exit-codes`.
- **Rejected:** the header parse with the dump cross-check (D-039, D-075) — two readers of one
  truth, the Python one hand-rolled; a generated `exit_codes.h`/`.c` from a data file — spec §10 says
  building kramac needs no interpreter, so generated files are committed and re-checked, and it
  supersedes D-075 as well; `#embed` — bytes, not tokens, and GCC 15 against the GCC 14 floor
  (D-067); the dump alone with a stringizing macro — a swapped name and value would pass.
- **Supersedes D-039.** D-075 stays `Decided`; its cross-check consequence is replaced.
- **Consequences:** STYLE.md §8.4 gains a fifth job, expanding one list several ways (stringification
  is already listed); `exit_codes.h` stops being a parsed format and its header comment changes;
  PROJECT.md's header-parser row closes; the harness-remainder bullet in **Current** changes.

---

## 8. Open items

Numbers continue from `krama-notes-28` §7.

67. Install clang-19, when the harness's compile step is built.
81. ~~`fatal`'s commit scope~~ **Settled** — lapsed: `fatal` is removed (D-080).
82. `KRMExitStatus`'s tag spelling — `m1/fatal-cleanup`.
83. ~~`fatal` has no caller~~ **Settled** — lapsed: `fatal` is removed (D-080).
84. ~~`.helix/`~~ **Settled** — local exclude.
85. ~~One clang-format binary~~ **Settled** — Helix done; the Makefile names `clang-format-19` in
    part B.
86. ~~`static_assert` on slot 1~~ **Settled** — not a constant expression (§6).
87. ~~A declaration in the parsed header~~ **Settled** — lapses: the header stops being parsed (§7).
88. ~~The cross-check in both directions~~ **Settled** — no cross-check; the harness reads the dump.
89. ~~Duplicate designators; the array's size~~ **Settled** — no array; the `switch` is the table.
90. ~~An unknown option, a lone `-`, the parser and D-038~~ **Settled** — D-078; parser handwritten.
91. ~~Ascending order of the list~~ **Settled** — a check can see it, but nothing reads the order;
    dropped from the contract (§12, D-079).
92. ~~DR-OWED-29-04~~ **Settled** — D-079.
93. ~~STYLE.md §8.4 fifth job, and PROJECT.md~~ **Settled** — STYLE.md 1.13; PROJECT.md at the
    close-out.
94. A process for a `learn/` packet's support documents — deferred; *Deliberately incomplete* row.
95. Outside this repository: the `ground-up` skill describes a ledger with one entry per packet; the
    repository's ledger is one table. Align the skill or note the difference.
96. A standing compile-fail test for the compile-time checks — deferred; *Deliberately incomplete*
    row (D-079).
97. Outside this repository: the `technique-index` skill lacks `close-stdout` / gnulib `closeout`,
    `err(3)` / `errx(3)` and compile-fail tests.

---

## 9. Owed decisions

| Owed                     | Decision                                               |
|--------------------------|--------------------------------------------------------|
| — → **D-075**            | `--dump-exit-codes` prints the table; cross-check early |
| DR-OWED-29-02 → **D-076** | Check-set questions in the README, answers beside it   |
| DR-OWED-29-03 → **D-077** | Packet reviews in the packet folder                    |
| DR-OWED-29-01 → **D-078** | The command-line convention                            |
| DR-OWED-29-04 → **D-079** | The harness reads only the dump; compile-time checks   |
| DR-OWED-29-05 → **D-080** | `fatal` removed; failures written in place             |
| DR-OWED-29-06 → **D-081** | Header macros carry `KRAMA_`                           |

---

## 10. Assessment, and log candidates

**Assessment (CLAUDE.md §8.1).**

- **Designated initializers binding a table to an enum — 7.** Proposed them unprompted and traced
  the insertion case. First scored 6 on a misreading of the answer; corrected.
- **Command-line option conventions — 6 at open, 9 at clearance** (`cli/option-conventions`).
- **Enumerator values as constant expressions — 7.** Found unprompted that named asserts cannot see
  an explicit `= 1`, and that the count needed is not expressible in C; missed the insertion before
  `USAGE`.
- **X-macros — 7.** Chose the list for sync, then applied it to per-entry compile-time checks.

No `/ground-up` requests stand.

**Log candidates, for the close-out (CLAUDE.md §7).**

- *Did:* D-075 to D-078; the packet opened and cleared; `portability-layers` paused; `main` merged
  into the branch with `--no-verify`, a stated exception; CLAUDE.md 1.7.
- *Friction:* the hook cannot label a merge of `main` into a stage branch; Claude read a correct
  answer as a gap for the second time (`krama-notes-28` §9 was the first); a packet's support
  documents had no home and were settled as each was needed; the packet merged without its own log
  entry (COMMITS.md merge gate item 4); from the packet chat — an `amend!` marker line corrected
  instead of the message beneath it, a push made without reading `@{upstream}..`, and check-set
  question 3's ambiguous wording.

---

## 11. Where the next chat starts

- **The implementation** of `src/exit_codes.c` and the flag, on `m1/dump-exit-codes`, written by
  the programmer: the list, its expansions, the name function, the dump, the handwritten check in
  `main` (D-078). Plant each compile-time fault once.
- **At item 91**, settle the order rule; then draft DR-OWED-29-04, STYLE.md §8.4 and PROJECT.md
  (items 92–93), and update this note.
- **With the build:** spec §9 as kramac's OPTIONS text (D-078).
- **Close-out:** PROJECT.md **Current** and one log entry, from §10.

---

## 12. The branch's close — 2026-12-21

**Before the session.** r002 reviewed `b9329ef`. Three commits followed: the 2.1 fix with the r002
text findings, `cull: remove fatal`, and `PRIu32` in the fallback. #27 was closed; #28 stays open
until the merge, because `Closes:` acts only on the default branch. 2.2 is won't fix: the file dump
is a stub (`krama-notes-13` §9.3), and filing it was a reviewer error.

**Item 91.** An X-macro call cannot see its neighbour, but the expanded token stream can: each entry
emits `< NAME && NAME <`, closed by `-1` and `UNKNOWN + 1`. The chain worked. It was dropped because
no consumer reads the order: the harness builds a map. D-079 restates the dump without an order.

- **Kept:** `SUCCESS == 0`, `USAGE == 2`, no value 1, each value at most `UNKNOWN` (kept for its
  message, which names the entry), and the `switch` in `exit_codes_to_str_`, which reports
  duplicate values by name, both entries of each pair.
- **The planted faults** were run once. A standing test is item 96.
- **The comment** at the `<=` check says that `UNKNOWN` is the largest value, and that the `switch`
  supplies the other half of that proof.

**Review style items.** 5.3: §8.4 gains a job for the X-macro list and its token pasting. 5.4:
`str`, `err` and `impl` join §2.4, in any case; `tostr` becomes `to_str`; the `E` prefix becomes
`ERR_`, because C prior art (Kernighan and Pike's `eprintf`, suckless's `ecalloc`) reads `e` as
"dies on failure".

**Decisions.** D-079 (the harness reads only the dump; supersedes D-039 and D-075), D-080 (`fatal`
removed), D-081 (header macros carry `KRAMA_`, except `X`). STYLE.md 1.13; spec 2.2.

**Assessment (CLAUDE.md §8.1).**

- **Variadic argument consumption — 7.** Explained the undefined case with too few arguments and
  why it cannot be detected, then applied it to the design of a guard function.
- **stdio buffering and output errors — 6, provisional.** Found the write at `exit` with `strace`,
  then `fflush`, its return value, `errno` and the sticky `ferror`. 7 needs the concept applied in a
  second shape: the single output check when `lex` arrives.
- **Enumerator values as constant expressions — stays 7.** Found unprompted that an `XERR` between
  `SUCCESS` and `USAGE` takes the value 1 by implicit numbering, the case §10 recorded as missed.

No `/ground-up` requests stand.
