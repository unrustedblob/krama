# Krama — Project State

> **Current** is overwritten each update. **Log** is append-only, newest last.
> Read Current for where things stand; read the Log tail backwards to rewind.

---

## Current

**Milestone:** 1 — descoped (D-048). Spec v2 is the reference: one `fn main() i32:` stub with `let`
bindings and a `return`, emitting C99-intersection C (D-065). Spec v1 is frozen and `[obsolete]`.

**Working on:** `m1/dump-exit-codes`, cut from `main` at `869d441`, ready to merge. kramac has
`--dump-exit-codes`; the harness will read its exit-code map from it alone, and kramac's build
checks the exit-code set at compile time (D-079). `fatal` is gone (D-080), and header macros carry
`KRAMA_` (D-081).

**Blocked on:** -

**Last green:** 2026-12-21, `make fmt && make clean && make check`: the format gate, and kramac and
kramac-san built from clean under STYLE.md §12's flags. The gate does not yet run the harness or
either binary.

**Next up:**
1. Merge `m1/dump-exit-codes` with `--no-ff`; confirm #21 and #28 show closed (their `Closes:`
   trailers are on branch commits); delete the remote branch.
2. r001's closing note (`docs/review/README.md` *Closing a review*), on the next stage branch.
3. The harness remainder (below).

**Paused packets:** `git/remote-tracking` (score 5) — the lab in
`learn/git/remote-tracking/README.md`, accepted 2026-10-21 and put on hold 2026-10-23. Nothing waits
on it now that D-041 answered Rule 4's scope. `portability/portability-layers` (score 4), paused
2026-12-11 so `cli/option-conventions` could run (CLAUDE.md §8.7). No packet is open.
`git/reachability` (queued, rescored 3 → 5 on 2026-11-30 by the `pre-push` work) sits under
`remote-tracking`, as do the queued `name-mangling` and `c23-constexpr`. The rest of the track is
in `learn/README.md`.

Then, after `m1/dump-exit-codes`:

- **The harness remainder** — `tests/stage/args/` with its cases written in the new syntax, plus
  the flag's two cases; the runner (`krama-notes-20` Appendix A.3); the exit-code map read from
  `kramac --dump-exit-codes`, with `parse_c_int`, the header parser and the self-check removed
  (D-079); and Makefile part B wiring the harness into `check`, naming clang-format-19. Each check
  gets a planted fault and is watched going red before its green is trusted (Friction 2026-09-18,
  2026-12-04). The compile check needs clang-19 alongside GCC 14 (D-066, D-067); the comparison
  needs clang-format-19 (D-071). A single output check at one point every successful path passes
  through, when `lex` arrives (gnulib `closeout`).
- **What is left of `m1/fatal-cleanup`** — `KRMExitStatus`'s tag spelling (`krama-notes-29`
  item 82). The rest landed on `m1/dump-exit-codes` (D-080, D-081).

**Deliberately incomplete** —

| Location | State | Intent |
|---|---|---|
| `Makefile` — `make test` | Builds the test binary, does not run it | `check` runs the binary directly meanwhile. Revisit when the `.krm`/`.expected` pairs land and `test` gains a runner |
| `tests/` — output volume | Full per-assertion output on every run | A quiet mode reducing a pass to `N / Total Passed` would make a full gate run read as a short checklist. Cosmetic until the corpus grows |
| Hooks — `pre-commit` | Absent. `commit-msg` and `pre-push` are built | COMMITS.md *Notes — deferred* carries the intended shape: build and format check only. Waits until the other two are habitual |
| `src/main.c` — argument contract | **Untested.** The harness validates manifests but has no runner, no fixtures, and is not in `make check`; commit 4's one-commit window stays open | The harness-remainder branch, after the descope. The fixtures need the new syntax |
| `src/exit_codes.c` — compile-time checks | Each proven once by a planted fault watched failing. No standing test guards against a check being deleted (D-079) | A compile-fail test in the harness, if a deleted check is ever missed |
| `tests/harness/kramat.py` — repository root | Taken as two levels above the driver file | Revisit whenever the directory structure changes (`krama-notes-19` §5.4) |
| `tests/harness/kramat.py` — per-case timeout | Absent; a hanging case stalls the run | A hang is loud, not silent. Add one on the first hang (`krama-notes-19` §7) |
| `tests/harness/kramat.py` — stdout | Unchecked under `expected = "#none"`, and `main` still dumps the file. The dump's write is unchecked too (r001 2.2, won't fix) | stdout gets real coverage with `.expected` files; the dump goes with the lexer (`krama-notes-18` §7.4) |
| `tools/hooks/commit-msg` — `fixup!`, `squash!`, `amend!` | Rejected: the structural check does not know the prefixes, though COMMITS.md Rule 3 recommends `--fixup` with `--autosquash`. Use `--no-verify` for the marker commit, or plain `rebase -i` | Accept the three as local-only markers, like `wip`, when the workflow first needs them; `pre-push` refuses them either way |
| `tools/hooks/commit-msg` — `Revert "…"` | Rejected: COMMITS.md states no rule for reverts | Decide the subject form, and whether git's own is kept, when the first revert is needed |
| `tools/hooks/commit-msg` — type and scope lists | Hard-coded copies of COMMITS.md's *Types* and *Scopes*, kept in step by hand | Scopes trimmed (D-074). Move to a TOML file read with `tomllib` on its own branch, after the harness driver is complete; until then the copy is small enough to keep by hand, and a missed update shows as a refused commit (`krama-notes-23` §5) |
| `tools/hooks/commit-msg` — cleanup it cannot see | Mirrors git's default cleanup only: an explicit `--cleanup`, `commit.cleanup`, `core.commentChar` / `commentString` (including `auto`), and an exported `GIT_EDITOR=:` can make git keep or strip lines the hook judged otherwise | Handle each when it is first used |
| `learn/` packets — support documents | No process. A packet's owed decision entries, `PROJECT.md` state and ledger labels landed on `m1/dump-exit-codes`, after a one-off merge of `main` with `--no-verify`: the `commit-msg` hook has no label for merging `main` into a stage branch | Settle a process, with COMMITS.md and the hook, when the next packet needs it |

---


## Log

<!--
One entry per working session. Append at the bottom. Never edit a past entry —
if something turned out wrong, say so in a later entry.

Keep it short. Three sentences per field is plenty. The failures are the most
valuable part: they are what redirects review and what workout exercises get
built from.
-->

### 2026-08-12 — Spec closed, pre-implementation

**Did.** Consolidated design sessions 01–06 into `krama-spec-v1.md`. Established `DECISIONS.md` and
this file.

**Worked.** Milestone 1 specification is closed. Lexical grammar, EBNF, precedence table, type
judgments, division semantics, and trap conditions are all settled. No open item blocks AST
construction.

**Didn't.** No code written yet by design.

**Friction.** n/a

**Stubbed.** n/a

**Next.** Baseline coding standards, then AST node definitions.

---

### 2026-08-14 - First commit submitted, implementation started

**Did.**

1. Coding standards setup, document STYLE.md - may be progressively updated if needed.
2. Simple `main()` function written. It opens the file (currently stored in variable in source), reads it into a buffer and dumps output to `stdout`

**Worked.**

1. `goto` ladder correct on first attempt.
2. `exit_status` initialized as 1 and set to 0 once at the end.
3. `ferror` and `feof` handling on `fread`.

**Didn't.**

| Review Pass | Issue # | Bug | Resolution |
|---|---|--- | ---|
| 1 | [#1](https://github.com/unrustedblob/krama/issues/1) | Heap overread as `buf` was not `NUL` terminated | `buf` is allocated `file_sz + 1` bytes and last byte is set to  `NUL` |
| 1 | [#2](https://github.com/unrustedblob/krama/issues/2) | Missed `goto cleanup_file` on `fseek` failure | Included `goto` |
| 2 | [#3](https://github.com/unrustedblob/krama/issues/3) | Setting `buf[file_sz]` to `NUL` before checking `malloc` status | Moved it after the `malloc` check. Consequence of "rushed update" related to bug:[#1](https://github.com/unrustedblob/krama/issues/1) |
| 2 | [#4](https://github.com/unrustedblob/krama/issues/4) | Incorrect format string `%ld` used for `size_t` | Missing `-Wformat-signedness` flag. Updated to `%zu`, the correct format string. **Note** Review claimed -Wformat alone would catch it, that was wrong; identified by leaving the incorrect string in to test it. |
| 3 | N/A - Style | No `void` in `main()` as parameter | C23 standard allows this, but as stated in STYLE.md - 8.1, `void` is kept for consistency. Updated parameter `void` |
| 3 | [#5](https://github.com/unrustedblob/krama/issues/5) | Empty file reported as error `malloc(0)` can return `NULL` | Fixed incidentally by adding 1 to the `file_sz` when calling `malloc` |

**Friction.**

Makefile - `CC ?= gcc` is inert. The build ran cc. Attempt to get it working by using below:

```make
ifeq ($(origin CC),default)
  CC = gcc
endif
```

This did not work. For now, using `override CC = gcc` but this will ignore any command line variables for `CC` - so this needs to be resolved before we need to try multiple compilers.

**Stubbed.** - n/a

**Next.**

1. Start work on the Arena and its API.
 
---

### 2026-08-21 — Arena iteration 1, macro rules settled

**Did.**

1. Arena allocator, first iteration. Opaque handle (`struct Arena *`), `arena_create` takes no
   parameters, chained fixed-size blocks prepended at the head, bump allocation with computed
   padding. `arena_reset` deferred past milestone 1.
2. STYLE.md §8.4 added, naming the five jobs only a macro can do; §7.1 scoped so its `#define`
   clause reads as being about naming values rather than about macros generally. Version 1.1 → 1.2.
   Recorded as D-022.
3. Alignment study — reading list and exercises collected before attempting the cursor design,
   rather than copying the arithmetic without understanding it.
4. Extended the technique-index skill with the named techniques this work surfaced.

**Worked.**

1. Design questions were answered in dependency order — ownership first, then what the AST asks of
   the allocator, then the API — so each answer constrained the next rather than being revisited.
2. Dropping the capacity parameter from `arena_create` removed a failure mode instead of handling
   it. `main` has no basis for choosing a block size, so the parameter had no legitimate caller.
3. The allocate-or-die decision paid for the block layout: with two allocations per block there is
   a partial-failure state, but since OOM exits there is no unwind path to write.

**Didn't.**

- n/a

**Friction.**

Alignment arithmetic did not go in on first reading. Specifically: why STYLE.md §9.2 says to compute
the padding rather than round the address up, and why forming a pointer past one-past-the-end is a
defect even when it never fires. Resolved by working the wrap case on a small address space by hand
rather than accepting the formula. This is a candidate for a standalone workout — a bump allocator
over a `static` buffer, outside Krama — per the friction convention below.

**Stubbed.** See the *Deliberately incomplete* table. Mark/release, per-type alignment, and ASan
poisoning of arena memory are all absent by decision, not by oversight.

**Next.**

1. Complete the arena unit tests, failure paths included.
2. Decision records for the arena's implementation choices — no capacity parameter, separate block
   and data allocations over a flexible array member, pointer cursor with a `size_t` companion.
3. The fatal-error module and the assertion mechanism, which STYLE.md §13 defers to "before the
   lexer" and which the arena has already forced into the open.
4. AST node definitions.

---

### 2026-08-25 — Arena iteration 1, Unit Testing (1)

**Did.**

1. Tested `arena_create` and validated initial state of the arena.
2. Tested three scenarios of allocation:
  a. **Regular Case**: The request is within the available space in the current block.
  b. **Tight Fit**: The request is exactly the sapce available in the current block.

**Worked.**

1. Arena created correctly, initial capacity matches the fixed block initial capacity.
2. Regular case allocation working as expected, cursor and available space checked and verfied cursor/retrned pointer is aligned


**Didn't.**

1. The tight fit case failed.

| Review Pass | Issue # | Bug | Resolution |
|---|---|--- | ---|
| 1 | [#6](https://github.com/unrustedblob/krama/issues/6) | Program aborts when passing allocationr equest with exact fit | The contraint was updated to handle teh equal scenario as well |


**Friction.**

- n/a

**Stubbed.** See the *Deliberately incomplete* table. Mark/release, per-type alignment, and ASan
poisoning of arena memory are all absent by decision, not by oversight.

**Next.**

1. Complete the arena unit tests, failure paths included.
2. Decision records for the arena's implementation choices — no capacity parameter, separate block
   and data allocations over a flexible array member, pointer cursor with a `size_t` companion.
3. The fatal-error module and the assertion mechanism, which STYLE.md §13 defers to "before the
   lexer" and which the arena has already forced into the open.
4. AST node definitions.

---

### 2026-08-30 — Arena iteration 1, Unit Testing Complete

**Did.**

1. Arena API tested, fatal-error module ready

**Worked.**

1. Arena created correctly
2. Allocations working, tested regular case, max fit and tight fit cases
3. Tests passing.
4. The fatal error module is working and records the file, function and line at which the failure occured before caloing the handling function.

**Didn't.**

- n/a

**Friction.**

- n/a

**Stubbed.** See the *Deliberately incomplete* table. Mark/release, per-type alignment, and ASan
poisoning of arena memory are all absent by decision, not by oversight.

**Next.**

1. Get it reviewed.
2. Decision records for the arena's implementation choices — no capacity parameter, separate block
   and data allocations over a flexible array member, pointer cursor with a `size_t` companion.
3. AST node definitions.

---

### 2026-09-17 — Arena iteration 1 reviewed and closed

**Did.**

1. Full review pass over `arena.c`, `arena.h`, `fatal.c`, `fatal.h` and `tests/test_arena.c` against
   STYLE.md and the spec. Everything raised is either fixed or recorded below.
2. `allocate` restructured around command-query separation — `compute_padding` returns a number,
   `move_cursor` is the only mutator, one growth decision per allocation.
3. Zero-size requests now abort, with the precondition documented in `arena.h` (D-029).
4. Header doc comments carry STYLE.md §9.5's lifetime vocabulary.
5. Decision records for the arena's implementation shape: D-027 (separate block and buffer
   allocations), D-028 (pointer cursor with a `size_t` companion), D-029 (zero-size aborts).
6. Test suite extended to 39 checks — padding-forced growth, and an allocation immediately after
   growth checked for alignment and placement rather than only for capacity change.

**Worked.**

1. Command-query separation in `allocate` came from re-reading the code, not from the review — the
   review only supplied the name afterwards. Splitting the computation from the move is what made
   the alignment invariant provable instead of argued.
2. Design questions were answered before code, in dependency order: ownership, then what the AST
   asks of the allocator, then the API. Each answer constrained the next rather than being revisited.
3. Sanitizers found what the tests could not. Every block was leaking while all 34 tests passed;
   ASan reported it on the first run. STYLE.md §9.2's warning is about *arena* bugs specifically —
   block bookkeeping is still visible to it.
4. The allocate-or-die decision paid for the block layout. Two allocations per block create a
   partial-failure state, but since OOM exits there is no unwind path to write (D-027).
5. Reading before implementing on alignment. The study list and the hand-worked wrap case came
   first, so the formula was understood rather than copied.

**Didn't.**

| Review Pass | Issue # | Bug | Resolution |
|---|---|--- | ---|
| 2 | [#7](https://github.com/unrustedblob/krama/issues/7) | Memory leak when adding block | Identified by reviewer, included `fsanitize` flags in Makefile. The issue was in prepending the new block, instead of pointing the new block to the current one, it pointed to `->next`, which was null - fixed |
| 2 | [#9](https://github.com/unrustedblob/krama/issues/9) | The OOM path prints identifiers | The `FATAL` macro printed the condtion on the `FATAL_EXIT_PATH` which is meant for system/env issues. Fix, restricted the condition printing to `FATAL_PATH_ASSERT` |
| 2 | [#10](https://github.com/unrustedblob/krama/issues/10) | `assert` instead of `static_assert` | Using a runtime check for somthing that could be validated at comile time. Fix, used `static_assert` |
| 2 | [#11](https://github.com/unrustedblob/krama/issues/11) | `assert` for internal invariants in `allocate` and `move_cursor` |  |
| 2 | [#12](https://github.com/unrustedblob/krama/issues/12) | `GROWTH_FACTOR` defined but not used | Replaced hardcoded numbers with `GROWTH_FACTOR` |
| 2 | [#13](https://github.com/unrustedblob/krama/issues/13) | Assumptions fail when `align` becomes a param | Arena interface currently aligns to `max_align_t` but the future plan is to pass in the required alignment. Enahancements: <br> 1.  `mak_align` is now replaced with `compute_padding` - this allows us to localize the cursor moving to just `move_cursor` <br> 2. `allocate` now checks and validates alignment, computes padding, checks if a grow is required and simply moves the cursor once by padding and once by requested size <br> 3. `add_block` checks for enough space including maximum possible padding bytes for a request|
| 2 | [#15](https://github.com/unrustedblob/krama/issues/15) | Handle `allocate(arena, 0)` | Allocation requests of 0 bytes are treated as `FATAL` and abort |

**Friction.**

1. **The growth condition took three attempts.** The first used `&&`, which made one conjunct
   permanently true and, in the case it appeared to guard, skipped growth and aborted instead. The
   second split it into two `if`s — which closed the gap but could grow twice for one allocation and
   left the dead conjunct in place. The third, one subtractive test with `||`, was correct and
   shorter than both. Both wrong versions *looked* like they handled the padding case; only tracing
   the false branch showed otherwise.
2. **Padding accounting circled for several exchanges.** Whether to fold `align - 1` into the
   request or subtract it from the ceiling — both work, doing both double-counts. Resolved by fixing
   which function owns which check before touching the arithmetic again.
3. **The sanitizer build failed to link.** `-fsanitize=address` was on the compile line but not the
   link line; ASan's runtime is pulled in by the driver at link time, so the result was a wall of
   undefined `__asan_*` references. STYLE.md §12 wants `address,undefined` as a separate target, not
   in `CFLAGS`.

**Stubbed.** See the *Deliberately incomplete* table. Two new rows this session: abort paths are
untested pending a process-per-case driver, and test 2's capacity assertion is weaker than it looks
and is deliberately left until the milestone 2 arena revision.

**Next.**

1. Initialize the arena in `main`.
2. AST node definitions — Appendix A is the checklist. This also settles the block size, which is
   currently a round number rather than a derived one.
3. The diagnostic sink. STYLE.md §13 defers it to "before the lexer" and spec §2.1 has the scanner
   emitting diagnostics, so it blocks the lexer rather than the AST.
4. Lexer.

**Note for next session.** Alignment arithmetic now appears in Friction twice (2026-08-21 and this
entry). Per the convention below, that graduates it from candidate to scheduled: a bump allocator
over a `static` buffer, outside Krama.

---

### 2026-09-18 — Git workflow settled, merge gate in the Makefile

**Did.**

1. Branch and merge workflow decided and recorded: short-lived, local-only `m<N>/<stage>` branches
   from an up-to-date `main`, rewritten with `git rebase -i --exec "make check"`, reviewed, then
   merged with `--no-ff` carrying a dense stage summary (D-030).
2. Commit subject rules amended: type mandatory, scope optional and drawn from a closed vocabulary,
   issue numbers moved out of the subject into `Refs:` / `Closes:` trailers (D-031).
3. COMMITS.md rewritten around both — new *Branches* and *Merging* sections, the merge gate as an
   ordered list, updates to Rules 1, 3 and 4, and hook-regex notes.
4. Makefile: `fmt`, `fmt_check` and `check` added, `.PHONY` completed,
   `-fno-sanitize-recover=undefined` added to `SANFLAGS`.
5. First run of the workflow on itself — `m1/workflow` is the branch that introduces the workflow.

**Worked.**

1. Checking the reference instead of trusting it. The per-stage-squash idea was attributed to
   chibicc; the repository turned out to be 316 linear commits with no merges at all, and a
   `historical/old` branch holding the original history. That killed one option and reframed two
   others.
2. Deciding the merge style *before* writing the Makefile targets. `check` exists because D-030
   needs a per-commit gate; the target's shape fell out of the decision rather than the reverse.
3. The exit-status experiment. Two builds of an `INT_MAX + argc` program showed UBSan reporting the
   overflow and still exiting `0`. A flag added on reasoning alone would have been believed; this
   one was watched failing first.
4. Reading the Makefile with the new target in mind surfaced the `MAKECMDGOALS` trap before it
   could bite (see Friction).

**Didn't.**

1. **Pushed branches and pull requests** — rejected for a solo project. A pushed branch makes Rule 4
   ambiguous, and the whole workflow depends on rewriting the branch freely before merging.
2. **Check results in the commit message.** A hand-written "39/39 passed" is a claim, not evidence.
   Left to `pre-push` and CI; a `Checks:` trailer is the shape if it is ever wanted.
3. **Retroactive history rewriting** to make past work fit the new workflow. Rule 4 forbids it and
   the history is pushed; the workflow starts from this branch.

**Friction.**

1. **`MAKECMDGOALS` holds what was typed, not what gets built.** The test-mode block was guarded by
   `$(filter test,$(MAKECMDGOALS))`, so `make check` — which *builds* `test` as a prerequisite —
   would have left sanitizers, `-DFUNC_TEST_SUITE` and the test sources switched off, with an empty
   `TEST_TARGET`. Fixed with `$(filter test check,...)`. The gate would have been silently
   configured wrong rather than failing loudly.
2. **UBSan does not fail by default.** `-fsanitize=undefined` reports and continues, so a run with
   undefined behaviour still exits `0` and every layer above it — Make, then
   `git rebase --exec` — sees success. Only `-fno-sanitize-recover=undefined` closes it.
3. **"Whose exit status is this?"** twice in one session: `make test` exiting `0` after a
   compile-only run, and `echo $?` after `gcc` reporting the compiler rather than the program that
   was never run. Both looked like passes.
4. **The first commit message needed an amend** — subject was a noun list rather than imperative,
   and the `Refs:` trailer was missing. The conventions are written down; applying them is not yet
   automatic.

**Stubbed.** Four new rows in *Deliberately incomplete*: `make test` still builds without running,
`check` never compiles `src/main.c`, test output has no quiet mode, and all three hooks are absent.

**Next.**

1. Merge `m1/workflow` into `main` with `--no-ff`, then delete the branch.
2. Initialize the arena in `main` — first stage under the new workflow, so first real branch.
3. AST node definitions — Appendix A is the checklist; also settles the block size.
4. The diagnostic sink, then the lexer.

**Note for next session.** The alignment-arithmetic exercise from the previous entry is still
scheduled and untouched: a bump allocator over a `static` buffer, outside Krama.

---

### 2026-09-19 — Renamed to Krama, workflow's second run

**Did.**

1. Renamed the project from funC to **Krama** (D-032): `.krm` sources, `.krm` / `.expected` test
   pairs, `kramac` binary, `KRAMA_` macros and guards, `krama_` emitted runtime, `Krama` in prose and
   `krama` in code.
2. Ran the workflow end to end for the second time on `m1/rename`, this time with three logical
   commits: the COMMITS.md command-sequence appendix, the documentation rename, then identifiers and
   fixtures.
3. Added the command-sequence appendix to COMMITS.md — the seven steps as runnable commands with the
   reasoning for each check inline.
4. Consolidated the fixture corpus: `tests/fc-src/` and `tests/funC_src/` with `.fc` and `.func`
   became `tests/krama_src/` with `.krm` throughout. Renamed the working copy to match.
5. Settled the scope of what gets renamed: live documents and every *pointer to a file* change;
   decided entries and note prose keep saying funC, because they record a project that carried that
   name at the time.

**Worked.**

1. Checking every candidate name against reality rather than taste. `mouse`, `koa`, `tav`, `naja`
   and `bug` each looked fine and each was taken — `tav` by an existing C-inspired language, which
   is the same category as this project. Three searches per candidate (the name as a language, the
   extension, the repository) cost minutes and removed five names.
2. Surveying with `git grep -i` before changing anything. 341 matching lines, of which 159 were the
   English word "function" — the real work was about 180 lines, and 11 identifiers. Knowing the
   split before starting is what made a blind `sed` avoidable.
3. Splitting the branch by logical change rather than by file. COMMITS.md carried two unrelated
   changes — a title rename and a new appendix — and `git add -p` staged them into separate commits
   from one file.
4. The gate caught nothing this time, which is the correct outcome for a mechanical change, and
   `make check` still proved the `KRAMA_TEST_SUITE` rename reached every header: a define renamed in
   the Makefile but missed in `arena.h` would have failed the test build outright.

**Didn't.**

1. **`sutra`** — the closest miss, naming the genre of terse rule-texts expanded by a teacher, which
   is what the spec and the planned book already are. Dropped for the Kama Sutra association.
2. **`kerf`** — the runner-up, and the better *story*: a kerf has width, and cutting as though it
   does not is the beginner's error that this language's position on overflow refuses to make.
   Dropped because `krama` describes both the artifact and the method of building it.
3. **`anu`** and the rest of that family — all girls' names, which ruled out the shortest and
   cleanest Sanskrit options.
4. **Rewriting history** so the project appears always to have been Krama, as chibicc did. Rule 4
   forbids it, and the rename is itself part of the record.
5. **A book chapter.** Agreed the K&R-style walkthrough is worth writing, and that chapters are
   written when a milestone *closes*, not as the language moves. Its examples should be actual
   corpus files, so `make check` proves the book still compiles.

**Friction.**

1. **`git grep` searches contents, never filenames.** Every sweep this session was blind to
   `funC2.func`, which survived the extension rename with its basename intact. The check for names
   is `git ls-files | grep -i func`, and it reads the *index*, so it only tells the truth after
   staging.
2. **Case-sensitivity is a tool, not a detail.** `funC` cannot match `FUNC_TEST_SUITE`; `FUNC_`
   cannot match `__func__`. Surveying wants `-i`; changing things wants precise patterns. A blind
   `sed 's/func/krama/g'` would have produced `kramation` and broken `fatal.h` outright.
3. **`sed 's/funC/krama/g'` would also have turned `cfunC` into `ckrama`.** Ordered substitutions,
   longest first, or exclude the file.
4. **Lowercase spellings hid from the sweeps.** `funcrt.c` in two spec sections and `.func` in
   several places matched neither `funC` nor `FUNC_`. Found only by searching lowercase `func`
   separately.
5. **An edit was undone by a file handed back for pasting.** The Status line of D-032 had a clause
   trimmed, then the trimmed version was overwritten by a regenerated copy built from a stale read.
   Caught in review. Worth preferring targeted edits over whole-file replacement when a file is
   already being edited by hand.

**Stubbed.** One new row in *Deliberately incomplete*: `src/main.c`'s hardcoded absolute fixture
path, which broke once already when the working copy was renamed.

**Next.**

1. Initialize the arena in `main`, on `m1/arena-init` — or folded into `m1/ast-nodes`, since block
   size depends on node size. Decide before naming the branch; the name is permanent once merged.
2. Fold `all` into `check` so the gate compiles `src/main.c`. The gap is harmless only while
   `main.c` does nothing, which stops being true with the arena in it.
3. AST node definitions — Appendix A is the checklist.
4. Rename the GitHub repository, then `git remote set-url`.

**Note for next session.** The alignment-arithmetic exercise is still scheduled and untouched: a
bump allocator over a `static` buffer, outside Krama. Session numbering is also owed — the
`DECISIONS.md` template's `Session: ##` has never been filled in, and tying it to the note number is
the cheapest fix, since both increment together.

---

### 2026-09-21 — Lexer before AST, first-iteration lexer design

**Did.**

1. Reordered the milestone: the lexer comes before AST node definitions, and the arena is no longer
   tied to the next step. The test applied was "which stage has every input either built or
   decided" — only the lexer passes, since the AST's input is the token, which does not exist yet.
2. Settled the token buffer: one allocation of `n + 1` tokens, justified by a documented invariant
   (every token covers at least one byte, no two share a byte, EOF is the only zero-width token) and
   asserted on every append, per STYLE.md §9.3.
3. Separated two tables that had been one: character classes (what the scanner reads) and token
   kinds (what it emits). Whitespace and comments have classes and no kinds.
4. Settled the scanner's shape: the first character picks the rule, and that rule alone decides
   where the token ends. The "context flags" idea (`in_char_literal`) is not state — it is which
   branch of the code is running.
5. Queued two decisions, later recorded as **D-033** (the diagnostic sink is settled inside the
   lexer stage, not before it) and **D-034** (stop at the first lexical error).

**Worked.**

1. Refusing to design the AST without its input. Reading chibicc's `struct Node` and harec's
   `ast.h` side by side produced no decision, and the reason was structural: both are shaped by what
   the parser needs to hold, and the parser does not exist. That was evidence the order was wrong,
   not that the reading had failed.
2. Tracing a concrete bad input through the whole pipeline. `let x$y: i32 = 1;` showed that the
   parser only asks whether an identifier makes sense *in position*, never whether it is one, so
   `x$y` would reach `cc`. That settled identifier validity as the lexer's job and produced the rule:
   each phase rejects what it is the first able to see.
3. Deriving the bound properly rather than from an example. `x+1` shows `n` tokens are *reachable*;
   the *ceiling* needs the two invariants. The distinction is what makes the comment at the buffer
   worth writing.

**Didn't.**

1. **`n / 2 + 1` as the token bound** — the first guess, assuming every token is followed by a
   separator. `x+1` is three tokens in three bytes and the bound gives two, so the third append
   overflows.
2. **"A separator is a character."** A token ends wherever the next character cannot continue it;
   `x` ends at `+` because `+` cannot be part of an identifier, not because `+` separates.
3. **Recording errors and continuing**, for now — D-034. It is the better behaviour and it is
   cheap in the lexer specifically, but nothing yet needs two errors from one run.
4. **A milestone-plus-counter branch scheme** (`m1/lex:1/…`). `:` is illegal in a Git ref name, and
   the merge commits on `main` already record order.

**Friction.**

1. **Claude stated twice that `krama-spec-v1.md` was not in the project files.** It was. The whole
   first-draft design was worked out without consulting §3, which meant `#` (comments) and `@`
   (builtins) were missing from the character table, `<`, `>`, `&`, `|`, `^`, `!`, `[`, `]` and `"`
   were included despite not being in milestone 1, and maximal munch and keyword post-filtering were
   treated as deferrable when §3.3 already requires them. Reconciled in `krama-notes-11` §8 — read
   that section before writing the lexer.
2. **A guessed bound looks like a proof.** `n / 2 + 1` reads as reasoning and is not; it survived
   until a three-byte example was tried against it. Any fixed-capacity buffer now gets the
   adversarial input written down next to the invariant.
3. **`STYLE.md` §13's trigger contradicted its own premise.** The section says conventions are
   settled when the work reaches them, yet the sink row said "before the lexer" — a guess about when
   the need would arrive, made before any error existed to report. D-033 moves it.

---

### 2026-09-23 — Test harness, argument contract, corpus layout, commit plan

**Did.**

1. Studied Nora Sandler's test suite and settled what Krama keeps (corpus layout, per-stage runs,
   accept/reject by exit status) and what it changes (content comparison at stage boundaries, rather
   than treating the compiler as a black box).
2. Scoped the branch now open as `m1/cli-args`: `main` takes exactly one argument, a file path.
   Reframed what is testable — the **argument contract**, not the dump, since the dump does not
   survive the lexer while the argument contract outlives every mode.
3. Settled exit codes (**D-035**): a small owned enum, `KRM_` prefix, success `0`, remaining classes
   from `2`, `1` left unused.
4. Settled the corpus (**D-036**) and the driver (**D-037**): one TOML manifest per stage,
   invocation explicit per case, expected dumps as sibling files, symbolic exit names, a Python
   driver using the standard library only. The last of these amends spec §11.1 — the first change to
   the spec since it closed.
5. Fixed the branch's commit plan: docs, unit-test moves, Makefile part A, exit-code header and
   `main`, then driver and fixtures. Added a `cli` scope to COMMITS.md, and tied `DECISIONS.md`'s
   `Session` field to the note number, which the 2026-09-19 entry had flagged as owed.

**Worked.**

1. Separating inputs from results. The first manifest sketch had `Actual` and `Pass/Fail` columns —
   a committed file the driver would rewrite on every run, dirtying the tree. Inputs only; results go
   to stdout.
2. Noticing that three of the six cases have no input file at all. "No argument", "two arguments"
   and "a directory as the argument" are defined entirely by their invocation, which is why a
   pairs-on-disk layout could not hold them and a manifest could.
3. Reading what `PROJECT.md`'s row actually asked. "Fold `all` into `check`" asks for **compilation**
   coverage — `main.c` is filtered out of the test build, so nothing compiles it — not for the
   production binary to be *run*. That dissolved an apparent need to invent something for the gate to
   invoke.
4. Checking the commit order against COMMITS.md Rule 1 before writing anything. The first plan put
   the driver before `main`, which would have failed `rebase --exec "make check"` at the merge gate.

**Didn't.**

1. **A `.expected` that duplicates the input.** With `main` dumping the file verbatim, the expected
   output *is* the input — two files kept in sync by hand, both dead when the lexer lands.
2. **Keeping a permanent dump mode** so the roundtrip stays testable. A flag whose only user is one
   test, proving something every lexer case proves implicitly.
3. **`--version` as the thing the gate runs.** Proves almost nothing and contradicts the
   one-argument contract just decided.
4. **`errno` values and `sysexits.h` as exit statuses** — D-035. Also **CSV** (quoting rules no
   shell can parse), **directory-inferred invocation** (renaming a folder would change what the tests
   do), and **a shell driver** (spec §11.1's original wording, amended by D-037).
5. **Collapsing commits 4 and 5** to remove the one-commit window where `main`'s new behaviour has
   no harness. The diff would be large and there would be nowhere to state the gap.

**Friction.**

1. **Exit code `1` is already taken.** A sanitized build exits `1` when ASan or UBSan fires
   (notes-09 §9.1). Had `1` also meant "rejected the input as designed", the harness could not have
   distinguished a correct rejection from a sanitizer catch, and the sanitized pass would have
   stopped being a check without anything failing. Found late, while numbering the enum.
2. **The catch-22 was only half seen.** "I cannot test `main` without the driver" is true; so is
   "the driver cannot be tested without `main`". Something has to be first, and the question is which
   untested window to accept — not how to avoid one.
3. **Two builds, one filename.** A sanitized `kramac` and a production `kramac` writing to the same
   path means the last build wins and the harness may silently run the wrong binary. Distinct output
   paths, and `clean` has to know about both.
4. **`krama-notes-12` closes with the pre-reorder milestone order** (arena init, AST nodes, sink,
   lexer). It was written in the same session as the reorder and did not pick it up. Notes are
   append-only records, so it stands — `krama-notes-11` supersedes it.

---

### 2026-09-25 → 2026-11-08 — `m1/cli-args` closed, cut short

**Did.**

1. Three builds with three object trees, and `all` folded into `check` so the gate compiles
   `main.c`. `main` takes exactly one path and exits with an owned class from `src/exit_codes.h`
   (D-035, with `INTERNAL` added); a directory is detected with `fstat` + `S_ISREG`, which made the
   transpiler POSIX.1-2008 (D-038).
2. Designed the harness on paper first: the case manifest (`krama-notes-18` — `[[case]]`, five
   required keys, full exit names, stderr checked both ways, `#derive` / `#none` / a path), the
   driver's shape and three error levels (`-19`), and parts 1–2 as pseudocode (`-20`).
3. Wrote `tests/harness/kramat.py` parts 1–2 and ran the first review as a file: r001, filed as
   #16–#20 through `gh` by Claude Code, fixed and closed. The dump cross-check is #21.
4. Recorded D-039 (the harness parses `exit_codes.h`; the light parser and its rules) and D-040
   (Python 3.13). STYLE.md 1.6 gains a Python row: ruff, author-side, outside the gate.
5. Removed the scratch `tests/krama_src/test.krm`; fixtures live under `tests/stage/` (D-036).
   Cut the branch short: fixtures, the runner and Makefile part B wait for the new syntax.

**Worked.**

1. **"Where does it become apparent?"** sorted every validation rule in one question: what the TOML
   contract can check alone is a manifest error, anything needing another file is a case error.
2. **Predict, then run.** Predicting `parse_c_int`'s output for six inputs before running them
   exposed the reversed digit order — and showed `"0b101"` passing by being a palindrome.
3. **Review as a file of numbered findings.** Each finding kept its number through the issue, the
   fix and the closing, so nothing was lost between rounds.
4. **Straight and narrow, applied repeatedly.** The timeout, the hardened header parser, the dump
   cross-check and the fixtures were each deferred with a named trigger instead of built ahead of
   need.

**Didn't.**

1. **A hand-kept exit-code map, X-macros, and program-side metadata** — D-039. Also **a hardened
   header parser** ahead of the `--dump-exit-codes` cross-check.
2. **Rewriting `args` into absolute paths.** kramac runs in the stage directory instead, so the
   manifest is the command line (`krama-notes-19` §5.6).
3. **Python 3.11 or 3.12** — D-040. 3.12 is the technical minimum and was never run.
4. **`#skip` / `#ignore`** for `expected`: they imply a file exists and is being disregarded.
5. **A per-case timeout** — nothing has hung yet, and a hang is loud.
6. **Finishing the fixtures on this branch.** They would be written in a syntax about to be replaced.

**Friction.**

1. **Regex** — a character class taken for a group twice, `+` read as a quantifier inside a class,
   no end anchor so partial matches passed, a quantifier that demanded two digit runs. Classed as a
   concept with a fluency target of 5–6 (`krama-notes-20` §6); the ledger row lands with
   `m1/ground-up`. The parser was parked on prefix-and-split for now.
2. **The fix round broke `parse_c_int` again**: splitting characters into ranges rejected every
   `9`. The self-check only ever saw `0` and `2`, and the issue's own test table had no `9`.
3. **A runtime version check cannot catch a syntax error.** The PEP 701 f-strings fail compilation
   on old Pythons before the check runs; and the check itself compared versions as strings.
4. **A comprehension's `if` sees the raw element.** Stripping in the expression did not apply to the
   filter, so indented comments mentioning a class were parsed as enumerators (r001 2.5).
5. **The reviewed code was never committed**, so r001's "before" state is not in git. This is the
   strongest argument for workflow 2.0's commit-before-review rule (`krama-notes-21` §6).
6. **Claude reviewed without loading the project context** at the start of the manifest session and
   asked questions the notes had already answered. Same failure as the 2026-09-21 entry.

**Stubbed.** Five new rows in *Deliberately incomplete*: `main`'s argument contract is untested;
the header parser is light (#21); the root is two levels above the driver; no per-case timeout;
stdout is unchecked under `#none` and `main` still dumps the file.

**Next.**

1. Merge with `--no-ff`, without rewriting — the last merge under D-030.
2. Descope and workflow 2.0, the harness remainder, `m1/ground-up` (D-041/D-042, STYLE.md 1.7) and
   `m1/fatal-cleanup`; order decided after the merge.

**Note for next session.** Settle when `Refs:` trailers go in, and whether reviewed commits may be
rewritten, before the first merge under workflow 2.0: D-030's `rebase -i` and the review links
contradict each other. The alignment exercise is still untouched.

---

### 2026-10-20 → 2026-11-08 — Workflow 2.0, reviews as issues, owed decisions

**Did.**

1. Superseded D-030 with **D-041**: stage branches are pushed and pushed history is final, so Rule 4
   covers every pushed ref and nothing is force-pushed. Cleanup moved from the merge gate to a push
   gate (`rebase -i --exec "make check" @{upstream}`); the squash at merge is gone; no pull
   requests; remote branches deleted after merging.
2. Wrote the review rules as `docs/review/README.md`: one file per pass with a **Follows** field,
   findings stated at their escalation step — failing inputs, not locations — and follow-up passes
   that rerun them with fresh outliers. Issues are titled `<branch>-rNNN · <group>: <summary>`.
   COMMITS.md keeps only the git side; CLAUDE.md §5.3 points at the README.
3. `Closes:` now takes one line per issue (`aside-notes-06`).
4. Adopted **`DR-OWED-<source>-NN`** for decisions reached but not yet written. Relabelled the asides,
   the ledger and `krama-notes-21`; DECISIONS.md *Notes on use* and CLAUDE.md §6 carry the rule.
5. Discussions held as asides, not yet built: the M1 descope (`aside-notes-02`), the project cull
   and layout (`aside-notes-04`), and the workflow itself (`aside-notes-03`, promoted to
   `krama-notes-22`).

**Worked.**

1. **A requirement settled what an experiment was meant to.** "Issues must point at commits that
   exist" answered Rule 4's scope and the force-push question outright; the lab built to decide them
   was no longer needed for that.
2. **Checking GitHub against its own documentation.** The comma-list failure was confirmed from
   GitHub's docs — one keyword per reference — rather than worked around.
3. **Reviews as the escalation, written down.** Outliers derived at rerun time test whether the
   defect was understood, not whether the shown cases were patched. r001's fix round — every `9`
   rejected while the table passed — is the case it is built for.
4. **Placing rules by audience.** The review format left COMMITS.md once the question "why is it
   here?" was asked; the README sits beside the reviews it governs.

**Didn't.**

1. **Force-pushing stage branches with `--force-with-lease`** — every rewrite orphans the commits an
   issue links to.
2. **Pull requests** — one contributor; a second place to look.
3. **A `pre-push` hook running `make check`** — a slow hook trains `--no-verify`.
4. **Trailers added only at a cleanup rebase** — moot once pushed history is final.
5. **The review format in COMMITS.md** — moved to `docs/review/README.md`.
6. **`/ground-up` declined: incremental compiler construction**, scored 6 (explained back and
   extended unprompted; not yet compared with when it is the wrong approach). Reason: there is no
   formed language whose retrofitting cost could be weighed (`aside-notes-02` §11.1).

**Friction.**

1. **A comma-listed `Closes:` closed one issue.** r001's fix commit carried
   `Closes: #16, #17, #18, #19, #20`; only #16 closed. Claude Code then attributed the comma form to
   COMMITS.md, which never contained it.
2. **Pre-assigned decision IDs went stale twice.** `/ground-up`'s D-039 and D-040 were taken by the
   harness decisions, then its promised D-041 and D-042 were taken by the order of merges. Two notes
   and several replies cited numbers that pointed at the wrong entries.
3. **Two copies drifted.** The project context and the repository disagreed on COMMITS.md and
   DECISIONS.md numbering, and now hold two different CLAUDE.md 1.1 files. Mirroring the repository's
   paths in the context is what made the drift visible.
4. **D-041's index row and D-030's status went in without the entry body.** Found while moving the
   review rules; the entry was then written.

**Stubbed.** Two rows in *Deliberately incomplete*: the `pre-push` hook now has a defined job
(reject `wip`, `fixup!`, `squash!`) and is unwritten; CLAUDE.md's tracking is undecided, owed as
DR-OWED-A01-02.

**Next.**

1. Merge `m1/workflow-2`; check each `Closes:` issue shows closed; delete the remote branch.
2. Confirm r001's #17–#20 are closed.
3. Branch order after that: the M1 descope, the harness remainder, `m1/ground-up`,
   `m1/fatal-cleanup`.

**Note for next session.** The `remote-tracking` detour is paused, and `portability-layers` is still
open — the one-active-detour conflict is unresolved. The alignment exercise is still untouched.

---

### 2026-09-29 → 2026-11-09 — `/ground-up` lands as a parallel learning track

**Did.**

1. Designed `/ground-up` (`aside-notes-01`): a concept scale with stated evidence that requests a
   packet below 7, a separate language-fluency axis that never triggers one, a guide set up front
   and a check set held back, and sparring in C, C++, Zig, OCaml, Go and Rust.
2. Revised it before landing: the track belongs to no milestone, each packet runs on its own branch
   `learn/<topic>/<packet>`, and the ledger is `learn/README.md` with topic, scope and language
   columns.
3. Wrote **D-042** (`/ground-up`) and **D-043** (CLAUDE.md tracked) before the commits citing them.
   CLAUDE.md was committed at 1.1, then 1.2. §2 now states that workflow help — commit messages,
   review files, issue text, git steps — is not project code.
4. COMMITS.md: the `learn` type and *Learning branches*. STYLE.md 1.7: `learn/` in the layout,
   sparring C held to STYLE.md, and the CLAUDE.md row's typo fixed.
5. Brought D-041's body in line with the review rules, through an issue.
6. Migrated the ledger and the `remote-tracking` packet into `learn/`, added the owed regex row, and
   set its exit at 7 like any concept.

**Worked.**

1. **Committing CLAUDE.md at 1.1 first.** The `/ground-up` change reads as a diff in
   `git log -p CLAUDE.md`, which is the evidence D-043 is for.
2. **Decisions written before the commits that cite them.** No commit message carries an owed
   label; every `Refs:` resolves.
3. **Comparing the disk copy with the context before numbering.** It found the corrupted context
   copy and D-041's lag before either was built on.

**Didn't.**

1. **A separate sparring repository** — indirection between two repositories, and the learning kept
   apart from the evidence.
2. **Running a packet on the stage branch that surfaced it, or `m<N>/learn-<concept>`** — the track
   belongs to no milestone, and a packet can outlive its stage.
3. **A flat `learning/<concept>/` with `learning/LEDGER.md`** — one more name, and no room for a second
   packet on a topic.
4. **`learn(<concept>)` as a scoped type** — sparring work does not divide cleanly by concept.
5. **Fluency targets as a gate before the check set**, and **per-packet exit scores** — correct usage
   gates the check set (C at fluency 7); regex exits at 7 like any concept.
6. **Gleam, Hare, TypeScript, Haskell, Swift, Ada/SPARK and Odin** as sparring languages (D-042).
7. **A COMMITS.md rule for `ground-up`'s unprefixed name** — a one-off.

**Friction.**

1. **The context's DECISIONS.md was corrupted.** A draft of D-041 sat pasted four times inside
   D-032's *Supersedes* line and once more before D-041. The disk copy was clean; only a comparison
   made before numbering showed it.
2. **Two copies drifted again.** D-041 on disk was its first draft while the context held the later
   text, and the disk CLAUDE.md §5.3 still carried the inline review rules. Same failure as the
   previous entry's Friction 3.
3. **Two commits went in without a type** — "add learn/ to style layout" and "record D-042 and D-043
   in aside notes". COMMITS.md makes the type mandatory; the deferred `commit-msg` hook is what
   would have caught it.
4. **`learn:` was used before COMMITS.md defined it**, because the commit order put `learn/` ahead
   of the COMMITS.md edits. Harmless, and accepted as a temporary misalignment.

**Stubbed.** The CLAUDE.md-tracking row leaves *Deliberately incomplete*. The ledger's
`portability-layers` link points at a folder not written yet. Sparring build outputs go into
`.gitignore` when the first one appears.

**Next.**

1. Merge `ground-up`; check the D-041 issue shows `closed`; delete the remote branch.
2. Confirm r001's #17–#20 are closed.
3. The git hooks on `tool/commit-hook` — `commit-msg` and `pre-push` — before anything else is pushed: two untyped
   commits reached this branch, and pushed history is final.
4. Then the M1 descope, the harness remainder and `m1/fatal-cleanup`. Packet branches are cut only
   after the merge.

**Note for next session.** The one-active-packet conflict between `remote-tracking` (paused) and
`portability-layers` (open) is still unresolved. The alignment packet is still untouched.

---

### 2026-11-09 → 2026-11-30 — `tool/commit-hook`: the `commit-msg` and `pre-push` hooks

**Did.**

1. `commit-msg` in five steps (`krama-notes-23`): the subject found the way git's cleanup finds it,
   the 50/72 lengths, the commit kind from `MERGE_HEAD`, types and scopes checked against
   COMMITS.md's closed vocabulary, merge labels checked for shape and identity, `wip` as a type.
2. `pre-push` (`krama-notes-24`): for each ref, the commits reachable from the local SHA and from
   none of the remote's tracking refs, refused if any subject starts `wip`, `fixup!`, `squash!` or
   `amend!`; a listing that fails refuses the push. Recorded as **D-045**, with **D-044** (the
   repository `ruff.toml`) earlier on the branch.
3. Four reviews run in scratch repositories with a bare remote: r001 filed #23–#25, r002 and r004
   were clean, r003 filed #26 (a remote path with a space let a `wip` through). All fixed.
4. COMMITS.md gained tool branches, the `wip` type, and the hook rules moved into *Format* and
   *Pushing*; the README gained *Setup*; STYLE.md 1.8 and 1.9; the review layout became
   `docs/review/<branch>/`.

**Worked.**

1. **One closed vocabulary over many symptom checks.** `0380a11` replaced the uppercase, underscore
   and digit checks with a membership test against *Scopes* and closed the whole class, including
   inputs nobody had listed.
2. **Predict, then run.** Printing `argv` and stdin before writing the loop, and predicting each
   field first, found the full ref names, the live remote sha and the null OID before any code
   depended on them.
3. **Reviews that run the hook.** Every claim in r002–r004 was an executed input. That found the one
   real defect in `pre-push` and both of Claude's wrong claims.
4. **Keeping each hook to one job.** Refusing the allowlist kept `pre-push` from becoming a second
   copy of `commit-msg`'s rules.

**Didn't.**

1. **C for the hooks** — a compiled hook needs a build step, and an unbuilt hook is skipped
   silently.
2. **`main..local` as the outgoing range** — it misses commits whenever local `main` is ahead.
3. **The stdin remote sha as the range's lower bound** — one ref only, and zeros on a new branch.
4. **A type allowlist in `pre-push`**, **case-insensitive markers**, and **`make check` in the
   hook** — D-045, D-041.
5. **`MERGE_MSG` and `--no-merged`** for the merge checks — the first is written by a conflicted
   cherry-pick too; the second proves only that some unmerged branch exists.

**Friction.**

1. **The motivating case is on `main` for good:** `Merge branch 'ground-up' ground-up: …`, git's
   default line glued to the real subject, and two untyped commits before it.
2. **Silent stale writes.** Three writes to disk reported success and left old content, until files
   were sent once, from a fresh path, and read back. Now in the project instructions.
3. **Reachability.** A branch was modelled as a container of commits, then the walk was read from
   parent to child, then the stdin remote sha was mixed with the tracking refs. Scored 3, now 5.
4. **Contracts of small calls.** `$` matching before a trailing newline, `"".split("\n")` being
   `['']`, `rstrip` on the whole output changing only the last line, and a command built by
   splitting a string. Each was found by running it.
5. **"Ready" before it was committed**, twice, and once with a `wip:` commit on top that the hook
   itself then refused. A squash also ran into an already-pushed commit before being backed out.
6. **Claude was wrong four times:** two crash predictions from a stale copy, `fullmatch` said not to
   depend on `rstrip`, a remote said unable to hold a space, and a tree tag said to make `rev-list`
   fail. All caught by evidence.

**Stubbed.** Two new rows in *Deliberately incomplete*: `commit-msg`'s type and scope lists are
hard-coded, and it cannot see cleanup settings beyond git's default. `fixup!`, `squash!`, `amend!`
and `Revert "…"` stay rejected by `commit-msg`. The *Hooks* row now covers `pre-commit` only.

**Next.**

1. Merge `tool/commit-hook` with `--no-ff`; check #24–#26 show `closed`; delete the remote branch.
2. The M1 descope, the harness remainder and `m1/fatal-cleanup`.
3. Decide DECISIONS.md's layout before it grows further.

---

### 2026-11-30 → 2026-12-04 — `m1/descope`: spec v2, the sweep, the STYLE cut

**Did.**

1. Descoped M1 under "build drives the spec" (D-048): spec v2 written from D-048–D-068, v1 frozen
   as `[obsolete]`, the arena culled (D-052), decisions split one per file (D-046).
2. Swept v1's decisions: ten clobbered, and D-047's boundary replaced by the removal test (D-072).
   Notes 01–08 and 11 tagged `[stale]`.
3. Cut STYLE.md to what the code exercises (D-073, 1.12) and commit scopes to what the tree holds
   (D-074); added `cull`. `src/` brought in line with 1.12.

**Worked.**

1. One principle, applied three times. The spec, the style guide and the commit vocabulary each
   shrank to what has evidence, and each cut was a single test, not a list of trims.
2. Testing a boundary on real entries. D-012 broke D-047 on its second ambiguous case, which is
   exactly what D-047's *Revisit if* predicted.
3. Distrusting a quiet pass. `make clean` before `make check` showed the earlier silent green had
   compiled nothing.

**Didn't.**

1. `aside-notes-04` §4's STYLE pass, which kept next-stage rules and examples. Overtaken by D-073.
2. Keeping D-047 and marking three entries superseded: the index would point at answers never given.
3. `drop` or `trunc` as the removal type; an entry for every new scope; "a scope's first commit is
   a `feat`" as a rule — a module-extracting `refactor` breaks it.

**Friction.**

1. **The sweep's list was short by three.** D-010, D-006 and D-007 were missing from notes 27 and
   **Current**, and the eight-entry sweep (`b73b4a0`) landed before D-072, so history holds two.
2. **A silent gate.** `make check` on an up-to-date `build/` compiled nothing and exited 0. `FATAL`
   has the same blind spot: never expanded, so never compiled.
3. **Helix read `.h` as C++**, so headers were never formatted on save. Found only because
   `fmt_check` would have refused `fatal.h`.
4. **`3de285e`**, the spec commit, went in as unscoped `docs:` and is pushed; D-074 later removed
   `spec` anyway.
5. **Claude was wrong three times:** a `git log -1` that printed one commit, `-Wconversion` said to
   watch an explicit cast, and a correct conversion statement misread as a gap (a `/ground-up`
   request raised and withdrawn). A draft sent as a file also landed in the repo as
   `Claude outputs/`.

**Stubbed.** `FATAL` compiles for the first time at its first call (`m1/fatal-cleanup`). The abort
paths row leaves *Deliberately incomplete*: the in-process suite it described went with the arena.

**Next.**

1. Merge `m1/descope` with `--no-ff`; confirm the carried issues; delete the remote branch.
2. The harness remainder, then `m1/fatal-cleanup`.

---

### 2026-12-07 → 2026-12-21 — `m1/dump-exit-codes`: the flag, the command line, the exit-code list

**Did.**

1. `--dump-exit-codes` from one X-macro list, with compile-time checks for D-035's rules. The
   harness will read its map from the dump alone; D-079 supersedes D-039 and D-075.
2. The command-line convention, D-078, through the `cli/option-conventions` packet (opened at 6,
   cleared at 9), with D-076 and D-077; `portability-layers` paused; `main` merged into the branch
   with `--no-verify`, a stated exception; CLAUDE.md 1.7.
3. Reviews r001 and r002: #27 fixed; #28's 2.1 fixed, 2.2 won't fix (a stub).
4. `fatal` removed (D-080); header macros prefixed `KRAMA_` (D-081); STYLE.md 1.13; spec 2.1, then
   2.2.

**Worked.**

1. **Planting each fault once.** The duplicate-value fault showed the `switch` naming both
   entries of each pair, which is why it stayed.
2. **Asking who reads a promise.** The ascending order had no consumer, so it left the contract
   with its check.
3. **`strace` before theory.** It showed the write happening at `exit`, which led to `fflush`, the
   return value and the sticky `ferror`.

**Didn't.**

1. **A compile-time order chain** (`-1 < … < UNKNOWN + 1`). It works, but nothing reads the order
   (D-079).
2. **`EXIT_IF`, an `exit_if` function, and split `FATAL_*_IF` macros** (D-080).
3. **A guard prefix of its own, a prefix only for public contracts, and `E` for "error"** — prior
   art reads `e` as "dies on failure" (D-081).
4. **`#undef` at the end of a `.c` file** — nothing after it can see the macro.
5. **Closing #28 by hand** — the merge closes it.

**Friction.**

1. **2.2 was filed against a stub.** CLAUDE.md §1 says stubs are not bugs; a reviewer error.
2. **`printf` succeeded into the buffer**, and the device write failed at `exit`, after every
   check had passed.
3. **`Closes:` acts only on the default branch.** #28 stayed open after the push.
4. **The hook cannot label a merge of `main` into a stage branch;** a packet's support documents
   had no home; the packet merged without its own log entry.
5. **From the packet chat:** an `amend!` marker line corrected instead of the message beneath it,
   a push made without reading `@{upstream}..`, and check-set question 3's ambiguous wording.
6. **Claude was wrong four times:** a correct answer read as a gap (the second time), STYLE.md's
   `fatal` references counted as three when there were nine, a comment assumed to be in the
   header, and the cost of spelling names out undersold: every use changes, not only the list.

**Stubbed.** The header-parser row leaves *Deliberately incomplete*. New row: the compile-time
checks are proven once, not by a standing test. The stdout row records the unchecked dump write.

**Next.**

1. Merge; confirm #21 and #28 closed; delete the remote branch.
2. r001's closing note, on the next stage branch.
3. The harness remainder, then `KRMExitStatus`'s spelling.

---

## Conventions

- **Dates, not session numbers**, in the log. Session numbers live in the decision entries.
- **Reference decision IDs** where relevant: "chose flat array over linked list here, follows D-003."
- **Do not delete failures.** A dead end that took three hours is worth more in this file than the
  fix that eventually worked — the fix is in the code, the dead end is not recoverable from
  anywhere else.
- **Friction drives exercises.** Anything listed there twice is a candidate for a standalone workout
  in a non-Krama domain — arena allocation over an integer list, tagged unions over a toy JSON value.
  Keeping the domain separate keeps practice code out of the transpiler.
- **Update Current before pushing a repomix export.** It is the first thing read during review, and
  it is what prevents deliberate stubs from being flagged as bugs.


