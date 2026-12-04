# Krama — Descoping milestone 1

**Date:** 2026-10-20 / 2026-10-21
**Status:** Discussion record. **Not normative.** Held as an aside until the harness commits on
`m1/cli-args` land; it is then upgraded to a `krama-notes` entry, and the decisions below are
recorded in `DECISIONS.md` with IDs assigned at that point.

> Nothing here is binding. Where this and the spec / `DECISIONS.md` / `COMMITS.md` disagree, those
> win until the decisions here are recorded.

---

## 1. How to read this

- **§2** — why descope, and the approach it rests on.
- **§3** — principles: two sets, replacing v1 §1.1.
- **§4** — the new milestone 1, as settled.
- **§5** — the declaration keyword: `let`, `mut`, and prior art.
- **§6** — testing in the new M1.
- **§7** — what happens to v1's decisions: the *Clobbered* status.
- **§8** — decisions owed (`DR-OWED-A02-NN`).
- **§9** — parked.
- **§10** — workflow 2.0, open points.
- **§11** — assessment record and reading.

---

## 2. Why descope

Spec v1 closed milestone 1 as a single `main`, three scalar types, five arithmetic operators,
Euclidean division with traps, and type-directed `@print`. Building towards it showed the scope to
be more than can be reasoned about at once. The new approach: **each milestone is a very small
increment, and scope is (re)decided as each one is built.**

### 2.1 Prior art — incremental compiler construction

Ghuloum, *An Incremental Approach to Compiler Construction* (Scheme Workshop 2006). Every step is a
complete, working compiler for a progressively larger subset of the language — source to running
program from the first step. chibicc follows the same shape; its first commit compiles an integer
literal into a program that returns it.

### 2.2 Extension — "build drives the spec"

Ghuloum fixes the target language and grows the compiler towards it. Krama goes one step further:
**the language itself is discovered.** Milestones are atomic and must compose; the spec evolves with
them, and each addition carries its own reasoning rather than inheriting it from an up-front design.
Earlier features are revisited as later ones need them, and that evolution is part of the learning.

**Cost, accepted knowingly.** Features that want up-front design — a memory model, the type system —
are where retrofitting gets expensive. Accepted because with no formed language in mind, that cost
cannot be estimated in advance anyway; what is needed instead is a small set of ground rules (§3).

---

## 3. Principles — two sets

v1 §1.1's six principles are **truncated**, not carried over. Two sets replace them, each numbered
and grown only as milestones earn entries.

### 3.1 Language principles — what Krama is

```
1. Statically typed
```

"Strong" was considered and **deliberately left out**. The term has no agreed definition; the
intended reading — distinct types never interact directly, which includes no implicit conversion —
is defined at the milestone that first tests it.

### 3.2 Design principles — how Krama is decided

The "zen" of Krama's design, not of its use.

```
1. Follow the straight and narrow until we hit a fork
2. When conflicted, prior art is the first place to look — good and bad
```

### 3.3 Placement

- **Language principles → spec v2's opening section**, the slot v1 §1.1 fills. Not STYLE.md: per
  CLAUDE.md §1 that governs the C written in the repository, and placing language rules there would
  create a second authority over the language.
- **Design principles → `DECISIONS.md` preamble**, beside *Notes on use*. They govern how decisions
  are made; principle 2 is what every *Rejected* field already practises. **Parked** until the
  running commits land.

### 3.4 "C-like"

Means Krama aims at the **family** of Zig, Hare and Odin, leaning less towards C++ and Rust — for
now. Other paradigms (a traits mechanism, say) are not ruled out where they fit. It does **not**
mean C's syntax: Krama already diverges there (`fn`, `#` comments).

---

## 4. The new milestone 1

```
fn main(): i32 {
    let x: i32 = 5;   # initializer mandatory
    return x;         # or a literal
}
```

| Item | M1 | Notes |
|---|---|---|
| `fn main(): i32 { … }` wrapper | In | No alternative yet; **marked subject to change** |
| `let` declaration | In | Immutable runtime binding (§5) |
| Type annotation | Mandatory | Becomes optional only if type inference arrives |
| Initializer | Mandatory | With immutable `let` and no `mut`, an uninitialized binding could never get a value |
| `return` of a literal or variable | In | Reading a variable makes the declaration observable in the C, and helps testing |
| `#` comments | In | |
| Types | `i32` only | |
| Operators | None | Not even `+` — removes overflow, unary minus and precedence from M1 entirely |
| `mut` / `set`, shadowing, redeclaration | Out | |
| `@print`, builtins | Out | |
| `--interpret` | Out | |

### 4.1 Token set

`fn` · `main` (as an identifier) · `(` `)` · `:` · `i32` · `{` `}` · `let` · identifier · `=` ·
integer literal · `;` · `return` · `#` comments.

### 4.2 The grammar grows each milestone

The lexer knows **only M1's tokens**. As far as `kramac` is concerned, `*` is an unknown character —
a lexical error — not an unimplemented feature. This reverses D-018 (milestone restrictions in the
checker, not the grammar) and empties most of v1 §12's restriction table.

**Why it had to change.** D-018 applied to a tiny increment means building the full parser and then
rejecting `*` in the checker — the opposite of descoping.

**Consequence worth expecting.** A fixture asserting that `*` is rejected will fail the day `*` is
added. That is intended: the full corpus re-runs every milestone, and a flipped expectation is the
corpus reporting that the language moved.

### 4.3 Infrastructure stays M1

`main` taking a path, exit codes (D-035), the arena (built, not yet initialized), the harness — all
stay labelled M1. They would have been built regardless of language scope, and `m1/…` branch names
already in `main`'s history are permanent.

---

## 5. The declaration keyword

### 5.1 The question

`let` was chosen in the grade-school sense — *let x be …* — but convention reads it as immutable,
which opens shadowing and leaves `const` looking redundant. The two coherent pairs are
`var` / `const` and `let` / `mut`, and the choice shapes how the language grows.

**Settled for M1:** `let`, an **immutable runtime binding**. `mut` is the lean for the mutable form,
out of M1.

### 5.2 Breakdown

| Axis | `let` / `mut` vs `var` / `const` |
|---|---|
| Grammar / parser | A wash. Both start with a leading keyword; v1 §4.5's one-token lookahead holds |
| Emitting C | A wash. Immutable → `const int32_t x = 5;`, mutable → `int32_t x = 5;`. Emitting `const` gives the C compiler a second line of defence |
| Grokability | `let` / `mut` makes immutable the shorter default. It also leaves `const` free for true compile-time constants — C's `const` cannot size an array, and a Krama `const` emitting C `const` would inherit that confusion |

### 5.3 Prior art

The split that matters is **where mutability lives**, more than the spelling.

**On the binding** — the name is or is not reassignable:

- Rust: `let` / `let mut`. `mut` is a modifier because of patterns — `let (a, mut b) = …` — and it
  also applies to parameters.
- F#: `let` / `let mutable`, predating Rust.
- Swift: `let` / `var`. Kotlin, Scala: `val` / `var`.
- Hare: `let` is **mutable**, `const` immutable. JavaScript's `let` is mutable too — "let means
  immutable" is a convention, not a rule.

**On the type** — the value is or is not writable:

- C: `const int x`; later, `const int *p` versus `int *const p`.
- OCaml: bindings always immutable; mutation lives in a `ref` cell, part of the type.

**Three tiers:**

- Nim: `const` (compile-time), `let` (runtime, assigned once), `var` (mutable). Shows `const` keeping
  a sharp meaning alongside the other two.

**The family named in §3.4:** Zig `var` / `const`; Hare `let` (mutable) / `const`; Odin `x := 1` /
`x :: 1`. None uses `let` / `mut`.

### 5.4 Resolution

The keyword's spelling may come from Rust; the language does not. Krama is planned simpler than Rust
(no borrow checker), and the constructs in mind compare better to the C-like family. `let` stays.

**Fork deferred, with its location named.** Krama emits C, and C puts mutability on the **type**. A
binding-level `mut` means codegen translates binding mutability into type qualifiers — trivial with
no pointers, a real design question once they arrive. Also open then: whether `mut` is a modifier
(`let mut x`) or its own statement head. `mut` alone is `var` in another spelling.

### 5.5 `@let` — noted, not decided

An idea in mind: `@let` as a compile-time constant or declaration. Before it lands:

- D-016 defines `@` as the **intrinsic namespace** (builtins). `@let` widens that to
  "compile-time", a different meaning.
- Zig, from the named family, keeps the two apart: `@` for builtins, the `comptime` keyword for
  compile-time.
- D-016 is likely clobbered by this descope (`@print` is out of M1), so `@` can return with whatever
  meaning has been settled by then.

---

## 6. Testing in the new M1

- **Tests compare the emitted C text** — the test does not run the program or see its output. As
  milestones are added the whole corpus re-runs, so tests evolve with the language; the aim is a
  corpus that covers the spec completely.
- **The emitted C must also compile.** Observable without running anything.
- **Cost, named.** Spec v1 §11.1 rejected golden C-text comparison as brittle: every formatting or
  `#line` change (v1 §10.5) rewrites every expected file. Revisited under §2.2 and accepted for now.
- **Realization worth having.** `int32_t x = 5;` that is never read triggers `-Wunused-variable`;
  under `-Werror` the compile check fails. `return x;` (§4) is partly what keeps M1's own output
  clean.

### 6.1 Property tests — what they are, and why not yet

An ordinary test is one example with one known answer. A **property test** states a law that must
hold for every input and checks it against many random inputs. v1 §11.3 had two: the Euclidean
division laws, and the round trip (generate an AST, print it as Krama, re-parse, require the same
AST). Neither applies to declaration-only M1.

The one that fits: *every valid M1 program, generated at random, transpiles to C that compiles.*
M1's grammar is small enough that the generator would be a gentle first taste of Csmith-style
testing. **Deferred** — the harness has been detour enough; revisit when there is more logic to test.

---

## 7. v1's decisions — the *Clobbered* status

`DECISIONS.md` has four statuses: `Decided`, `Deferred`, `Superseded by D-###`, `Reopened`. None fits
a decision that is **out of scope rather than wrong**, and `Superseded by` needs a replacement to
point at — Euclidean division (D-014) has none; it simply stopped being in the language.

**New status: `Clobbered by <decision>`**, naming the decision that removed it. Git's word for
overwriting something out from under you — it refuses to clobber an existing tag or untracked files.
"Dangling" and "detached" were considered; neither fits a record going out of scope.

**The boundary that defines it:**

| Status | Meaning | Example |
|---|---|---|
| `Superseded by <decision>` | A new decision covers the **same ground** differently | The grammar-grows decision supersedes D-018 |
| `Clobbered by <decision>` | A decision about **different ground** removed it from scope; it was not judged wrong | The descope clobbers D-014 |

Without that boundary every clobber can be argued as a supersede.

**Likely candidates** (to be confirmed entry by entry when recorded): D-008 (`@print`), D-013,
D-014, D-015 (division and traps), D-016 (`@` namespace), D-017 (unary minus), D-009 (cascading
descent — no operators means no precedence levels).

---

## 8. Decisions owed

IDs are assigned when recorded, since numbering may shift before then. Until then each is
`DR-OWED-A02-NN` (convention: `krama-notes-22` §9).

1. **DR-OWED-A02-01 — Descope M1 under "build drives the spec."** Spec v2 describes only the new M1.
2. **DR-OWED-A02-02 — The grammar grows each milestone.** Supersedes D-018.
3. **DR-OWED-A02-03 — Tests compare the emitted C text, and the C must compile.** Supersedes part of v1 §11.1.
4. **DR-OWED-A02-04 — New status `Clobbered by <decision>`**, with the boundary in §7. v1's out-of-scope language
   decisions take it.
5. **DR-OWED-A02-05 — Two principle sets** — language principles in spec v2, design principles in `DECISIONS.md`
   (parked).
6. **DR-OWED-A02-06 — `let` is an immutable runtime binding**, mandatory type and initializer.

---

## 9. Parked

| Item | Trigger |
|---|---|
| Undeclared-name checking (`return y;` with no `y`) | When first hit; no precedent yet |
| Integer literal out of range | Once `kramac` actually transpiles |
| Property tests | When there is more logic to test |
| `--interpret` | Not M1 |
| `mut` / `set`, shadowing, redeclaration | Not M1 |
| Defining "strong" | The milestone that first tests it |
| Design principles into `DECISIONS.md` | After the running commits land |

---

## 10. Workflow 2.0 — open points

Pushing stage branches to GitHub, mainly so work is visible against issues. Partly reverses D-030,
which rejected pushed branches because they make COMMITS.md Rule 4 ambiguous. D-030's *Revisit if*
(a second contributor, or CI) has not fired; the reason here is new and the entry should say so.
Side benefit: unmerged work no longer lives on one machine only.

- Does Rule 4 protect `main` only, or every pushed ref?
- Are stage branches force-pushed with `--force-with-lease`? (It refuses if the remote moved since
  the last fetch — e.g. a push from another machine.)
- When do `Refs:` trailers go in? A pushed commit carrying `Refs: #N` posts a reference event on the
  issue; after a rebase and re-push the issue gets a second set, and the first points at commits on
  no branch.
- PRs or none? If PRs, merge locally with `--no-ff` and push `main` — GitHub still marks the PR
  merged, and the `<branch>: <subject>` merge message survives. Its button defaults to "Merge pull
  request #N".
- Remote branch deletion — the auto-delete setting or by hand — and `git fetch --prune`.
- The entry supersedes D-030 rather than amending it. COMMITS.md edits: the Lifecycle bullet,
  Rule 4, appendix step 7.

---

## 11. Assessment record and reading

### 11.1 `/ground-up` — declined

| Concept | Score | Evidence | Status |
|---|---|---|---|
| Incremental compiler construction | 6 | Explained it back and extended it unprompted ("build drives the spec", backtracking as a benefit). Not yet compared against when it is the wrong approach | `declined`, 2026-10-21 |

**Reason given.** The request assumed a partly formed language whose retrofitting cost could be
weighed. There is none, so the cost cannot be known or observed; accepted as the price of the
approach (§2.2).

**Owed (CLAUDE.md §8.3):** a `learning/LEDGER.md` row, and a line under **Didn't** in this session's
`PROJECT.md` log.

History rewriting and reachability: scored **7** — notes-09 §10 applies one reachability idea to two
differently shaped cases (amend, `git branch -d`). No request.

### 11.2 Reading — kept for later

- **Ghuloum, *An Incremental Approach to Compiler Construction*** (Scheme Workshop 2006) —
  <https://www.schemeworkshop.org/2006/11-ghuloum.pdf>. The source of the approach in §2.1; short,
  and shows each step as a working compiler. Verified reachable 2026-10-21.
- **Siek, *Essentials of Compilation: An Incremental Approach*** (MIT Press, 2023) — combines
  Ghuloum's incremental approach with the nanopass approach, structuring a compiler course as
  increments that each yield a working compiler. Book reference; open-access availability not
  verified.
- **chibicc's early commits** (rui314/chibicc) — the incremental approach applied in C, one feature
  per commit.
