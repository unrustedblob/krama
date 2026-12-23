# Krama — `m1/harness`: set-up, the exit-code map from the dump, D-082

**Date:** 2026-12-21 → 2026-12-23
**Status:** Discussion record. **Not normative.** Follows `krama-notes-29`. Source note for D-082.

> Where this and the spec or `docs/decisions/` disagree, those win.

---

## 1. How to read this

- **§2** — handover-30 checked against the disk; the merge confirmed.
- **§3** — `m1/harness` cut; the three set-up commits.
- **§4** — what leaves `kramat.py` (D-079).
- **§5** — the dump's failure modes, D1–D7, and C1.
- **§6** — the line format: Python's `split` and `int`, and one rule.
- **§7** — negative values and the 8-bit exit status: D-082.
- **§8** — the pseudocode for `build_exit_codes_map`, and its review.
- **§9** — open items, numbered on from `krama-notes-29` §8.
- **§10** — owed decisions. **§11** — assessment. **§12** — where the next chat starts.

---

## 2. Handover-30 against the disk

- **Merge confirmed:** `main` and `origin/main` at `7388e28`; the local stage branch gone, no
  tracking ref left. #21 and #28 closed; the remote branch deleted (the programmer's check).
- **Already done:** the "last enum" comment in `exit_codes.h` says "enumerator".
- **Stale, as expected:** PROJECT.md **Current** still said "ready to merge".
- **Scratch:** `diffed` in the repository root, deleted.
- **Branch name history:** `--no-ff` merge subjects on `main` are the permanent record
  (`git log --first-parent --merges`); remote heads show only live branches; the reflog is local
  and expires. `m1/harness` was unused: harness parts 1–2 were written on `m1/cli-args`.

---

## 3. `m1/harness` — set-up

- **Cut from `main` at `7388e28`.** It finishes the harness `m1/cli-args` started.
- **r001's closing note** for `m1/dump-exit-codes`. The first commit (`22c2784`) held only the
  note's *Not filed* list, above *Filed as*; a second commit completed it. Pushed history is final
  (D-041). The `Closes:` lesson was dropped from *Learned*: known from an earlier branch.
- **Ledger labels:** DR-OWED-26-02 → D-060; DR-OWED-29-01 → D-078.
- **PROJECT.md Current** rewritten: the harness remainder became **Next up** 1–4, in dependency
  order (map, runner, `args` fixtures, Makefile part B); the `KRMExitStatus` item follows.

---

## 4. What leaves `kramat.py`

- `parse_c_int`, `extract_exit_codes` (with its self-check) and `contract_errors` in `main`.
- The header path: `Context.header`, its line in `init_context`, its entry in
  `validate_environment`. A required path nothing reads is a false failure.
- The `TODO(#21)` line: #21 is closed, and the work is done.
- `Counter` stays: `load_stage_manifest` uses it.
- `extract_exit_codes` is replaced by `build_exit_codes_map`.

---

## 5. The dump's failure modes

All run-level, labelled `ContractError`, except C1.

| #  | Condition                                  | Level |
|----|--------------------------------------------|-------|
| D1 | kramac cannot be started (`OSError`)       | run   |
| D2 | status is not 0 (1, negative signal, …)    | run   |
| D3 | stdout is not valid text in its encoding   | run   |
| D4 | stdout has no lines                        | run   |
| D5 | a line is not two fields by `split(" ")`   | run   |
| D6 | a value is not ASCII digits only           | run   |
| D7 | a name appears twice                       | run   |
| C1 | a manifest name is not in the map          | case  |

- **D2:** the harness runs `kramac-san`; a sanitizer exits 1. `subprocess` reports a signal death
  as a negative `returncode` (`abort` is `-6`; a shell shows 134).
- **Label:** `ContractError`, not `EnvironmentError` — the dump broke D-079's contract; no path is
  missing.
- **D7:** a repeated list entry is a repeated enumerator and fails the build. What remains is the
  dump code diverging from the list (a second expansion, an extra `printf`). Kept, for the same
  reason as D5 and D6.
- **D1:** an execute-permission check joins `validate_environment`. A run-time `OSError` stays an
  unhandled traceback: loud, and nothing after it could run (F6).
- **C1** needs the map, so it is a case error, counted, not a manifest error (`krama-notes-19`
  §9).

---

## 6. The line format

- **`split()` trims;** only `split(" ")` keeps the empty field a double space makes.
- **`int()` accepts more than `%d` prints:** surrounding whitespace, `+`, leading zeros, `_`
  between digits, any Unicode decimal digit (`３`, `٣`).
- **First answer:** refuse whitespace and `_`, accept `+` and leading zeros ("the value maps the
  same"). Argued against once: the same reason — the format changed — covers all of them, and a
  silently accepted `+` is never reported.
- **One rule:** the value is ASCII digits only, as `%d` prints it (with D-082, no `-`).
- **Value then name:** the order comes from `krama-notes-20` §5, a table indexed by value, printed
  by looping over the indices. No note gives a reason for the order itself. D-075 and D-079 carried
  it. Changing it needs a decision superseding D-079; no reason to.

---

## 7. Negative values and the exit status — D-082

**The gap.** The build checks are `SUCCESS == 0`, `USAGE == 2`, no value 1, each value at most
`UNKNOWN`, and the `switch` for unique values. None sets a lower bound. `= -3` builds and exits
as 253.

**Options weighed.** (a) a `static_assert` per entry; (b) `uint8_t` as the enum's fixed underlying
type (C23); (c) the check in the harness. (b) chosen: an enumerator the fixed type cannot
represent is a constraint violation, so one annotation refuses negatives and values above 255.

- **Correction:** "raise it to `uint16_t` when `UNKNOWN` outgrows it" is wrong. A POSIX parent
  sees only the low 8 bits: `exit(256)` arrives as 0, `exit(258)` as 2. `uint8_t` is the domain's
  exact type; the fix for overflow is fewer or renumbered classes.
- **On `m1/harness`,** not the `KRMExitStatus` branch: it exists to reduce what the harness
  checks. The commit cites D-082, written first; never an owed label.
- **Range 0–255,** not 0–127 or 0–125: at 7 classes a narrower range has no evidence. D-082's
  *Revisit if* names it.
- **D-082** states the contract only; the fixed type and the `static_assert` alternative go in the
  commit body.
- **To check:** compiler support — GCC 13 has C23 fixed underlying types, as far as known; Clang
  19 untested (#29). `-Wconversion` wherever an `int` enters the enum; the `PRIu32` fallback at
  `exit_codes.c:81`.

---

## 8. `build_exit_codes_map` — pseudocode and review

Three revisions. Findings F1–F7:

- ~~F1~~ value check inverted ("contains digits"); then worded as "non-ascii digits". Settled:
  "anything other than ASCII digits", converted to `int` after the check.
- ~~F2~~ the duplicate check ran after the loop, when a dict cannot hold duplicates. Settled:
  checked before each insert.
- **F3** split on all of stdout, then `split("\n")` with the trailing newline, then `splitlines()`
  against the stated choice of the strict form. Final pseudocode: `removesuffix("\n")` then
  `split("\n")`. Open: a missing final newline passes `removesuffix`; text mode's universal
  newlines turn `\r\n` and `\r` into `\n` before the code sees them. Decided at implementation
  (item 98).
- ~~F4~~ C1 as `ManifestError`, then `exit CaseError`. Settled: a case error, accumulated.
- ~~F5~~ blank checked before decoding. Settled.
- ~~F6~~ a run-time `OSError`. Settled: left loud.
- ~~F7~~ fields read from the line (`record[1]`), not the split result. Settled.
- **stderr at status 0:** not checked; a *Deliberately incomplete* row (item 99).

---

## 9. Open items

Numbers continue from `krama-notes-29` §8.

98. Strict newline handling: raw bytes and an ends-with-`\n` check, or text mode — at
    implementation.
99. *Deliberately incomplete* row: the dump's stderr is not checked when the status is 0. Trigger:
    the first dump that writes to stderr and exits 0.
100. `uint8_t` with clang-19 (D-067; #29).
101. Whether exit classes stay below 126 or 128 — when a collision is near (D-082, *Revisit if*).
102. Spec §9: check whether it lists the build's exit-code checks; if so, add D-082's rule.

---

## 10. Owed decisions

| Owed                      | Decision                                          |
|---------------------------|---------------------------------------------------|
| DR-OWED-30-01 → **D-082** | Every exit class's value fits in an exit status   |

---

## 11. Assessment (CLAUDE.md §8.1)

- **Strict reading of a machine-read format — 7.** Proposed the exact field count and "do not
  trim" unprompted, then chose the strict newline form for a different shape of input. Missed that
  a dict replaces a repeated key; accepted `+` and leading zeros before the one-rule argument.
- **C23 fixed underlying enum types — 7.** Proposed the type unprompted as a replacement for
  two checks, with the compiler's representability rule as the reason.
- **Process exit status width — 4.** Proposed widening to `uint16_t` when classes outgrow
  `uint8_t`; followed the explanation of the low 8 bits. Knew the sanitizer's 1 and `abort`;
  `subprocess`'s negative `returncode` was new. `/ground-up` requested (§12).
- **stdio buffering and output errors — stays 6, provisional** (`krama-notes-29` §12).

---

## 12. Where the next chat starts

- **The `/ground-up` request:** concept *process exit status*, score 4, topic `posix`, packet
  `exit-status`, scope reading + lab (commands only, no code). Accept, queue or decline (§8.3).
- **Commit D-082** on `m1/harness`, then the kramac change (`uint8_t`, `Refs: D-082`), checked
  with GCC 14 and clang-19 and a planted out-of-range value watched failing.
- **Write `build_exit_codes_map`** from §8 and make the §4 removals. Plant one fault for each of
  D2–D7; settle item 98 there.
- **Then** the runner (`krama-notes-20` Appendix A.3).
