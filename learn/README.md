# Krama — Learning ledger

The parallel learning track. One row per packet taken through `/ground-up` (CLAUDE.md §8). This
file is an index. Each packet's evidence, reading and exercises live in its own folder,
`learn/<topic>/<packet>/`, whose `README.md` is the packet itself. The session story lives in
`PROJECT.md`, and the rules live in CLAUDE.md §8. Status meanings are defined in CLAUDE.md §8.6 and
are not repeated here.

Rows change status in place. A `declined` row is never removed (§8.3).

**Columns.** None of them is a closed set. Use the best fit, and add a word when nothing fits.

- **Topic** is the area a packet belongs to: `git`, `memory`, `types`, and so on. It is also the
  folder name. An exercise filed under one topic may still teach another.
- **Scope** is what the packet asks for: `reading`, `Q&A`, `lab` (commands to run, no program to
  write), `code`. Combine them with `+`.
- **Language** is filled in only when the scope includes `code`. Otherwise it is `—`.
- A packet's branch is its path: `learn/<topic>/<packet>` (COMMITS.md *Learning branches*).

**Packet folder.** Every packet folder holds these files, and the exercise code in whatever
sub-folders it needs.

- `README.md` — the packet: brief, guide set, reading, activity, summary specification, and the
  check set once it is issued (D-076).
- `lab-log.md` — predictions, results, and answers to the guide set and the log questions.
- `summary.md` — the written summary. It stays after the packet clears (D-070).
- `check-set.md` — the answers to the check set, by question number (D-076).
- `review/rNNN.md` — one file for each review pass (D-077).

| Topic | Packet | Scope | Language | Status | Score | Dates | Notes |
|---|---|---|---|---|---|---|---|
| memory | alignment | code | C | queued | — | queued 2026-10-10 | Bump allocator over a `static` buffer, outside Krama. Named first candidate by D-042; in Friction 2026-08-21 and 2026-09-17. Unassessed |
| portability | [portability-layers](portability/portability-layers/) | reading | — | paused | 4 | opened 2026-10-10; on hold 2026-12-11 | Language standard vs libc vs OS; surfaced asking about Windows dev (D-038). On hold so `cli/option-conventions` can run (CLAUDE.md §8.7) |
| git | [remote-tracking](git/remote-tracking/) | reading + lab | — | paused | 5 | opened 2026-10-21; on hold 2026-10-23 | Remote-tracking branches and non-fast-forward pushes; surfaced by workflow 2.0, Rule 4 scope (`aside-notes-02` §10). Nothing waits on it since D-041. On hold per `aside-notes-04` §12.1, while `portability-layers` was open; that packet is also paused since 2026-12-11 |
| types | affine-types | reading | — | queued | 6 | queued 2026-11-04 | Non-copyable Handlers consumed by nested `with`, reached unprompted; not yet applied to lending or compared with linear types / borrowing. `aside-notes-05` §9, §14. Packet not yet written |
| types | local-type-inference | reading | — | queued | 5 | queued 2026-11-04 | Hand-annotated deferred resolution correctly; attributed it to Go rather than Rust. `aside-notes-05` §7.2, §14. Packet not yet written |
| regex | [regex](regex/regex/) | reading + Q&A | — | queued | 5 | queued 2026-11-08; packet written 2026-11-13 | From `m1/cli-args` (`krama-notes-20` §6): class taken for a group twice, `+` read as a quantifier inside a class, no end anchor. Exit at 7, like any concept (CLAUDE.md §8.5); the 5–6 target in `krama-notes-20` §6 predates the gate and is superseded. Assessed 2026-11-13 on `tool/commit-hook` step 4: explained COMMITS.md's pattern correctly, then read `?` as a repeat on `fix(lex,parse,ast): x`. Accepted; queued under the one-active-packet limit |
| git | [reachability](git/reachability/) | reading + lab | — | queued | 5 | queued 2026-11-11; rescored 2026-11-30 | Branches as pointers and reachability. Modelled a branch as a container of its own commits: held `H1` outside `tool` when `tool` was cut from a `main` ahead of the remote. Followed range-as-subtraction and confirmed the null-OID failure by running it. Surfaced by `tool/commit-hook` step 6 (the `pre-push` range). Sits under `remote-tracking`. Rescored 3 → 5 on step 6 itself: chose the right commits on a shape where "the branch it happened on" fails, then reduced new and existing branches to one rule once shown where tracking refs live; mixed the stdin remote sha with the tracking refs twice first (`krama-notes-24` §8) |
| text | [character-encoding](text/character-encoding/) | reading | — | queued | 6 | queued 2026-11-12 | Encode vs decode, and who chooses. Asked unprompted what `open()` does when the declared encoding and the file's disagree; did not know git writes UTF-8 regardless of locale. Not yet compared strict-UTF-8 loud failure with single-byte silent failure. Surfaced by `tool/commit-hook` step 3 (`encoding=` in the hook). First assessed at 4 on a misread question, corrected to 6 |
| compilers | incremental-compiler-construction | — | — | declined | 6 | declined 2026-10-21 | Explained back and extended unprompted ("build drives the spec"); not compared with when it is the wrong approach. Declined: no formed language whose retrofitting cost could be weighed. `aside-notes-02` §11.1; PROJECT.md **Didn't**, 2026-10-20 → 2026-11-08 |
| compilers | name-mangling | reading | — | queued | 6 | queued 2026-12-03 | Proposed prefixing every emitted identifier unprompted, decoupling Krama names from C keywords, libc names and reserved names. The first spelling was random, which would break D-050's emitted-C comparison, and reused the runtime's `KRM_`. Settled as `krmc_` (DR-OWED-26-02). Accepted; queued under the one-active-packet limit. Packet not yet written |
| c | c23-constexpr | reading | — | queued | 6 | queued 2026-12-03 | Planned a constexpr table of `const char *`, which C23 forbids (pointers must be null); found the pointer-free `char[N][W]` form from *Modern C*, then tested the prediction that its compound-literal spelling needs N2819 (Clang 21) and moved to a named constexpr array. Scope: N3018's rationale against C++ constexpr. Packet not yet written |
| cli | [option-conventions](cli/option-conventions/) | reading + lab | — | cleared | 9 | opened 2026-12-08; cleared 2026-12-16 | Reached "a leading `-` is an option" unprompted and checked it against gcc and zig; held that GNU almost completely supports POSIX (it departs in three places). Surfaced by `m1/dump-exit-codes` (D-075, the first option). Feeds DR-OWED-29-01. Opened while `portability-layers` was open; that packet paused 2026-12-11 (CLAUDE.md §8.7). Cleared at 9 (6 at open): check-set bands 5–6 and 7–8 solid; 9–10 compared Go-style single-dash options and a `--` pass-through to `cc` against the convention, short of 10 on a wrong model of Go's `flag` and a lone `-` proposed against guideline 13. Review: [r001](cli/option-conventions/review/r001.md) |
| posix | [exit-status](posix/exit-status/) | reading + lab | — | open | 4 | opened 2026-12-24 | Proposed widening the exit-class enum to `uint16_t` past 255; the low 8 bits reaching a parent were not known. Followed the explanation; `subprocess`'s negative `returncode` new. Surfaced by `m1/harness` (`krama-notes-30` §7, §11; D-082) |
