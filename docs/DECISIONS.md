# Krama — Decisions Index

Rationale record. The **specification** (`krama-spec-v1.md`) says what Krama *is*; this document says
why, what was rejected, and when to reopen.

**Precedence:** where this document and the spec disagree, **the spec wins**. If a decision changes,
edit the spec *and* add a new entry here that supersedes the old one. Never edit a decided entry in
place.

**IDs** are permanent and never reused. `D-###` in commit messages and code comments points here.

---

## Index

| ID | Decision | Status | Session |
|---|---|---|---|
| D-001 | Transpile to C, not to machine code or IR | Decided | 01 |
| D-002 | Build an AST rather than syntax-directed translation | Decided | 01 |
| D-003 | Arena allocator for the AST | Decided | 01 |
| D-004 | String slices into one source buffer | Decided | 01 |
| D-005 | Spans on every token | Decided | 01 |
| D-006 | Verification scope: semantics + interpreter + properties | Decided | 01 |
| D-007 | No implicit conversion anywhere | Decided | 02 |
| D-008 | Type-directed `@print`, not fixed format specifiers | Decided | 02 |
| D-009 | Cascading recursive descent over Pratt | Decided | 02 |
| D-010 | Iterative EBNF plus a separate associativity table | Decided | 02 |
| D-011 | Fixed-width types, defined by spec not host | Decided | 03 |
| D-012 | `#` line comments | Decided | 04 |
| D-013 | `/` has no integer signature | Decided | 04 |
| D-014 | Euclidean division for `//` and `%` | Decided | 05 |
| D-015 | Trap on integer division faults | Decided | 05 |
| D-016 | `@` prefix denotes the intrinsic namespace | Decided | 05 |
| D-017 | Single unary minus, not recursive | Decided | 06 |
| D-018 | Milestone restrictions live in the checker, not the grammar | Decided | 06 |
| D-019 | Transpiler source targets C23 | Decided | 07 |
| D-020 | Emitted C standard | Deferred | 07 |
| D-021 | String interning for identifiers | Deferred | 07 |
| D-022 | Macros permitted for what only macros can do | Decided | 08 |
| D-023 | Assistant interaction rules live in CLAUDE.md | Decided | 09 |
| D-024 | Arena initial capacity is fixed, not caller-supplied | Decided | ## |
| D-025 | `CHECK` stays a macro until the lexer tests land | Deferred | ## |
| D-026 | `arena_reset` deferred past milestone 2 | Deferred | ## |
| D-027 | Block header and buffer are separate allocations | Decided | ## |
| D-028 | Pointer cursor with a `size_t` companion, not an offset | Decided | ## |
| D-029 | Zero-size allocation requests abort | Decided | ## |
| D-030 | Short-lived local branches, merged with `--no-ff` | Superseded by D-041 | ## |
| D-031 | Commit scope is optional; issue numbers go in trailers only | Decided | ## |
| D-032 | The language is named Krama; `.krm`, `kramac` | Decided | ## |
| D-033 | Diagnostic sink is settled inside the lexer stage, not before it | Decided | 11 |
| D-034 | Stop at the first lexical error | Decided | 11 |
| D-035 | Exit codes are a small owned enum, not `errno` or `sysexits.h` | Decided | 13 |
| D-036 | Test corpus is one manifest per stage, invocation explicit | Decided | 14 |
| D-037 | Test driver is Python, standard library only | Decided | 14 |
| D-038 | Transpiler targets POSIX.1-2008; emitted runtime stays ISO C | Decided | 16 |
| D-039 | The harness parses `exit_codes.h` for its exit-code map | Decided | 18 |
| D-040 | The test driver's minimum Python is 3.13 | Decided | 21 |
| D-041 | Stage branches are pushed; pushed history is final; reviews are tracked as issues | Decided | 22 |
| D-042 | `/ground-up`: a parallel learning track, assessed, outside the transpiler | Decided | A-01 |
| D-043 | `CLAUDE.md` is tracked in the repository | Decided | A-01 |
| D-044 | Python lint settings live in a repository `ruff.toml` | Decided | 23 |
| D-045 | `pre-push` refuses local-only markers and checks nothing else | Decided | 24 |

**Status values:** `Decided` · `Deferred` · `Superseded by D-###` · `Reopened`

**Session** is the numbered discussion note the entry came from (`krama-notes-NN-*`).
Entries before D-033 predate that convention and carry `##`.
`A-NN` marks an entry that came from an aside note (`aside-notes-NN-*`) rather than a
`krama-notes` session.

---

## Entries

### D-014 — Euclidean division for `//` and `%`

**Status:** Decided · **Session:** 05 · **Spec:** §7

**Decided.** `//` and `%` yield the unique `(q, r)` with `a = qb + r` and `0 ≤ r < |b|`. The
remainder is always non-negative.

**Rejected.**
- *Truncated* (C's native behavior). Free to emit — no helper at all — but `-7 % 2 = -1`, so the
  result cannot be used as an index without a guard.
- *Floored* (Python). Remainder carries the divisor's sign. Agrees with Euclidean whenever the
  divisor is positive; diverges only on negative divisors.

**Why.** The division algorithm from number theory is the Euclidean one, and a non-negative
remainder makes `i % n` safe as an array index unguarded — the case where truncation actually bites.
Cost is identical to floored: both need a helper, both are a few lines.

**Consequences.**
- Requires a runtime helper; `//` and `%` are not emitted as native C operators.
- The helper must not form `|b|` directly — that overflows at `INT32_MIN`.
- The differential interpreter must implement this independently (D-006), not call the helper.
- Uniqueness of `(q, r)` means property tests fully characterize correctness for these operators.

**Revisit if.** Signed modulo appears in a measured hot path and the helper's branch costs something
real. Note that reversing this is a **breaking language change**, not an optimization.

**Reference.** Boute, *The Euclidean definition of the functions div and mod*.

---

### D-009 — Cascading recursive descent over Pratt

**Status:** Decided · **Session:** 02 · **Spec:** §10.2

**Decided.** One parser function per precedence level, mapping one-to-one onto the precedence table.

**Rejected.** Precedence climbing / Pratt parsing — one function driven by a binding-power table.

**Why.** The EBNF-to-code correspondence is literal and checkable by eye, which serves the
verification aim directly. funC's operator set is deliberately small, so the extra functions are
affordable.

**Consequences.**
- Each new precedence level costs a function and a rewiring of the chain.
- Adding an operator mid-chain means editing two functions.

**Revisit if.** Comparison, equality, and logical operators push the count past roughly eight
functions. **Planned migration, with a twist:** when refactoring to Pratt, *keep the old parser* and
differential-test the two on randomly generated expressions, asserting identical ASTs. A
verification harness falls out of a refactor that was happening anyway.

---

### D-019 — Transpiler source targets C23

**Status:** Decided · **Session:** 07 · **Spec:** n/a (implementation, not language)

**Decided.** The transpiler is compiled with `-std=c23`, pinned explicitly in the Makefile.

**Rejected.**
- *C99.* Would require the negative-array-size idiom for compile-time assertions, `<stdbool.h>`,
  `#define`/`enum` workarounds for scalar constants, and `__attribute__` extensions for
  `noreturn`.
- *C11.* Gets `_Static_assert` and anonymous unions but not `constexpr`, keyword `static_assert`,
  fixed-underlying-type enums, or standard attributes.
- *Leaving the standard unpinned.* A compiler upgrade would then silently change language semantics
  and break build reproducibility — the same argument as pinning the clang-format version.

**Why.** C23's additions remove sharp edges the coding standards were otherwise written to work
around, rather than adding conveniences. Concretely: `constexpr` repeals the "const is not a
constant expression" wart; keyword `static_assert` needs no header; fixed-underlying-type enums
shrink high-volume struct tags; standard attributes replace compiler extensions; `bool` needs no
include.

**Consequences.**
- Toolchain floor: GCC 14+ or Clang 18+.
- STYLE.md §5.3, §5.4, §6.2, §6.4, §7.3, §8.1 are written against C23 and would need reverting
  if this changed.
- clangd and clang-format support for the newest syntax may lag; verify editor integration before
  relying on a feature.
- `-Wstrict-prototypes` loses its correctness role, since `f()` and `f(void)` are equivalent in C23.
- **Open verification:** fixed-underlying-type enums may weaken `-Wswitch` exhaustiveness checking.
  Test before adopting `enum TokenKind : uint8_t`. If the warning stops firing, keep the plain enum.

**Independent of D-020.** This governs only what compiles the transpiler. It places no constraint
on what the transpiler emits.

---

### D-020 — Emitted C standard

**Status:** Deferred · **Session:** 07 · **Spec:** §13 item 3

**Deferred.** No decision until a genuine fork appears in generated code.

**The question.** What standard must a *user's* compiler accept to build funC output? This is a
portability promise made to users and is unrelated to D-019.

**Expected forks.** `_Bool` / `<stdbool.h>`, anonymous structs and unions, `_Static_assert`.
`_Generic` is explicitly *not* a fork — spec §9.4 rules it out on other grounds.

**Why deferred.** Milestone 1 emits only `<stdint.h>`, `<stdio.h>`, `int32_t`, `float`, `uint8_t`,
`printf`, and the trap helpers. All of that is valid C99. Nothing forces the choice yet.

**Revisit when.** The first emitted construct that requires C11 or later. Likely trigger: `bool`
arriving in funC (phase 2), which raises `_Bool` versus an `int`-based encoding.

---

### D-021 — String interning for identifiers

**Status:** Deferred · **Session:** 07 · **Spec:** n/a (implementation)

**Deferred.** Milestone 1 keeps identifiers as `{ptr, len}` slices into the source buffer (D-004).
No intern pool.

**The question.** Should each unique identifier spelling get one canonical allocation, so that
comparing two identifiers is pointer equality rather than length-plus-`memcmp`?

**Rejected as a motivation.** Interning *keywords* up front to replace scan-time keyword
recognition. Spec §3.3 post-filters `IDENT` against 8 keywords — a length check and a handful of
`memcmp`s. Interning performs equivalent work under a different name, and the real win in that path
is already captured: once keywords are distinct `TokenKind` values, the parser compares integers.

**Why it will be worth doing later.**
- **Symbol lookup becomes pointer comparison.** The type checker resolves every `VarRef` against a
  scope; interned, that is `a == b`. With nested scopes, functions, and struct fields this is the
  checker's hot path.
- **Uniqueness becomes a structural invariant**, not a discipline. Tables keyed on names get a
  free perfect hash — the pointer itself.
- **Names acquire a home for attached data.** `is_keyword`, later `is_builtin`, a precomputed hash,
  and a cached mangled name all live on the entry. Range predicates over the token enum do not
  scale past keywords: `@print` / `@cast` / `@sizeof` are not a contiguous range of anything.

**Revisit when.** The type checker gains a real symbol table with nested scopes. That is the point
at which pointer-equality lookup stops being theoretical.

**Consequences when adopted.**
- Partially supersedes D-004. Slices remain — spans need them — but *identity* moves to the pool.
- **Spans must stay on the token, not on the interned entry.** One entry for `x`, but the `x` on
  line 4 and the `x` on line 9 need different spans. Easy to conflate.
- The arena (D-003) is the right substrate: interned strings never die. Hash buckets are the
  growable part and stay separately allocated.
- Adds a hash table and one allocation per unique spelling — structure the current design does not
  have.

**Target design.** Clang's `IdentifierTable`: one entry per unique spelling, keywords pre-populated
with their token kind stored on the entry, so scanning becomes "intern, then read the kind off the
result" with no separate keyword check at all. The argument for interning is not that it is faster
than what milestone 1 does — it is that it collapses two lookups into one.

**Reference.** *Crafting Interpreters* ch. 20, closing section (clox interns every string).
Clang Internals Manual, Lexer and Preprocessor Library. Lisp symbols / obarray as the idea in its
original form.

---

### D-022 — Macros permitted for what only macros can do

**Status:** Decided · **Session:** 08 · **Spec:** n/a (implementation) — STYLE.md §8.4

**Decided.** STYLE.md gains §8.4, naming the five jobs that have no non-macro spelling: include
guards and conditional compilation, `#`/`##`, call-site capture via `__FILE__` / `__LINE__` /
`__func__`, taking a type as an argument, and a value the preprocessor itself must read. A macro
doing one of these names which, in a comment; a macro that cannot name one should have been a
`static inline` function. §7.1's clause about `#define` gains a scope qualifier.

**Rejected.**

- *Leaving it unwritten.* No rule is smaller than a rule, and nothing in the guide actually banned
  macros. But it restricted `#define` in two places (§5.4, §7.1) and permitted it nowhere, and
  silence in a rules document is read as prohibition. §7.1's "textual, unscoped, untyped, and
  invisible in a debugger" is an argument about naming values; lifted out of context it reads as a
  general indictment, and out of context is how a rule gets read during review a year later.
- *A general prohibition with narrow exceptions.* The honest written form of what was previously
  assumed. Rejected because the premise does not hold: what C23 removed the need for is the
  macro-as-scalar-constant, and `static inline` had already displaced the macro-as-function long
  before that. Neither touches the five remaining jobs, so a prohibition would be a rule whose
  exceptions are its entire content.
- *`constexpr` tables as a way to avoid macro-built tables.* Considered directly, as an alternative
  route to the enum-to-string problem §7.6 defers X-macros for. **Tested and rejected on the
  language, not on taste:** C23 requires a `constexpr` object of pointer type to be initialized with
  a null pointer constant, so `constexpr const char *names[]` does not compile; the 2D form
  `constexpr char names[][N]` compiles but silently drops the NUL when a string exactly fills its
  row, with no warning under `-Wall -Wextra -Wpedantic`; and elements of a `constexpr` aggregate are
  not constant expressions, so there is no compile-time indexing to be had. `static const char
  *const` remains correct and is what §5.4 already blesses. Verified on GCC 13; re-verify on the
  GCC 14+ floor.
- *A new top-level section.* Placed where it belongs topically — near §5 or §7 — it would renumber
  sections that D-019 cites by number. Appended after §14 it would sit orphaned past the review
  checklist. §8.4 puts it beside §3.7 and §8.1, next to the thing a macro is most often mistaken
  for.

**Why.** The restriction was written from an assumption that macros are a footgun as a class. They
are not; two specific uses were, and both have replacements. The rule that actually discriminates is
not "avoid macros" but "name the job" — the five listed jobs have no alternative spelling, and
anything else does, which makes the list itself the test.

**Consequences.**

- §7.1 amended to carry its own scope. §5.4 and §7.1's substance are untouched: both concern the
  macro-as-constant, which stays replaced.
- The two items §13 defers to "before the lexer" — the assertion mechanism and the diagnostic sink —
  now have their permission in place. Both need the caller's `__FILE__` and `__LINE__`, which forces
  a macro; that no longer has to be relitigated while designing them.
- New review item: every macro's comment names its job. §14 checklist gains a line.
- STYLE.md 1.1 → 1.2.
- Does not reopen D-019. C23 is what makes `constexpr` available for the constants; the macro jobs
  listed here predate it and are unaffected by the standard target.

**Revisit if.** A sixth job appears that the list does not cover. The list is the rule, so a macro
nobody can file under one of the five is either a mistake or evidence the list is incomplete — and
which of those it is has to be argued, not assumed.

**Reference.** Gustedt, *Modern C*, which treats macros as ordinary tools with a naming discipline
rather than as a hazard. Linux's `__user` / `__iomem` and Microsoft's SAL annotations as the prior
art for annotation macros, and the reason they are worth little without a tool that reads them.

---
### D-023 — Assistant interaction rules live in `CLAUDE.md`

**Status:** Decided · **Session:** 09 · **Spec:** n/a (process, not language or implementation)

**Decided.** A root-level `CLAUDE.md` states how the assistant participates: a default of not
writing this project's code, an escalation ladder from prose to generic C, four named roles
(`/mentor`, `/teacher`, `/reviewer`, `/toolman`), and a single-response override (`/BURNOUT`). It
carries no language or style rules of its own; it points at the four existing documents and states
their precedence. Design deliberation stays outside the repository — `CLAUDE.md` governs the coding
sessions, not the decisions that feed them.

**Rejected.**

- *No file; paste the documents into each session.* Zero drift, since there is only ever one copy of
  each rule. Rejected on cost and on fidelity: the paste is lossy in practice — `PROJECT.md`
  **Current** is the thing most often left out, and it is the thing that prevents a deliberate stub
  from being reported as a bug.
- *One instruction — "act as a mentor" — with no roles.* Less machinery, and machinery that is never
  used is worse than none. Rejected because the modes want opposite defaults: mentoring withholds
  the answer to make it be derived, review withholds the answer to make it be found, and teaching
  gives the answer and then tests it. A single mode cannot be all three, and in practice collapses
  to whichever the last message sounded like.
- *Making `CLAUDE.md` self-contained by restating the spec and STYLE rules inside it.* Genuinely
  attractive: the file would work standing alone, with no assumption about what else got read.
  Rejected because two documents asserting the same rule diverge on the first amendment to either,
  and the divergence is found by whoever follows the stale copy. This is the failure the precedence
  clause at the top of this file already exists to prevent; adding a fifth authority would make that
  clause harder to state, not easier.
- *A blanket prohibition on generated code with no override.* Cannot be eroded, which is its whole
  merit. Rejected because a rule with no relief valve is abandoned wholesale under pressure rather
  than suspended for one response — and the abandonment is silent, where a `/BURNOUT` is a legible
  event. It also discards the signal: the request marks fatigue, which is information worth having.
- *Permitting test code to be generated,* on the grounds that tests are scaffolding around the
  artifact rather than the artifact. Rejected: spec §11 makes the test strategy a first-class part
  of the project, and the differential harness in §11.2 is a harder design problem than most of the
  transpiler. Handing it over would remove the most instructive work in milestone 1.

**Why.** The scarce resource in this project is not correct code — that is a search away — but the
experience of producing it. A rule that only says "teach, don't tell" is unenforceable because every
individual snippet looks justifiable in the moment. The ladder makes the concession ordinal instead:
each rung must be earned, so drifting to finished code requires visibly skipping steps rather than
just being helpful. The roles then exist because withholding is correct in three different ways and
naming which one is in force is cheaper than inferring it every turn.

**Consequences.**

- `STYLE.md` §3.1's layout gains `CLAUDE.md`; STYLE.md 1.3 → 1.4.
- Any language or style rule that appears in `CLAUDE.md` is a defect in `CLAUDE.md`, not a second
  opinion. It is a behaviour file and holds no authority over the code.
- Two venues, deliberately: design argument outside the repository, coding sessions inside it. A
  decision reached in a coding session is not decided until it lands here as an entry.
- Adding a role or a rung is an edit to `CLAUDE.md` **and** a superseding entry here. The set is
  small on purpose.
- `/toolman` is scoped to `tools/`, which makes `STYLE.md` §3.1's stdlib-only rule load-bearing for
  a second reason — it now also bounds what the assistant may write.
- The `technique-index` skill's guardrails are incorporated by reference rather than restated, for
  the same reason the spec is.

**Revisit if.** The project stops being primarily a learning exercise — at that point the ladder is
pure cost and should be dropped rather than tuned. Or if a fifth role is wanted twice, which is
evidence the four are cutting the space wrongly rather than that one is missing.

**Reference.** The `technique-index` skill's own guardrails ("name it; do not build it", pseudocode
first) as prior art for the same constraint arrived at independently.

---

### D-024 — Arena initial capacity is fixed, not caller-supplied

**Status:** Decided · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

**Decided.** `arena_create` takes no capacity parameter — `struct Arena *arena_create(void)`. The
arena always starts its first block at a fixed internal baseline (`BLOCK_INIT_CAP`) and grows by
the doubling-then-chaining policy STYLE.md §9.2 already states: double until `BLOCK_MAX_CAP`, then
chain fixed-size blocks.

**Rejected.**
- *Caller-supplied initial capacity, sized off the source file's byte length.* Attractive because
  `main` is the one place in the pipeline that actually holds a concrete number. Rejected because
  milestone 1's arena holds AST nodes specifically, and byte count doesn't predict node count — token
  density, expression complexity, comments, and whitespace all move the ratio, so the hint would be
  noise wearing a signal's clothes.
- *Today's unenforced caller-supplied capacity.* `arena_create` currently takes any `size_t` and
  `malloc`s it directly for the first block, with no ceiling check — `BLOCK_MAX_CAP` is only enforced
  inside `add_block_`, so a caller can bypass it entirely on the very first allocation. Rejected as
  inconsistent: a limit meant to bound every block in the chain didn't bound the first one.

**Why.** No phase of the pipeline currently has a principled number to offer, so a parameter that
exists "for later" is an unused knob and a place for the `BLOCK_MAX_CAP` bypass to keep hiding.
Removing it at the type level is simpler than validating an input nothing can supply correctly yet.

**Consequences.**
- `arena_create(size_t capacity)` → `arena_create(void)`, changing every call site, including
  `tests/test_arena.c`'s `arena_create(request_cap)`.
- `BLOCK_MAX_CAP` moves out of the unconditional part of `arena.h` — nothing in the public contract
  takes it as input or returns it, so per §3.6's reasoning it belongs behind `FUNC_TEST_SUITE`
  alongside the existing test-only accessors, not in the ordinary header.
- A new constant for the fixed starting size, named consistently with `BLOCK_MAX_CAP` per §2.4's
  `_cap` suffix — `BLOCK_INITIAL_CAP`.

**Revisit if.** A later phase gains a genuine sizing signal for its own arena usage — e.g. a symbol
table sized off scope count. That would argue for a hint parameter on *that* phase's arena use, not a
return to caller-supplied capacity for the AST arena.

**Reference.** STYLE.md §9.2 (growth policy this formalizes); D-003 (arena allocator decision this
refines).

---

### D-025 — `CHECK` stays a macro until the lexer tests land

**Status:** Deferred · **Session:** ## · **Spec:** n/a (test suite) — STYLE.md §8.4

**Deferred.** `CHECK` in `tests/test_arena.c` remains a function-like macro. It does not currently do
any of the five jobs STYLE.md §8.4 lists, so §8.4 as written says it should have been a function.
The exception is deliberate and time-boxed: the question is reopened when the lexer tests give
`CHECK` a second consumer.

**Rejected.**

- *Convert it to a function now.* Correct under §8.4 as the rule stands, and cheap: the counter is
  taken by name and mutated, which a `struct TestCounter *` parameter does identically, and the
  printf-style arguments would go through `vfprintf` exactly as `fatal` already does. Rejected as
  premature — with a single consumer there is no evidence about what the interface wants, and the
  conversion costs the same whenever it happens.
- *Keep it as a macro and add `#cond` to justify it.* Would settle the question permanently in the
  macro's favour and would genuinely improve failure output, since a red test would print the source
  text of the condition alongside its message. Rejected because it inverts §8.4's test: the rule is
  *name the job the macro does*, not *find a job for the macro already written*. If the failure
  output wants the condition text, that should be decided on its own merits and the macro then
  justified by it — not the reverse.
- *Leave the macro uncommented.* The §14 checklist now requires every macro to name its job, and
  silence would read as an oversight a year from now rather than as a deferral with a trigger.

**Why.** §8.4's discriminator is whether the macro does work that has no non-macro spelling. `CHECK`
currently does not, which makes converting it the default answer. But the test suite has exactly one
consumer, and one call site is not enough evidence about what an interface wants — the shape that
looks obvious with one caller is routinely wrong with two. The lexer tests are the second consumer
and arrive soon enough that waiting costs a comment rather than a milestone. Deferring with a named
trigger is cheaper than converting now and converting back.

**Consequences.**

- `CHECK` carries a §8.4 comment stating that it does not yet name a job, written as
  `// TODO(D-025): ...` per §10.4 so the deferral is traceable rather than looking like a lapse.
- A documented exception to §8.4 now exists. It is an exception, not an amendment — §8.4 is
  unchanged and no other macro inherits this latitude.
- The question at the trigger is narrow and already framed: **does the failure output want the
  condition's source text?** If yes, `CHECK` is a macro permanently and its comment names
  stringification. If no, it becomes an ordinary function taking `struct TestCounter *`.
- This lands in the same conversation as STYLE.md §13's deferred testing conventions — corpus
  layout, `.func` / `.expected` naming, driver contract — which have the same trigger.

**Revisit when.** The lexer tests land and `CHECK` has a second consumer.

**Reference.** D-022, which established the name-the-job test this entry is a temporary exception to.

---

### D-026 — `arena_reset` deferred past milestone 2

**Status:** Deferred · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

**Deferred.** The arena has no reset operation. Nothing in milestone 1 reclaims arena memory early:
the AST is allocated during parsing and read by the type checker, the code generator, and the
differential interpreter, so no phase boundary exists at which any of it becomes dead. The
declaration currently in `arena.h` is removed rather than kept as a no-op stub.

**The question.** Should the arena be able to return to an earlier point — releasing everything
allocated since — without being destroyed and recreated? The general technique is mark/release: save
the current block and cursor as a value, restore them later, and either free or retain the blocks
chained since. Resetting to the arena's base is the degenerate case where the mark is the beginning.

**Rejected.**

- *Ship it as a no-op returning `nullptr`.* Its current form. Genuinely tempting because the API then
  looks complete and the signature is settled early. Rejected because a public function that accepts
  a call and silently does nothing is worse than an absent one: a caller who believes memory was
  reclaimed gets no error, no diagnostic, and no crash — just an arena that keeps growing. An
  absent function is a compile error, which is the correct outcome for calling something that does
  not exist yet.
- *Implement reset now, since it is only a few lines.* True for the reset-to-base case: restore the
  cursor to the first block's buffer, and free or retain the rest of the chain. Rejected because
  neither branch of that choice can be made without a caller. Freeing the chain is right if resets
  are rare; retaining it for reuse is right if they are frequent and the same sizes recur — and
  nothing currently generates either pattern to decide from.
- *Implement full mark/release rather than reset.* The more general and more useful operation, and
  the one the eventual callers probably want. Rejected on the same ground and more strongly: it adds
  a lifetime rule the plain arena had abolished, where a pointer's validity depends on a scope
  invisible at the use site — and STYLE.md §9.2 already records that ASan cannot see arena bugs,
  since nothing is freed. Adopting that hazard before anything needs it is the wrong order.

**Why.** The arena's bargain is allocate-never-free-teardown-once, and every milestone 1 allocation
lives to teardown. A reclaim operation with no caller cannot be designed, only guessed at — the two
open sub-questions (free the chain or retain it; reset-to-base or a general mark) both have answers
that depend entirely on the access pattern of the code that will call it. Waiting costs nothing,
because adding the operation later changes no existing signature and invalidates no existing
pointer.

**Consequences.**

- `arena_reset` is removed from `arena.h` and `arena.c`. There is no stub.
- `PROJECT.md`'s *Deliberately incomplete* table carries the absence, so review does not report it
  as missing.
- The arena's public surface for milestone 1 is exactly `arena_create`, `arena_alloc`,
  `arena_destroy`, plus the `FUNC_TEST_SUITE` accessors.
- When this is reopened, mark/release should be evaluated alongside plain reset rather than after
  it. Reset-to-base is a special case of mark/release, so implementing reset first and generalising
  later means writing the block-disposal policy twice.

**Revisit when.** A phase acquires arena memory that provably dies before teardown. The two expected
triggers, neither in milestone 2: **multi-file compilation**, where each file's AST dies once that
file's output is written, making per-file reset the natural unit; and **code generation**, if it
accumulates working structures per function that are dead once that function is emitted. Neither is
speculative-but-vague — each has an identifiable point at which the memory is known dead, which is
exactly the evidence this entry is waiting for.

**Reference.** D-003 (the arena decision this refines); STYLE.md §9.2 (allocate, never free, one
teardown at exit). Ryan Fleury, *Untangling Lifetimes: The Arena Allocator*, for the mark/release
form and the scratch-arena pattern it enables.

---

### D-027 — Block header and buffer are separate allocations

**Status:** Decided · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

**Decided.** Each block costs two allocations: one for `struct Block_` and one for the buffer it
describes, with the block holding a `buffer` pointer. The arena therefore performs `1 + 2N`
allocations for `N` blocks — one for the header, two per block.

**Rejected.**

- *Flexible array member — one allocation per block, with the buffer trailing the header.* The
  better design on every count that can be counted: `1 + N` allocations, no stored `buffer` pointer,
  header and data contiguous so reading `available` and writing at the cursor touch one cache line
  rather than two, and no partial-failure state where the header succeeded and the buffer did not.
  Rejected for iteration 1 on legibility, not on merit. Keeping the metadata in a separate heap
  object means an overrun of the arena's allocatable memory corrupts a buffer rather than the block
  structure describing it, which is worth something while the allocator is being written for the
  first time. The FAM form also needs `alignas(max_align_t)` on the trailing array — otherwise the
  data begins at `sizeof(struct Block_)` from a `malloc`'d address, which is 8-aligned but not
  16-aligned — and that subtlety is one more thing to hold at once.
- *A single allocation sized `sizeof(header) + cap` with the buffer pointer computed by hand.* The
  FAM without the language feature. Rejected outright: it has the FAM's alignment subtlety plus
  manual pointer arithmetic the compiler would otherwise do, and C23 has the feature.

**Why.** The extra allocation is per *block*, not per node — with a block sized for a few thousand
nodes, a realistic milestone 1 program performs three `malloc`s in total. The cost is invisible
against the work of transpiling, and the choice is reversible for free: block layout is private to
`arena.c`, so `arena_create` / `arena_alloc` / `arena_destroy` are untouched by a later change and
no call site knows. That asymmetry is the whole argument — a wrong answer here costs one function,
where a wrong answer on the handle-versus-singleton question would have cost every caller.

**Consequences.**

- `1 + 2N` allocations and frees. `arena_destroy` frees the buffer and then the block, per link.
- 8 bytes per block for the stored `buffer` pointer. Per block, so negligible.
- The partial-failure state the two-allocation form creates costs nothing, because the
  allocate-or-die policy exits rather than unwinding — there is no cleanup path to write. The error
  decision paid for the layout decision.
- Block base alignment comes from `malloc`, which guarantees `alignof(max_align_t)`. The FAM form
  would have had to establish that itself.

**Revisit when.** The milestone 2 arena revision, where this is expected to change together with
D-028 — the FAM and the offset cursor are natural partners, since a buffer at a known offset from
the header makes `size_t` bookkeeping the obvious representation.

**Reference.** D-003 (the arena decision this refines); C23's flexible array member rules.

---

### D-028 — Pointer cursor with a `size_t` companion, not an offset

**Status:** Decided · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

**Decided.** The arena tracks its position as an `unsigned char *cursor` into the current block,
paired with a `size_t available`. Every decision — fit tests, padding — is arithmetic on
`available`; the pointer only ever moves by an amount already validated. `move_cursor` is the sole
mutator of both.

**Rejected.**

- *A pure `size_t` offset from the block's base, with no cursor pointer.* Safer by construction:
  every value is bounded by `cap`, so overflow is unreachable rather than merely avoided; no
  `uintptr_t` cast is needed anywhere; and no pointer exists until the final line, which removes the
  possibility of forming a pointer past one-past-the-end — itself undefined behaviour in C, whether
  or not it is dereferenced. Rejected because the pointer form is the one that could be reasoned
  about confidently at this point in the project. A representation whose maintainer can picture it
  is worth more in iteration 1 than one that is safer on paper and opaque in the head.
- *Pointer plus an `end` pointer, computing `end - cursor` at each test.* One fewer field and no
  duplicated state. Rejected because the subtraction is the fit test anyway, and naming the
  remaining span makes the division of labour explicit: the pointer answers *where*, the `size_t`
  answers *how much*.
- *All three — `cursor`, `end` and `available`.* The original sketch. Rejected because `end` and
  `available` are derived from each other, and duplicated state that must agree is what drifts.

**Why.** The hybrid keeps the offset form's arithmetic safety while keeping the pointer's mental
model. Every comparison is unsigned and subtractive — `size > available - padding`, never
`used + size > cap` — so nothing can wrap. The single cast to `uintptr_t` in `compute_padding` is a
*read* of the address to obtain a number, not arithmetic producing a pointer, so the
pointer-to-integer-to-pointer round trip that STYLE.md §9.2 warns about never happens.

**Consequences.**

- Fit tests must be written subtractively, and in an order where the first test licenses the second:
  `padding > available || size > available - padding`. The short-circuit is load-bearing, not
  stylistic — reversing the operands lets the subtraction underflow before the guard runs.
- `cursor` and `available` are two views of one fact and nothing enforces their agreement. That is
  the cost of the hybrid, and the reason `move_cursor` is the only function permitted to change
  either.
- Padding is computed, never rounded up (STYLE.md §9.2). `compute_padding` is a pure query taking
  `const struct Arena *`; the separation of the computation from the move is what makes the
  alignment invariant provable rather than argued, after an earlier version that both computed and
  moved produced two defects in a row.
- `compute_padding` depends on `align` being a power of two, which is checked on entry to
  `allocate`, and on `align <= BLOCK_MAX_ALIGNMENT`, which bounds `align - 1` for every downstream
  subtraction.

**Revisit when.** The milestone 2 arena revision, alongside D-027. With a flexible array member the
buffer sits at a fixed offset from the block header, at which point the offset representation is
both safer and no less legible — which is the condition that decided this entry.

**Reference.** STYLE.md §9.2 (compute the padding, do not round the address up); CERT C INT30-C on
unsigned wraparound.

---

### D-029 — Zero-size allocation requests abort

**Status:** Decided · **Session:** ## · **Spec:** n/a (implementation)

**Decided.** `arena_alloc(arena, 0)` is a transpiler bug. It reports through `FATAL_PATH_ABORT`
rather than returning. The precondition — `size` must be greater than zero — is documented in
`arena.h`, so it is part of the API contract rather than an implementation quirk.

**Rejected.**

- *Permissive: return the current cursor.* What the code did before this entry, and genuinely
  defensible — the pointer returned is valid, aligned and non-null, which avoids `malloc(0)`'s real
  problem of possibly returning `NULL` and being misread as failure. Rejected because two zero-size
  requests return the *same* address. Two callers each believe they own a distinct object and
  silently share storage, with no crash and nothing for AddressSanitizer to see, since arena memory
  is never freed (STYLE.md §9.2). The failure mode is not the call itself but the next one.
- *Return `nullptr` for a zero-size request*, mirroring what `malloc` is permitted to do. Rejected
  because `arena_alloc`'s contract is that it never returns null and callers therefore do not check
  (STYLE.md §9.6). Adding a single null-returning case reintroduces a check at every call site, to
  serve a condition that is a bug in the caller anyway.
- *Treat it as a diagnostic rather than an assertion.* Rejected on STYLE.md §11's split: a
  diagnostic means the *input program* is wrong. No funC source can cause a zero-size arena request;
  only a defect in the transpiler can.

**Why.** Nothing in milestone 1 has a legitimate reason to request zero bytes. Every way the
request can arise is a symptom of something else — a node count that came out zero, a length that
underflowed, a `count * sizeof(...)` where `count` was empty. Aborting turns all of those into a
stack trace at the point of the mistake instead of a shared pointer discovered three phases later.
Strictness is also cheap here in a way it would not be in a library: every caller is internal and
known.

**Consequences.**

- `arena.h` carries the precondition; a caller does not have to read `arena.c` to learn it.
- The abort path is currently unverified. The in-process unit suite cannot test a path that ends the
  process, and a process-per-case driver does not exist yet — recorded in `PROJECT.md`'s
  *Deliberately incomplete* table rather than left implicit.
- This is the first `FATAL_PATH_ABORT` reachable from a caller's arguments rather than from an
  internal invariant, which makes the missing death-test harness concrete rather than theoretical.

**Revisit if.** A caller appears with a legitimate zero-size request — a node type with a genuinely
empty child array, where allocating zero elements is meaningful rather than mistaken. At that point
permissive-and-unique becomes the better contract, and the aliasing problem has to be solved rather
than avoided.

**Reference.** STYLE.md §11 (assertions versus diagnostics); §9.6 (allocation failure is not
propagated).

---

### D-030 — Short-lived local branches, merged with `--no-ff`

**Status:** Superseded by D-041 · **Session:** ## · **Spec:** n/a (process) — detailed in COMMITS.md

**Decided.** Each stage of a milestone is developed on its own short-lived, local-only branch named
`m<N>/<stage>`, created from an up-to-date `main`. Before merging, the branch is rewritten with
`git rebase -i --exec "make check" main` into a few logical commits, each of which builds and
passes. It is then reviewed and merged with `git merge --no-ff`. The merge commit carries a dense
summary of the whole stage under the subject `<branch-name>: <subject>`. The branch is deleted after
merging. Existing history on `main` from before this entry is left as it is.

**Rejected.**

- *A long-lived `dev` or `milestone-N` branch, squash-merged into `main` at each stage.* The original
  proposal, and it delivers the goal of `main` reading as one summarised entry per stage. Rejected
  because a squash commit has no parent link to the commits it flattens. The merge base between the
  two branches never advances, so every later squash re-proposes all the earlier work, and conflicts
  grow with each stage. The workaround — hard-resetting the long-lived branch to `main` after every
  merge — works until the day it is forgotten.
- *Short-lived branches, squash-merged.* Avoids the merge-base problem and gives one commit per
  stage. Rejected because it contradicts COMMITS.md Rule 3: a stage collapses into one large commit,
  so `git bisect` can only report "somewhere in this stage." It also forces `git branch -d` to refuse
  and `-D` to be used, which removes the check that a branch really was merged.
- *Rebase-and-merge — a linear run of logical commits, no merge commit.* chibicc's shape (316 linear
  commits, no merges) and the best for bisect. Rejected because the per-stage summary disappears;
  tags would have to stand in for it. Also, chibicc reached that shape by rewriting its published
  history wholesale, which Rule 4 forbids here.
- *Pushing feature branches, or working through pull requests.* Gives an off-machine backup and a
  review page. Rejected for a solo project: a pushed branch raises the question of whether it may
  still be rewritten, and the `rebase -i` step depends on rewriting freely. Keeping branches local
  makes Rule 4 unambiguous.
- *Checking only the branch tip before merging.* Rejected because `rebase -i` creates intermediate
  commits that never existed while working. A reorder can leave one commit calling something that
  only arrives in the next: the tip passes, that commit does not build, and a later bisect stops on
  a false failure.

**Why.** Of the three merge styles, this is the only one that meets both goals at once. The merge
commit holds the summary, so `git log --first-parent` reads as one line per stage. The logical commits
underneath keep bisect precise and keep Rule 3 intact. Short-lived branches from a fresh `main`
guarantee the merge base is the previous stage's merge, so earlier work is never re-proposed. After a
`--no-ff` merge the branch tip is reachable from `main`, which is what lets `git branch -d` act as a
genuine "was this merged?" check.

**Consequences.**

- The merge gate is fixed and ordered: `rebase -i --exec "make check"`, then review of
  `git diff main...<branch>` against STYLE.md §14, then goal complete, then records updated. Review
  follows the rebase because the rebase can change code.
- A `make check` target is required: build, run the tests, and verify formatting without rewriting
  any file. Until `make test` runs the `.func`/`.exec` pairs, `check` runs the unit-test binary
  directly. A separate rewriting format target stays for manual use.
- Merge commit subjects do not fit `<type>(<scope>)`. COMMITS.md defines their format, and the
  deferred `commit-msg` hook needs a second pattern or it rejects every merge.
- Git's default merge message must be replaced on every merge.
- `main` is updated with `git pull --ff-only`. A rebasing pull would flatten an unpushed merge commit.
- Unmerged work exists on one machine only. Stages are kept small partly to bound that risk.
- Branch names are fixed at creation, because each name appears verbatim in `main`'s history.

**Revisit if.** The project gains a second contributor, or needs CI. Either one makes pushed branches
and pull requests worth their cost, and reopens whether feature branches may be rewritten after
pushing.

**Reference.** chibicc's history (rui314/chibicc: linear `main`, original history on
`historical/old`); `git log --first-parent`; `git rebase --exec`; `krama-notes-09-git-make-workflow`.

---

### D-031 — Commit scope is optional; issue numbers go in trailers only

**Status:** Decided · **Session:** ## · **Spec:** n/a (process) — detailed in COMMITS.md

**Decided.** A commit subject must have a type. A scope is included when the change sits within a
pipeline phase, and is drawn only from COMMITS.md's scope table. It is omitted when the type already
says where. Issue numbers never appear in the subject: `Refs: #N` marks a commit as part of the work
on an issue, and `Closes: #N` goes on the logical commit that finishes it.

**Rejected.**

- *Scope mandatory, as COMMITS.md previously stated.* Uniform and trivially checkable by a hook.
  Rejected because it produces `build(build): ...` and `test(test): ...`, which repeat the type and
  add nothing. COMMITS.md's own `build:` example already broke the rule, which is evidence the rule
  was wrong rather than the example.
- *Issue number as the scope — `fix(#2)`.* The style used in commits before this entry, and GitHub
  links it to the issue. Rejected because it gives scope two meanings and drops the phase, so the
  subject no longer says what was fixed. `git log --grep="(lex"` misses these commits.
- *Open scope vocabulary — any meaningful word, such as `feat(token)`.* More expressive. Rejected
  because search depends on consistent spelling; `token` and `lex` would split one phase's history
  in two. A new word needs a new table row.

**Why.** GitHub recognises issue references anywhere in the message, including trailers with a colon
(`Closes: #10`), so moving them to the end loses nothing. Keeping the subject to type and phase keeps
it short and searchable, and trailers already hold the decision references.

**Consequences.**

- COMMITS.md: the scope table loses its `build` row; the subject rules say type is mandatory and
  scope conditional; the trailer section distinguishes `Refs: #N` from `Closes: #N`.
- Earlier `fix(#N)` commits stay as they are (Rule 4). They remain linked on GitHub but are not
  found by phase searches.
- The deferred `commit-msg` hook's scope group becomes optional.

**Revisit if.** Phase searches turn out not to be used in practice, or a scope-less commit type
proves ambiguous often enough that a mandatory scope would have prevented real confusion.

**Reference.** GitHub Docs, "Linking a pull request to an issue" (closing keywords in commit
messages, optional colon).

---

### D-032 — The language is named Krama; `.krm`, `kramac`

**Status:** Decided · **Session:** ## · **Spec:** title and throughout

**Decided.** The project is renamed from funC to **Krama** (Sanskrit क्रम — sequence, order, one
step following another). Source files take **`.krm`**; the binary is **`kramac`**. In prose the name
is capitalized, **Krama**; in code, paths, prefixes and the extension it is lowercase, **krama**.
Macros and include guards take `KRAMA_` (`KRAMA_ARENA_H`, `KRAMA_TEST_SUITE`); the emitted runtime
takes `krama_` (`krama_trap`, `krama_div_i32`), and the deferred linked-runtime option is
`krama_rt.c`. Test fixtures consolidate under `tests/krama_src/` as **`.krm` / `.expected`** pairs.
The GitHub repository is renamed to match.

**Supersedes.** The `.func` / `.exec` pairing named in **D-025** and **D-030**; both now read
`.krm` / `.expected`. The `FUNC_TEST_SUITE` define named in **D-024** and **D-026**, and the
`FUNC_<MODULE>_H` guard form, which now read `KRAMA_TEST_SUITE` and `KRAMA_<MODULE>_H`. STYLE.md
§2.2 is rewritten: its premise — that a language name keeps its own capitalization inside
`snake_case` — existed to explain the capital C in `funC` and has no work left to do.

**Rejected.**

- *Keeping funC.* It was a weak play on "fun C", it depends on the capital C to read correctly, and
  `func_` reads as an abbreviation of *function* in a C codebase, which is exactly the wrong signal
  in a transpiler whose source is full of functions.
- *`mouse` / `.mse`.* Personal and affectionate. Rejected: Peter Grogono's Mouse (1979, BYTE, with a
  1983 book and a retro following) owns the search results permanently.
- *`bug`.* A pun on debugging. Rejected: `.bug` is OpenBUGS's extension for saved execution images.
- *`koa`, `tav`, `naja`.* Rejected on collisions — Koa.js is a major Node framework;
  `jkingstonc/tav` is an existing C/Go/Jai-inspired language, the same category as this one; `naja`
  is an AJAX library for Nette. `naja` also carried no connection to the project beyond sounding
  well.
- *`anu`.* Sanskrit अणु, "atom" — the smallest unit that still works, which fits a deliberately
  minimal language. Rejected for a domestic reason: it is also a girl's name, as are `rita`,
  `nitya`, `lipi`, `vidhi` and `sadhana`, which removed most of the same family.
- *`sutra`.* The closest miss. It names the genre of maximally terse rule-texts meant to be expanded
  by a teacher, which is what the spec and the planned K&R-style book already are. Rejected for the
  Kama Sutra association, which would have to be fielded indefinitely.
- *`kerf`, the runner-up.* The slot a saw blade leaves. It carries the strongest story — a kerf has
  width, and cutting as though it does not is the classic beginner's error, which is precisely this
  language's position on signed overflow and `INT32_MIN / -1`. Rejected only because `krama`
  describes both the artifact and the method of building it, and is the more personal choice.
- *`.str` as the extension, punning on Sutra.* Rejected on the same grounds funC was: in a C
  codebase `str` means string to every reader, and a fixture sitting beside string-handling code
  would misread every time. Also taken by game string tables and PlayStation video files.
- *`.su`.* Taken: GCC writes `.su` files under `-fstack-usage` — the exact tooling this project
  lives in.
- *`KRM_` as the code prefix.* Shorter, and it matches the extension. Rejected: two spellings of one
  name means every reader has to learn which is which. The three-letter form earns its keep only
  where length is the point, which is the extension alone.
- *Rewriting history so the project appears to have always been Krama.* This is what chibicc did,
  keeping its original history on `historical/old`. Rejected under COMMITS.md Rule 4 — the history
  is pushed — and because the rename is itself part of the record.

**Why.** *Krama* is what a compiler is — lex, parse, check, emit, in order — and what building one
by hand has been. It is short, types easily, has no religious or comic baggage, and its search
results are effectively unclaimed. `kramac` follows `gcc`, `rustc` and `javac`, where the trailing
`c` denotes *compiler*, not the C language; transpiling to C does not change what the program is.

**Consequences.**

- Live documents carry the new name: the spec, STYLE.md, COMMITS.md, PROJECT.md's Current section,
  README.md, CLAUDE.md, and the note *titles*.
- **Decided entries and note prose keep saying funC.** They record a project that carried that name
  at the time, and editing them would claim the name existed earlier than it did — the same
  reasoning as "never edit a decided entry in place". **Pointers are the exception**: a reference to
  a *file* (`funC-spec-v1.md`, `funC-notes-09-…`) was updated wherever it appeared, frozen entries
  included, because a stale pointer is a dead link rather than a historical fact.
- Sixteen GitHub issue URLs in PROJECT.md were updated. GitHub redirects a renamed repository, but
  the redirect is dropped if a repository with the old name is ever created under the same account.
- `src/main.c` holds an absolute path containing the old directory name. It breaks if the working
  copy is moved, and is due to be replaced when the arena is initialized there.
- **CLAUDE.md is gitignored.** It carries the name and was updated by hand; nothing in the
  repository verifies it, and a fresh clone does not receive it.
- The `/note-it` convention and the note-numbering instruction live outside the repository and were
  updated separately.
- Two fixture directories (`tests/fc-src/`, `tests/funC_src/`) and two extensions (`.fc`, `.func`)
  existed before this entry; both collapse into one directory and one extension.

**Revisit if.** A collision emerges that search did not surface — another language named Krama, or
`.krm` claimed by tooling in this space. Renaming again costs roughly what this cost, and that cost
grows with every document.

**Reference.** Grogono's Mouse (BYTE, July 1979); Koa.js; `jkingstonc/tav`; OpenBUGS `.bug`; GCC
`-fstack-usage`; `krama-notes-09-git-make-workflow`.

---

### D-033 — Diagnostic sink is settled inside the lexer stage, not before it

**Status:** Decided · **Session:** 11 · **Spec:** n/a (process) — amends STYLE.md §13

**Decided.** The two STYLE.md §13 rows covering error-handling mechanics (propagation, return
conventions, diagnostic sink shape) and the assertion mechanism move their trigger from *"Before the
lexer"* to *"During the lexer stage, before it merges."* The gate is unchanged — no lexer stage
merges without both settled — but the work may start before they are.

**Rejected.**

- *Keeping "Before the lexer."* Its merit is that spec §2.1 really does have the scanner emitting
  diagnostics, so the lexer cannot be finished without a sink. Rejected because the trigger was a
  guess at when the need would arrive, and the need arrives *inside* the stage: the first lexical
  error is the first concrete thing a sink has to report. Designing against it beats designing
  against an imagined version of it.
- *Dropping the trigger and settling the sink whenever it becomes inconvenient.* Rejected because it
  removes the gate. The rows exist so the sink is designed once, deliberately, rather than accreted
  from whatever the first `fprintf` happened to do.

**Why.** §13's own premise: each item is settled *"when the work reaches it, not before — a
convention invented ahead of its first real use tends to be wrong in a way nobody notices until it
is load-bearing."* The AST-first ordering put the sink before any error existed to report. Moving
the trigger applies the premise the section already states, and costs nothing, because the merge
gate still holds.

**Consequences.**

- The lexer stage may begin with no sink designed. What it may not do is merge.
- A crude first report is expected and acceptable, provided it is emitted from **one place**, so
  the sink later replaces a single call site rather than scattered writes.
- D-034 is the first piece of the sink settled under this trigger.
- The assertion mechanism row moves with it, since the two are halves of one question: how this
  program reports that something is wrong.
- STYLE.md version bumped for the amendment.

**Revisit if.** The lexer stage grows large enough that "before it merges" stops being a meaningful
bound — i.e. a stage's worth of error-reporting code accumulates before the shape is settled. The
answer then is a smaller stage, not a later trigger.

**Reference.** `krama-notes-11-lexer-design` §9; STYLE.md §13 preamble.

---

### D-034 — Stop at the first lexical error

**Status:** Decided · **Session:** 11 · **Spec:** n/a — implementation behaviour, spec §3 is silent

**Decided.** On encountering a lexical error the lexer reports it and stops; it does not scan on
looking for further errors. The report is emitted from a single place and the process exits
non-zero.

**Rejected.**

- *Record the error and keep scanning.* The stronger option on user experience: a file with three
  stray bytes takes one compile to diagnose instead of three, and the lexer is the cheapest phase in
  which to continue — skipping the offending byte needs no recovery heuristic, unlike the parser.
  Rejected **for now** as premature: it makes the sink a collecting data structure before anything
  has been collected, and nothing yet demands more than one error at a time.
- *Stopping permanently.* Rejected — the multi-error case is a real need, just not this branch's.
  Hence the trigger below rather than a "permanent" marking.

**Why.** The simplest mechanism that proves the behaviour, extended once the behaviour is proven.
The switch is cheap because the report has one call site: it changes what that call site does, not
how the lexer is structured.

**Consequences.**

- The sink at this stage is a function that prints and exits, not a structure that collects.
- A kind for a byte matching no rule barely earns its place under this decision — with the scan
  stopping, no later phase ever consumes such a token; at most it carries the span and slice to the
  report. Under the reverse decision it is what keeps the token stream intact past the bad byte.
- **Invalid fixtures are written with exactly one lexical error each.** Their `.expected` output is
  then identical under both behaviours and survives the switch untouched.
- The token-buffer bound (every token covers at least one byte; EOF is the only zero-width token)
  must survive whatever the sink becomes. A zero-width error token would be a second exception and
  needs a second slot.

**Revisit if.** A fixture needs two or more lexical errors reported from one run. The trigger
announces itself: that fixture fails under stop-at-first, so the corpus reports the moment the
decision expires. The step from one error to many is the hard one; from two to three is free
(zero-one-infinity).

**Reference.** `krama-notes-11-lexer-design` §5; zero-one-infinity rule.

---

### D-035 — Exit codes are a small owned enum, not `errno` or `sysexits.h`

**Status:** Decided · **Session:** 13 · **Spec:** n/a — binary contract, observable by spec §11.1
trap tests

**Decided.** `kramac` exits with a value drawn from a small enum the project owns, declared in a
header whose comment states that it is **the binary's public contract**, not an internal detail.
Success is `0`. **The value `1` is left unused.** The remaining classes are numbered from `2`
upward. Names are prefixed `KRM_` to stay clear of `<stdlib.h>`'s `EXIT_SUCCESS` / `EXIT_FAILURE`.
Classes begin at success, usage error and input error; a compile-error class is added when there is
something to reject. The specific names, numeric values beyond the `0`-then-from-`2` rule, and the
header's filename are implementation detail and are not fixed here.

**Rejected.**

- *`errno` values as exit statuses.* Attractive because the classification already exists and
  `ENOENT` says exactly what happened. Rejected on three counts: an exit status is 8 bits, and
  values at or above 128 collide with the shell's "killed by signal N" convention; the `errno`
  *symbols* are standard but the *integers* are not, so a fixture asserting `2` for a missing path
  asserts a Linux detail; and it is the wrong granularity — one code per libc failure, where what is
  wanted is a handful of stable classes.
- *BSD `sysexits.h` (`EX_USAGE` 64, `EX_NOINPUT` 66, `EX_DATAERR` 65).* Genuine prior art with
  agreed meanings. Rejected because it is not POSIX, most compilers ignore it (`gcc` returns 1 for
  everything), and it is fifteen categories for a program that needs three. A list written one entry
  at a time is one that can be held in the head without re-reading a header.
- *Asserting only "non-zero" in fixtures.* Rejected because the fixture should record *what* was
  being checked; a usage error and an unreadable file are different claims.

**Why.** Three properties were needed at once: stable enough for fixtures to assert, small enough to
remember, and distinguishable from the ways the process can fail for reasons that are not the
program's own verdict.

**Consequences.**

- **`1` is reserved by the sanitizers.** A sanitized build exits `1` when ASan or UBSan fires
  (notes-09 §9.1, `-fno-sanitize-recover=undefined`). If `1` also meant "rejected the input as
  designed", the harness could not distinguish a correct rejection from a sanitizer catch, and the
  sanitized pass would silently stop being a check.
- **Values are append-only once a fixture asserts one.** Adding a class is free; renumbering an
  existing one silently breaks every case that checks it.
- The enum is **not** iterated over or used as an index; nothing depends on the values being
  contiguous, which is what makes leaving `1` out harmless and leaves room for a different scheme
  later.
- The numbers are duplicated outside the header, in the test driver's mapping from symbolic name to
  value, because a driver cannot include a C header. D-036 keeps that duplication to one place by
  having manifests name classes symbolically.

**Revisit if.** The classes stop being disjoint — for example, if a future need calls for composing
them as bit flags, or for a class that is both a usage and an input problem. Nothing in this entry
prevents that: only `0` for success and "start from `2`" are fixed.

**Reference.** `krama-notes-13-argv-exit-codes` §7; `krama-notes-09-git-make-workflow` §9.1;
`sysexits.h` (BSD).

---

### D-036 — Test corpus is one manifest per stage, invocation explicit

**Status:** Decided · **Session:** 14 · **Spec:** §11.1

**Decided.** Test cases are declared in a TOML manifest, **one per stage**, living in that stage's
directory under `tests/`. Each case states its own invocation explicitly; nothing is inferred from a
directory or file name. Expected outputs that are multi-line — token dumps and the like — stay as
sibling files on disk, named by the manifest. Manifests hold **inputs only**: no actual output, no
pass/fail. Expected exit statuses are written as **symbolic class names** (D-035), not numbers. The
driver validates cases: required keys present, unknown keys rejected. Exact key names, file names
and any defaults or group table are implementation detail, settled when the driver is written.

**Rejected.**

- *A CSV table with `Step, Desc, Expected, Actual, Pass/Fail`.* The original sketch. Rejected on two
  grounds: `Actual` and `Pass/Fail` are results, and a committed file the driver rewrites dirties
  the working tree on every run; and `Step` implies an ordering the cases do not have, with
  numbered identity that rots as cases are inserted or deleted. Real CSV also brings quoting rules
  no shell can parse.
- *Pairs on disk with the invocation inferred from the directory* (Sandler's `valid/`,
  `invalid_lex/`). Real merit: adding a case is adding files, so there is no central file to edit
  and no merge conflict, and fifty content cases cost fifty rows of near-identical boilerplate under
  a manifest. Rejected because renaming a directory would then change what the tests *do*, and
  because it has nowhere to put a case with no input file — which is exactly the argument-handling
  cases that prompted this.
- *Tab-separated manifest.* Kept as the fallback and rejected only on ergonomics: `args` as one
  field is word-split, so no fixture path may contain a space. TOML gives arrays of strings.
- *Expected dumps inline in the manifest as multi-line strings.* Rejected: a wrong token becomes a
  diff in the manifest rather than a one-line diff in a small file, the manifest grows to thousands
  of lines, and it contradicts spec §11.1's `.krm` / `.expected` pairing.
- *One manifest for the whole suite.* Rejected because a targeted run would load everything, and
  because a per-stage file is discovered by walking `tests/` — adding a stage is adding a directory,
  with no central registry to update.

**Why.** Two kinds of case have to coexist: cases defined by their invocation, where every row
genuinely differs, and content cases, where rows are boilerplate. A manifest is the only shape that
holds the first kind at all. Making the invocation explicit — rather than inferred — is what keeps a
rename from changing behaviour, and keeps the coupling between a folder name and an option name from
existing in the first place.

**Consequences.**

- A full run is a **sorted** walk of `tests/`; `os.walk` order is not guaranteed across filesystems,
  and unsorted output makes diffs jump around between runs.
- Paths inside a manifest resolve **relative to the manifest**, so moving or renaming a stage
  directory is a rename with no edits inside.
- Failures report as `stage/case`; names need only be unique within their manifest.
- The driver must reject unknown keys, or a typo (`stdderr`) silently makes a case assert nothing —
  the failure mode a fixed-column format made obvious for free.
- The driver takes optional filters (a stage, a case name) for development runs. **A filter never
  changes the verdict**, the report states what was selected, and a filter matching nothing is an
  error, not a vacuous pass.
- Spec §11.1's `.krm` / `.expected` pairs survive as the content-case shape; the manifest names
  them rather than replacing them.

**Revisit if.** Content cases come to dominate the corpus and the boilerplate argument for
convention-based discovery outweighs the explicitness gained here — at which point the manifest
could gain a group or defaults table rather than inference, which is still explicit.

**Reference.** `krama-notes-14-corpus-layout`; `krama-notes-12-test-harness` (Sandler's suite);
spec §11.1.

---

### D-037 — Test driver is Python, standard library only

**Status:** Decided · **Session:** 14 · **Spec:** §11.1 (amended by this entry)

**Decided.** The test driver is written in Python, invoked explicitly as `python3`, using **only the
standard library** — no third-party packages, no `pip install`. The floor is **Python 3.11**
(`tomllib`, needed by D-036). Spec §11.1's "a shell driver" is amended accordingly, and its "zero
dependencies" is restated as *standard library only*. **Building `kramac` never requires Python:**
the interpreter is a test-side requirement only, and the version check lives in the driver or the
`test` target, never in the default build path.

**Rejected.**

- *A shell driver, as spec §11.1 originally required.* Its merit is real and was the reason for the
  original wording: no interpreter, no version floor, nothing to install anywhere the toolchain
  already runs. Rejected on maintainability for this author — a driver that cannot be comfortably
  read or extended is worse than a dependency, and the driver is about to become a development tool
  rather than only a gate.
- *Python without a version floor* (hand-rolling a TOML subset, or using JSON, to stay 3.8-compatible).
  Rejected: hand-rolled parsers of real formats are a source of silent misreads, and JSON has no
  comments and no trailing-comma tolerance.
- *Treating the interpreter as a "dependency" in the sense §11.1 forbade.* Rejected on reading the
  intent: what that clause protects against is a package-manager step between checkout and testing,
  not the presence of an interpreter that ships with every current distribution.

**Why.** The constraint worth keeping is *nothing to install*; the constraint not worth keeping is
*shell specifically*. Python 3.11 shipped in October 2022 and is present in current distributions,
which makes it a far shallower floor than the one the project already accepts for builds: D-019 pins
`-std=c23` with a toolchain floor of GCC 14+ or Clang 18+. Having deliberately left backward
portability behind on the build side, refusing a 2022 interpreter on the test side would be
inconsistent.

**Consequences.**

- `tomllib` is standard library **only from 3.11**; distributions shipping 3.10 (Ubuntu 22.04) have
  none. The driver must **check the version at start** and fail with a clear message rather than a
  traceback on `import tomllib`.
- Invoking `python3` explicitly, never bare `python`, avoids the version-alias trap.
- `make all` must remain usable with no interpreter present. Only `make check` / `make test` may
  require it.
- D-019's floor is GCC 14 **or Clang 18** — the project is not GCC-only. If the driver ever
  hardcodes a compiler name for the end-to-end tests (spec §11.1's "compile the generated C with
  `cc`"), that assumption would collide with this and belongs in a decision of its own.
- The first amendment to `krama-spec-v1.md`.

**Revisit if.** The driver acquires a need that the standard library genuinely cannot meet, or the
project gains a second maintainer for whom the shell/Python trade-off resolves differently.

**Reference.** `krama-notes-14-corpus-layout` §4; `krama-notes-13-argv-exit-codes` §4; D-019; spec
§11.1.

---

### D-038 — The transpiler targets POSIX.1-2008; the emitted runtime stays ISO C

**Status:** Decided · **Session:** 16 · **Spec:** §8.1 (by contrast)

**Decided.** `kramac` itself may use POSIX.1-2008 interfaces. The first instance is `fstat` and
`S_ISREG`, which answer "is this argument a regular file" by specification rather than by inference.
`_POSIX_C_SOURCE 200809L` is defined in the single file that needs it, above every `#include`, and
moves to `CFLAGS` only when a second file needs it. **This applies to the transpiler, not to its
output**: the emitted C and its runtime remain portable ISO C, exactly as spec §8.1 requires. The
two are different programs with different promises.

**Rejected.**

- *ISO-only, with a maximum source size.* Refusing any file over a cap (say 64 MB) would catch a
  directory, since `ftell` on one returns an astronomical value on Linux, and a documented size
  limit is a defensible thing for a compiler to have. Rejected because it is a **policy standing in
  for a test**: it rejects legitimate large files it has no reason to refuse, and a directory small
  enough to pass the cap would still reach `fread` and be misreported. For scale, the largest famous
  hand-shipped single C file — SQLite's amalgamation — was over 8.4 MB at 238K lines in 2021, so a
  cap would sit six or more times above anything real while still not answering the question asked.
- *`errno == EISDIR` after the read fails.* The cheapest option: `EISDIR` is defined unconditionally
  in `<errno.h>` on glibc, the BSDs and MSVC, so it needs no feature-test macro, no new header and
  no `#ifdef`. Rejected because **POSIX does not specify** that opening a directory succeeds or that
  reading one yields that errno; Linux behaves this way, older BSDs returned raw directory bytes
  instead. It rests on observed behaviour where `fstat` rests on a contract.
- *Leaving a directory argument classified as `ENV`.* Rejected: it is a misclassification, not
  merely a vague message, and case 3b of the corpus exists specifically to catch it.
- *`-std=gnu23` instead of the feature-test macro.* It would expose POSIX with no `#define` at all.
  Rejected because D-019 pinned `-std=c23` deliberately, and `gnu23` also admits GNU **language**
  extensions — a far larger change than one macro.
- *`stat(path)` rather than `fstat(fileno(fp))`.* Rejected: looking the name up a second time opens
  a TOCTOU window in which the file can change between the check and the read.

**Why.** The detection has to be correct, not merely usually correct, because the exit class it
produces is asserted by a fixture. Of the three routes, only `fstat` answers the question by
specification. The portability cost turned out to be far smaller than assumed: **BSD is POSIX**, as
are macOS, Solaris, illumos and WASI, so the only platform lost is native Windows — which the
tooling had already excluded in practice.

**Consequences.**

- `fseek`, `ftell` and `rewind` disappear from the read path in favour of `st_size`, taking **two
  failure paths** with them. The change removes more than it adds.
- Feature-test macros are read when the first libc header is processed, so the `#define` must
  precede **every** include. `fileno` is declared in `<stdio.h>` only when such a macro is active,
  which is the same reason.
- On glibc, defining `_POSIX_C_SOURCE` **disables `_DEFAULT_SOURCE`**, so BSD and GNU conveniences
  outside POSIX.1-2008 (`asprintf`, `strsep`) become unavailable without a further macro. Treated as
  a feature: anything reached for is specified rather than a libc nicety.
- Native Windows toolchains are out (MSVC spells these `_fstat` and `_fileno`; MinGW and Cygwin
  provide the POSIX names), along with freestanding targets that have no filesystem.
- Much of the project already assumed a Unix host — spec §11.1 compiles the generated C with `cc`,
  and the test driver is Python invoked from a Makefile (D-037). This makes that assumption explicit
  in the source rather than implicit in the tooling.
- A future POSIX call needs no new decision; it is an instance of this one. What still needs
  justification is anything **outside** POSIX.1-2008.

**Revisit if.** A Windows target ever matters, or the emitted runtime is ever tempted toward a
POSIX interface — the latter would contradict spec §8.1 and is a different decision entirely. A
second file needing the macro is not a revisit: it is the move to `CFLAGS` already described here.

**Reference.** `krama-notes-16-exit-codes-posix` §6; D-019 (`-std=c23` and its toolchain floor);
D-035 (exit classes); spec §8.1, §11.1.

---

### D-039 — The harness parses `exit_codes.h` for its exit-code map

**Status:** Decided · **Session:** 18 · **Spec:** n/a (test tooling) — supersedes one consequence of
D-035

**Decided.** The test driver builds its exit-name → value map by parsing `src/exit_codes.h` on every
run; no copy of the values exists in the harness. The parser is deliberately light: it does not
scope to the enum, reject unknown lines, or handle trailing comments. A self-check guards the
result: `KRM_EXIT_SUCCESS == 0`, `KRM_EXIT_ERR_USAGE == 2`, no value is `1`, and no two names share
a value. A cross-check against `kramac --dump-exit-codes` is the final guard and lands with `--lex`.

**Rejected.**

- *A hand-kept map in the driver.* The arrangement D-035 described, and the simplest thing that
  works. Rejected because two copies of the values drift, and a drifted map gives wrong verdicts
  without failing anything.
- *X-macros* — one list generating both the enum and the name strings. A real single source of
  truth on the C side. Rejected as machinery the project does not need for a handful of classes,
  and it still leaves the Python side needing a reader.
- *Program-side metadata* — kramac printing its exit class under a test macro. It would give the
  harness richer failure information. Rejected on three counts: the harness runs `kramac-san`, which
  is not built with `-DKRAMA_TEST_SUITE`; on stderr it would make stderr never empty, so the
  non-empty assertion would pass vacuously; and the exit code already carries the class, so a second
  channel can only disagree with it.
- *A hardened parser* — scoping to the enum and treating any unrecognised line inside it as an error
  (krama-notes-20 §3). It closes the misread window now. Rejected because the dump cross-check makes
  it redundant; hardening the parser first is work the cross-check replaces.

**The question.** Where does the harness get the mapping from exit-class name to number, and how
much should it trust its own reading of a C header?

**Why.** The header is the binary's public contract (D-035), so it is the one place the values
should live. Reading it on every run means the harness always judges against the codes on disk. The
parser can stay light because the build already guarantees the header is valid C, the self-check
catches the misreads that matter most, and the planned cross-check compares against values the
compiler itself computed.

**Consequences.**

- **D-035's last consequence no longer holds:** the numbers are not duplicated in the driver.
- **`exit_codes.h` is a parsed format.** Its header comment states the rules the parser depends on
  (krama-notes-20 §4) and no longer says the driver duplicates the numbers.
- **A window until `--lex`:** a misspelled enumerator compiles and can silently shift every later
  value. Tracked as issue #21 and recorded in PROJECT.md's *Deliberately incomplete* table.
- `parse_c_int` assumes a literal the compiler accepted; expressions such as `(1 << 3)` are not
  handled.
- `--dump-exit-codes` is public interface and needs its own entry and a spec note when it lands.

**Revisit if.** The #21 cross-check finds a mismatch the parser caused, or a gap appears in the
cross-check itself.

**Reference.** `krama-notes-18-case-manifest` §4–§5; `krama-notes-19-driver-shape` §8;
`krama-notes-20-driver-pseudocode` §3–§5; `krama-notes-21-review-r001` §3; issue #21; D-035.

---

### D-040 — The test driver's minimum Python is 3.13

**Status:** Decided · **Session:** 21 · **Spec:** §11.1 — supersedes D-037's version floor

**Decided.** The test driver requires **Python 3.13**, the version it is written and tested on. It
compares `sys.version_info` against `(3, 13)` at start, before importing `tomllib`. Everything else
in D-037 stands: Python, standard library only, invoked as `python3`, never needed to build `kramac`.

**Rejected.**

- *Keeping 3.11.* D-037's floor, and the oldest supported Python as of late 2026. Rejected because
  the driver uses backslashes inside f-string expressions, which are a SyntaxError before 3.12
  (PEP 701). Keeping 3.11 would mean rewriting working code for a version nobody runs.
- *3.12.* The technical minimum for PEP 701. Rejected because it is never run: declaring it would
  claim support for a version no test has exercised.

**Why.** A version floor is a claim, and the only claim that can be backed is the version actually
tested. With one developer on one machine, that is 3.13 (Debian 13's default). Distribution defaults
run one to three versions behind the latest release (3.15, October 2026); 3.13 leaves out only
Ubuntu 24.04's default 3.12 among common ones.

**Consequences.**

- **D-037's 3.11 floor no longer holds;** the rest of D-037 is unchanged.
- The version check fires only on 3.12. Anything older fails at compile time on the f-strings,
  before the check can run; a comment beside the check says so.
- The version is compared numerically. Comparing version strings is wrong: `"3.9.1" < "3.11"` is
  `False`.
- STYLE.md §13’s Python row states 3.13. Spec v1 §11.1 still says 3.11 and is updated with the M1 descope,
  when spec v2 lands; until then, this entry governs.

**Revisit if.** A second machine or CI runs an older Python, or the driver starts depending on a
newer feature, in which case raising the floor is a new entry.

**Reference.** `krama-notes-21-review-r001` §2; D-037; `krama-notes-14-corpus-layout` §4.3;
PEP 701.

---

### D-041 — Stage branches are pushed; pushed history is final; reviews are tracked as issues

**Status:** Decided · **Session:** 22 · **Spec:** n/a (process) — supersedes D-030; detailed in
COMMITS.md and `docs/review/README.md`

**Decided.** Stage branches (`m<N>/<stage>`) are pushed to GitHub. Pushed history is final: Rule 4
covers every pushed ref, and nothing is force-pushed. Commits are cleaned up *before* each push —
`wip` stays local — and checked with `git rebase -i --exec "make check" @{upstream}` (`main` on a
branch's first push). The squash at the merge gate is dropped; the `--no-ff` merge with a dense
stage summary stays. Work is committed and pushed before review. A review is a file per pass at
`docs/review/<milestone>/<branch>/rNNN.md`; its findings are stated as failing inputs rather than
locations, and a follow-up pass reruns them with fresh outliers. Each group of findings is a GitHub
issue titled `<branch>-rNNN · <group>: <summary>`. The commit that fixes an issue carries
`Closes: #N`, one line per issue. No pull requests. After merging, the remote branch is deleted.

**Rejected.**

- *Keeping D-030: local branches, rewritten freely before merging.* Simplest, and the rewrite gave
  `main` curated logical commits. Rejected because review issues would link to commits that may
  never exist on GitHub. It already cost something: r001's reviewed code was never committed, so its
  findings' "before" state cannot be reproduced from git.
- *Pushing, but allowing `--force-with-lease` on stage branches.* Keeps the freedom to squash at the
  merge gate while still pushing. Rejected because every rewrite orphans the commits an issue
  already links to: the links resolve to commits no branch holds, and each re-push leaves another
  set of references to them.
- *Squashing at the merge gate, or closing issues from the merge commit.* Rejected: the issue's
  closing event should point at the commit that fixed it, not at a merge that happened later.
- *Adding `Refs:` / `Closes:` trailers only during a cleanup rebase before merging.* Proposed to avoid
  ghost references. Moot once pushed history is never rewritten.
- *Pull requests.* A diff page per branch, and GitHub's automatic branch deletion. Rejected for now:
  one contributor at a small scale, and a PR would be a second place to look beside the review file
  and its issues.
- *Findings that name the location to change,* as r001 did. Fastest to act on. Rejected because a
  fix to a named line can pass the shown case and miss the defect — r001's own fix round rejected
  every `9` while passing its table. Inputs that fail, rerun with outliers the fix has not seen,
  test whether the defect was understood.
- *Outliers written into the review in advance.* They would be visible to the programmer before the
  fix. Rejected; they are derived when the follow-up pass runs, which also keeps them from being
  tuned to a fix.
- *A `pre-push` hook running `make check`.* Enforces Rule 1 mechanically. Rejected: a slow hook
  trains `--no-verify`. A hook that rejects `wip`, `fixup!` and `squash!` subjects is the cheap
  check worth having.

**Why.** Issues are the tracker, and a tracker whose links can dangle is not one. Pushing before
review makes the reviewed state reproducible, and declaring pushed history final gives Rule 4 one
meaning again. Moving cleanup in front of the push keeps what the rebase gave D-030 — logical
commits on `main` — without rewriting anything an issue can see. Stating findings as failing inputs
keeps a review on the side of the project's aim: the fix, and the understanding behind it, stay
with the programmer.

**Consequences.**

- D-030's *Revisit if* (a second contributor, or CI) did not fire; the trigger here is new — review
  issues need something real to point at.
- Rule 1 is enforceable only before a push. A broken commit that reaches GitHub stays in history.
- `wip` commits are never pushed; the push gate replaces the merge gate's rewrite.
- Closing keywords act when the fixing commit lands on the default branch. Each closed issue is
  checked after `main` is pushed: `closed`, not `referenced`.
- A fix that passes the shown inputs but fails an outlier keeps its issue open, and the finding
  climbs one escalation step (CLAUDE.md §5.3).
- Branch deletion is by hand (`git push origin --delete`), with `git fetch --prune`. After a `--no-ff`
  merge the branch's commits are reachable from `main`, so issue links survive.
- Unmerged work is no longer on one machine only.
- r001 predates the review rules and stays as written.
- PROJECT.md's 2026-09-18 **Didn't** line ("pushed branches and pull requests — rejected") stands,
  answered by a later entry.

**Revisit if.** A second contributor arrives (pull requests, review on GitHub); CI is added (it may
replace the push gate's local check); or a pushed commit genuinely must be rewritten — a committed
secret is the realistic case, and needs an exception path written down when it first happens.

**Reference.** `krama-notes-22-workflow-2`; `krama-notes-21` §6; `krama-notes-09`; D-030, D-031;
`aside-notes-06`; GitHub Docs, "Linking a pull request to an issue".

---

### D-042 — `/ground-up`: a parallel learning track, assessed, outside the transpiler

**Status:** Decided · **Session:** A-01 · **Spec:** n/a (process) — refines D-023; CLAUDE.md §8

**Decided.** CLAUDE.md gains §8, `/ground-up`: a declinable detour for one concept, run as a
learning track parallel to the milestones and belonging to none of them. Claude estimates
understanding of any concept that comes up, on an anchored 1–10 scale with the evidence stated, and
requests a packet below 7, naming a topic and a scope. An accepted packet runs through reading, a
guide set and, where the scope includes code, sparring in one of C, C++, Zig, OCaml, Go or Rust.
Code is reviewed until no concept finding is open and no language misuse remains, and C code must
also reach fluency 7. Only then is a held-back check set issued. Clearing needs 7 on the check set
plus a written summary, and the programmer confirms the release. Declines are recorded and never
erased.

Everything the track produces lives under `learn/`: a folder per topic, a folder per packet inside
it, the packet as that folder's `README.md`, and one ledger, `learn/README.md`, with topic, scope
and language columns. Each packet runs on its own branch, `learn/<topic>/<packet>`, and may outlive
any number of stage branches. Sparring C is held to STYLE.md like all other C in the repository.

**Rejected.**

- *Leaving it informal, with PROJECT.md's "friction drives exercises" convention as the only
  mechanism.* It already exists and costs nothing. Rejected on its record: the alignment exercise
  was scheduled on 2026-09-17 and carried forward untouched in every log entry since. A convention
  with no entry point and no exit condition gets deferred indefinitely.
- *`/ground-up` as a fifth role.* Roles are sticky and hold until another is named. A packet has its
  own exit condition and then returns to whatever role was standing.
- *A single question set, given either before or after the work.* Given before, it steers the
  reading (the pretesting effect) but lets the assessment measure whether the questions' answers
  were found. Given after, it measures honestly (retrieval practice) but leaves the work unaimed.
  Split instead: a guide set up front, and a different check set held back.
- *A tighter trigger: request only for concepts the active work depends on.* Fewer interruptions.
  Rejected because the request is declinable: a loose trigger costs one sentence of judgement,
  while a tight one hides gaps the programmer might have wanted to close. The proposed scope keeps
  it cheap.
- *Requiring each language's fluency target before the check set.* Rejected: a first exercise in a
  new language would turn into a fluency programme, and the concept would wait behind the syntax.
  The gate is correct usage, not fluent usage — except in C, the language of the work, where the
  floor is 7.
- *Measuring language fluency by working without references.* It can't be observed, and it measures
  the wrong skill. What separates 6 from 7 is knowing which questions a call's contract raises.
  Consulting a reference never lowers a score.
- *A separate sparring repository.* Practice code in five other languages would stay well away from
  `kramac`. Rejected on indirection: PROJECT.md would link into another repository, every packet
  would mean switching between two, and the learning would sit beside the evidence rather than
  inside it.
- *Scoping STYLE.md to `src/` and `tests/`.* Lighter, since include-guard rules mean little in a
  toy program. Rejected because CLAUDE.md §1 already says STYLE.md governs "the C written in this
  repo", and practice code is where the transpiler's habits are built.
- *Running a detour on the stage branch that surfaced it, with `m<N>/learn-<concept>` only for
  backward runs.* The first design: a stage's merge would show the gap beside the code that needed
  it. Rejected because the track belongs to no milestone. On a stage branch, an open packet either
  holds the merge until it clears or is cut short to let it through, and a packet can outlive the
  stage that raised it. A milestone number in a learning branch's name says something untrue.
- *A flat `learning/<concept>/` with `learning/LEDGER.md`.* Rejected: a second packet on the same
  topic needs a sibling, not a rename, and `LEDGER.md` is one more name to remember. A folder's
  `README.md` is what GitHub renders when the folder is opened, so the ledger is the page a visitor
  sees at `learn/`.
- *`learn(<concept>)` as a scoped commit type.* Rejected: sparring work does not divide cleanly by
  concept — an exercise under memory may teach alignment — so the scope vocabulary would be
  open-ended. The type is unscoped, like `build`.
- *Hare, TypeScript, Haskell, Swift, Ada/SPARK, Odin or Gleam as sparring languages.* Hare shares
  C's paradigm and is the language Claude assesses least reliably. TypeScript's types are erased
  over a dynamic runtime. Haskell's laziness is a detour of its own. Swift (reference counting) and
  Ada/SPARK (proving the absence of overflow) had real merit and remain candidates. Odin overlaps
  Zig. Gleam reads most familiarly but has no mutation and no loops, so cursor-and-buffer problems
  become lessons in the language rather than the concept; OCaml carries the compiler material.

**Why.** The project's aim is the experience of building, and gaps compound: alignment was
misunderstood twice before it was worked by hand. A mechanism that makes gaps visible, leaves the
decision with the programmer, and demands evidence at both ends turns friction into practice.
Sparring outside C tests whether a concept has been learned or only its C spelling. Running it as a
separate track keeps it from costing the main line its momentum, which is what would make the
programmer decline it.

**Consequences.**

- CLAUDE.md goes to 1.2. §8 is added; §2 gains a line on `learn/` (Claude writes its prose, never
  an exercise's code) and a paragraph stating that workflow help — commit messages, review files,
  issue text, git and `gh` steps — is not project code; §5's preamble, §7 and the closing
  reference are updated. The anchor tables live in
  CLAUDE.md because they govern how Claude scores; the ledger records the results and defines its
  own columns.
- STYLE.md §3.1's layout gains `learn/`, with a version bump. Where a STYLE.md rule means nothing
  in a sparring program, that is raised as an amendment, not quietly skipped.
- **The gate never builds sparring code.** `make check` must not need Zig, OCaml, Go or Rust, on the
  principle of D-037: Python is a test-side requirement, never a build requirement. Each exercise
  builds on its own. Whether the format gate sweeps C under `learn/` is checked against the
  Makefile, not assumed.
- `.gitignore` gains each sparring language's build output.
- **COMMITS.md gains learning branches.** `learn/<topic>/<packet>` is the one exception to
  short-lived branches, merged with `--no-ff` when the packet reaches a final status. No branch may
  be named `learn` or `learn/<topic>`, because Git stores refs as paths. The deferred merge hook
  gains a third pattern.
- **The ledger is shared by every packet branch.** Two open branches that each add a row conflict in
  `learn/README.md` at merge. Under the one-active-packet limit (CLAUDE.md §8.7) this is rare, and
  the resolution is keeping both rows.
- A declined packet has no branch; its ledger row is committed on the branch the session is on.
- `PROJECT.md` gains two duties: a declined request is noted under **Didn't**, and an open or paused
  packet is named in **Current**.
- **Publishing.** The written summaries are *Road to Krama*. They were first planned for the GitHub
  wiki (`aside-notes-01` §8.4). `aside-notes-04` §7 moved them to GitHub Pages before this entry
  landed, and that is what applies. Either way, the free plan needs the repository to stay public.
- D-023 stays `Decided`. This entry extends it rather than replacing it, following D-024 and D-027,
  which refine D-003.
- Nothing here touches `src/`, `tests/` or the build.

**Revisit if.**

- Declines outnumber acceptances over a stretch. The trigger is then too loose to tell anything.
- Scores stop moving after clearances: the check set is measuring something other than
  understanding.
- A language slot goes unused for a whole milestone.
- Packet branches start conflicting routinely in the ledger — then the ledger is in the wrong place.

**Reference.** Bjork, *desirable difficulties*; the pretesting effect and the testing effect
(retrieval practice); interleaving; the Feynman technique; D-023; D-037; D-041; PROJECT.md
*Conventions* ("friction drives exercises"); `aside-notes-01`, `aside-notes-04` §7.

---

### D-043 — `CLAUDE.md` is tracked in the repository

**Status:** Decided · **Session:** A-01 · **Spec:** n/a (process) — supersedes one consequence of
D-032

**Decided.** `CLAUDE.md` is removed from `.gitignore` and committed. From here on it changes through
ordinary commits, like any other document.

**Rejected.**

- *Keeping it ignored.* In its favour: the file governs an assistant, not the code, and nobody needs
  it to build or understand Krama. Rejected because the repository makes a claim — that the code was
  written by its author under a mentoring regime — and the rules of that regime are the evidence for
  the claim. An ignored file also can't be reviewed, diffed or bisected, and a fresh clone doesn't
  receive it (D-032 already recorded that cost).
- *Publishing it only in the README or on the site.* Visible, but a copy, and two copies drift
  (CLAUDE.md §1). PROJECT.md 2026-11-08 Friction 3 is that drift happening.

**Why.** Transparency. Once tracked, the file shows what the assistant was allowed to do and when
that changed. Together with the issue history, the Friction entries, the review files and the *Road
to Krama* posts, it is part of the evidence that the work was done rather than generated. The reason
does not depend on any one tool: all review happens in the Claude project, and the file reaches it
through the project context (`aside-notes-04` §8).

**Consequences.**

- D-032's consequence "CLAUDE.md is gitignored … a fresh clone does not receive it" no longer holds.
- STYLE.md §3.1 already lists `CLAUDE.md`, so it needs no change for this entry.
- The project context's copy becomes a mirror of the tracked file, not a second original. The
  1.1-versus-1.1 drift closes when this lands.
- Git history for the file starts at the commit that tracks it. Earlier versions exist only in the
  version header.
- PROJECT.md's *Deliberately incomplete* row for CLAUDE.md tracking is removed.

**Revisit if.** The file comes to hold something that shouldn't be public.

**Reference.** D-023; D-032; D-042; `aside-notes-04` §8.

---

### D-044 — Python lint settings live in a repository `ruff.toml`

**Status:** Decided · **Session:** 23 · **Spec:** n/a (tooling) — amends STYLE.md §13's Python row

**Decided.** The repository root carries a `ruff.toml` that sets only what departs from ruff's
defaults: a 100-column line, the Python 3.13 target (D-040), and the extensionless git hooks under
`tools/hooks/`. STYLE.md §13 names the file instead of saying "default settings". Ruff stays
author-side and outside `make check`.

**Rejected.**

- *Ruff's defaults, no file.* What STYLE.md already said, with nothing to maintain. Rejected because
  the author's code width is 100: at 88, ruff would flag and reflow lines written that way on
  purpose, and every review against STYLE.md would raise them as findings.
- *The rule in STYLE.md's words only, with the 100 set in the author's user-level ruff config.* No
  new file. Rejected because it is the state that was found: the user config at
  `~/.config/ruff/ruff.toml` silently set the width, the document said otherwise, and a fresh clone or
  a second machine would lint at 88. The settings depended on the machine, not the repository.
- *A full config copied from ruff's documentation.* Everything stated explicitly. Rejected because
  nearly every line restated a default; the two choices that mattered were hidden among them, and a
  later reader could not tell a decision from boilerplate.

**Why.** What the code is checked against should not depend on which machine checks it — the same
argument that made the commit hook state `encoding="utf-8"` rather than trust the locale. A
repository-level `ruff.toml` takes precedence over a user-level one, so it travels with every clone,
and keeping it to departures from the defaults makes each line a decision.

**Consequences.**

- STYLE.md 1.8: §13's Python row names `ruff.toml` and its three departures; §3.1's layout lists the
  file.
- Inside the repository, the author's user-level ruff config no longer applies.
- A directory run (`ruff check .`) now lints `tools/hooks/*`; before, only naming a hook directly
  did.
- Any further departure from ruff's defaults is a line in `ruff.toml` and a change to the STYLE.md
  row, together.

**Revisit if.** Python style enters `make check` or CI — the file then becomes enforcement rather
than a record, and its settings deserve a second look — or ruff changes how it resolves configuration
files.

**Reference.** STYLE.md §13; D-037; D-040; ruff's documentation on configuration discovery.

---

### D-045 — `pre-push` refuses local-only markers and checks nothing else

**Status:** Decided · **Session:** 24 · **Spec:** n/a (process) — detailed in COMMITS.md *Notes —
deferred* (the `pre-push` note)

**Decided.** `tools/hooks/pre-push` reads the subjects of the commits leaving the machine: for each
ref pushed, every commit reachable from its local SHA and from none of the remote's tracking refs.
It refuses the push if any subject starts with `wip`, `fixup!`, `squash!` or `amend!`. The match is
an exact, case-sensitive prefix of the subject as git stores it, so `WIP: x` and ` wip: x` are not
markers. Every offending commit, across every ref in the push, is named in one message, followed by
the fix (`reset --soft` or `rebase -i`). A deletion sends nothing and is skipped. If the outgoing
commits cannot be listed, the push is refused: a check that cannot run does not pass. Nothing else
about a subject is checked — that is `commit-msg`'s job.

**Rejected.**

- *An allowlist of COMMITS.md's types, refusing any subject that does not start with one.* It would
  have stopped the two untyped commits that reached `ground-up` (`krama-notes-23` §1) even after a
  `commit --no-verify`. Rejected because it makes `pre-push` a second message validator. A merge
  subject such as `tool/commit-hook: …` starts with no type, so the allowlist would need the merge
  patterns and the label rules as well: a copy of `commit-msg`, kept in step by hand, and two copies
  drift.
- *Matching only the `wip` type's shapes, `wip:` and `wip(`.* It agrees with `commit-msg`, which
  treats `wip` as a type. Rejected: a bare `wip`, the commonest spelling of all, would pass, and
  anything else starting `wip` can reach `pre-push` only through `--no-verify` anyway.
- *Case-insensitive matching, or ignoring leading whitespace,* so that `WIP: x` and ` wip: x` are
  refused too. Rejected: git writes `fixup!`, `squash!` and `amend!` in lowercase at the very start
  of the subject, COMMITS.md defines `wip` in lowercase, and both spellings need
  `commit --no-verify` to exist. The hook guards against mistakes made inside the conventions, not
  against a deliberate bypass of them.
- *`main..local` as the outgoing range.* It misses commits whenever local `main` is ahead of the
  remote's: a branch cut from it sends `main`'s unpushed commits too (`krama-notes-23` §7).
- *The remote SHA on the hook's stdin as the range's lower bound.* It is the remote's live value,
  but it names one ref only, and it is all zeros for a new branch, leaving nothing to subtract. The
  tracking refs cover every branch the remote holds, so one rule serves new and existing branches.
- *Reporting only the first offending commit.* Each fix would reveal the next one on the next push.
- *Letting the push through when the outgoing commits cannot be listed.* Rejected: r003 group 3
  showed a `wip:` commit reaching the remote that way, with no message.

**Why.** No local hook is a guarantee: `git push --no-verify` skips `pre-push` just as
`git commit --no-verify` skips `commit-msg`. A hook catches mistakes, not a determined bypass. The
mistake this workflow actually makes is pushing a local-only commit by accident, which Rule 3 and
Rule 4 (D-041) make permanent. The cheapest check that stops it is worth more than a broader one
that duplicates the other hook. Tracking refs are a snapshot, and a stale one only adds commits to
the check, which is the safe direction.

**Consequences.**

- `commit-msg` and `pre-push` keep separate jobs. A malformed subject without a marker, made with
  `commit --no-verify`, is pushed; only a server-side check or CI could stop it.
- COMMITS.md's `pre-push` note lists the four markers. The hook holds its own copy, kept in step by
  hand, like `commit-msg`'s tables.
- A push to a remote with no tracking refs — a URL, or a newly added remote — checks the branch's
  whole history. `origin/main` was checked on 2026-11-29 and holds no marker subject, so old history
  does not block a mirror push.
- The hook must fail closed when listing fails; until the r003 group 3 fix lands, it does not.

**Revisit if.** A second contributor or CI arrives, and a server-side check can replace the local
guard (D-041's own trigger). Git gains another autosquash marker. Or a marker spelling outside the
four turns up on a pushed commit.

**Reference.** githooks(5), `pre-push`; git-rev-list(1), `--not` and `--remotes`; git-commit(1),
`--fixup`; `krama-notes-23` §7; review r003; D-041.

---

### D-0XX — [Template]

**Status:** Decided · **Session:** ## · **Spec:** §#

**Decided.** One or two sentences. What the rule now is.

**Rejected.** Each alternative that was seriously considered, with its actual merit stated — not a
strawman. If nothing was rejected, this was not a decision worth an entry.

**Why.** The argument that settled it.

**Consequences.** What this forces elsewhere. Downstream work created, constraints imposed on other
components, things now unrepresentable.

**Revisit if.** The condition that would justify reopening. If there is genuinely none, write
"Permanent — reversing this is a breaking language change."

**Reference.** Prior art, papers, or implementations. Optional.

---

## Notes on use

- **Entries are append-only once `Decided`.** To change one, add a new entry and set the old one's
  status to `Superseded by D-###`. The trail matters more than tidiness.
- **Not everything needs an entry.** If there was no real alternative, it is a spec fact, not a
  decision. Aim for entries where a reasonable person could have chosen otherwise.
- **"Revisit if" is the field that earns its keep.** It converts a decision from permanent to
  conditional, which most of them are. Spec §4.3 (`return` as block terminator) is a decision with
  an explicit trigger — that trigger belongs here.
- **Reference IDs from code** where a non-obvious implementation choice traces back to one:
  `/* Euclidean adjustment, see D-014 */`.
- **Owed decisions are not numbered.** A decision reached in discussion is `DR-OWED-<source>-NN`
  until it is written here — `<source>` is its note (`22` for `krama-notes-22`, `A01` for
  `aside-notes-01`). IDs are assigned in the order entries land, and the source note's owed table
  then records the ID.
