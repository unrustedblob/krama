# Krama — Syntax sketch: blocks without braces, and what followed

**Date:** 2026-11-02 / 2026-11-04
**Status:** Discussion record. **Not normative.** Exploratory design held as an aside, well ahead of
any milestone that needs it. Design principle 1 (`aside-notes-02` §3.2, *follow the straight and
narrow until we hit a fork*) applies: nothing here is built until a milestone earns it. Decision IDs
are assigned only when recorded.

> Where this and the spec / `DECISIONS.md` / earlier asides disagree, those win until the decisions
> here are recorded. Drift is listed in §11, not resolved.

---

## 1. How to read this

- **§2** — the goal and the core block rule.
- **§3** — closers: `;;` stacks, and the rules that thin them.
- **§4** — statements, keyword classes, `do`, `give`.
- **§5** — declarations, mutability, parameters, shadowing.
- **§6** — functions, function types, lambdas.
- **§7** — types, literals, inference.
- **§8** — methods vs pipes.
- **§9** — `with` and Handlers.
- **§10** — smaller items: casts, digit separators, typesets, operators, formatting.
- **§11** — drift against the spec and earlier asides.
- **§12** — open and parked.
- **§13** — conclusions.
- **§14** — assessment record.
- **§15** — prior art named.

---

## 2. The goal and the core rule

**Goal:** no `{}`, no significant whitespace or newlines, no parens around conditions, no `end`
keywords. Read close to pseudocode without the verbosity.

**Core insight:** parens around a condition exist only because the body has no opening token. Give
every block an opener and the condition ends where the opener appears (Go and Rust do this with
`{`).

**The rule settled on:**

| Token | Role |
|---|---|
| `:` | Opens a block |
| `;` | Closes **exactly one** `:` — and also separates, so nothing follows it |
| `,` | Separates statements inside a block |
| statement keyword | Also ends the previous statement (§4.1) |

`,` and `;` were chosen for **visual weight**: they come from prose, mark pauses rather than
structure, and readers skim them. Brackets demand matching; the eye stops on them.

Alternatives weighed first: `[ ]` blocks (Rebol/Red, Smalltalk, Factor), Dijkstra's guarded
commands (`->` / `|` / terminator, Erlang), digraph pairs (ALGOL 68), expression-only bodies (ML).
`[ ]` blocks were the initial recommendation; the `: ;` pair won once the stacking problem was
reduced (§3).

---

## 3. Closers and stacking

### 3.1 The problem

Blocks ending together need one closer each — `;;`. Inherent to any bracket scheme; Lisp's `)))` is
the extreme. The earlier `: ;` attempt was abandoned for this.

### 3.2 Rules that thin the stacks

1. **`else` closes the then-block.** No `;` before `else`. `case` likewise closes the previous
   `case`.
2. **Single-statement bodies take no `:` and no `;`.** The body ends at the next `,`, `;` or
   statement keyword *without consuming it* — so a following `;` belongs to the enclosing block.
3. **Optional labeled closers:** `;for`, `;with`, `;fn`. Never required; the parser checks they
   match. (`;:with` was tried and rejected — a `:` after `;` reads as a new opener.)

### 3.3 Accepted, with tooling

`;;` is accepted as the cost of the design. Precedent: Lisp's own rule — *closers are for the
parser, indentation is for humans*; C and Java are the same deal with `}`.

Where it bites, and the mitigations:

| Risk | Mitigation |
|---|---|
| Indentation lies (Apple's 2014 "goto fail") | Indentation-agreement warning, **on by default** — GCC added `-Wmisleading-indentation` (GCC 6) for this |
| Missing `;` reported far away | Named `fn` only at top level, so the parser resyncs; use indentation as a hint in diagnostics (rustc does) |
| Editing nested code | Editor auto-pairs `:;` with the cursor between; a formatter (gofmt-style) sweeps redundant `,` / `;` |
| `,` and `;` differ by one pixel | Formatter re-indents on save |
| Pedantic mode | Suggest a labeled closer past ~2 levels of stacking |

**Evidence gathered.** The base-converter sketch hit `;;` twice: once closing `main` early (caught
only at a stray `;` much later), once correct but with indentation that disagreed. Two out of two —
hence the warning is default, not pedantic. "Lint early" has history: `lint` was written for C in
1978 as a separate tool because the compiler was kept small.

---

## 4. Statements

### 4.1 Keyword-led statements

A keyword ends the previous statement, so `,` is only required before a **non-keyword** statement.
At top level `fn` draws the line, so top-level separators are unnecessary; a stray top-level `,` is
redundant (pedantic) and a stray `;` is an **error** (unbalanced).

**Two keyword classes** — the lexer does not care, the parser checks which it sees:

| Class | Members (so far) | Ends a `do` / single-statement body? |
|---|---|---|
| Statement | `let var set do if else for while match case return with use fn` | Yes |
| Expression | `and or not xor in as give` | No — continues it |

### 4.2 `do`

Marks a single-statement body that is not keyword-led — chiefly calls. Needed because
`if a -b` is ambiguous (`a - b`, or `a` then `-b`), so a condition cannot end on its own before an
expression statement.

```
if not fs.encoded(fs.Encoding.ASCII, f) do sys.exit(1, "...")
```

It is a single-**statement** body, not single-line: newlines are not significant.

### 4.3 `give` and `return`

- `return` — exits the enclosing **function**.
- `give` — yields a value from the **innermost** block. In an if-expression it is the keyword that
  ends the condition, the same job `set` and `do` do.

```
set buf[pos] = if 0 <= d <= 9 give ... else if ... give ... else fatal("Unreachable")
```

`=`-bodied functions are expressions and use `give`, not `return`.

**Never-returning expressions** (`fatal(...)`, `continue`, `exit`) are legal in value position.
Needs a "never" type (Rust `!`, Zig `noreturn`).

### 4.4 `match`

`:` after `match` is **mandatory**. Without it, nested matches have a dangling-`case` problem.
Guards bind the unwrapped value: `case g if g == secret:`.

### 4.5 Dangling else

Single-statement bodies bring back C's dangling else (`if a if b x else y`). Pick: nearest `if`, as
C does, or require `:` on a body that itself contains an `if`. **Open.**

---

## 5. Declarations and mutability

### 5.1 Two axes

| Keyword | Axis | Caller-visible? |
|---|---|---|
| `let` / `var` | the **binding** — can the name be reassigned | No |
| `mut` | the **contents** — can the value be written through | Yes, for references |
| `set` | assignment statement | — |

`let buf mut [1'024]c8 = ['\0', ..]` — immutable binding, mutable contents. This is C's
`T * const` vs `const T *` split, made two keywords.

Because assignment always goes through `set`, `=` never appears inside an expression. Using `=` for
comparison (Pascal, ML) was raised and not adopted; `==` stays for now.

### 5.2 Parameters — always immutable bindings

Leaning: parameters behave like `let`, full stop (Zig, Swift). To mutate, copy: `var v = value`.

- Function type and signature always line up; nothing is **erased** from the signature to get the
  type.
- Swift removed `var` parameters in Swift 3 (SE-0003), partly because readers took `var x` to mean
  caller-visible, confusing it with `inout`.
- Weighed: Rust's `mut x` on parameters, erased from the type. Strongest argument for it is slice
  reseating (`set buf = buf[1..]`), idiomatic in parsers; option 1 does it as `var rest = buf`.
  Taste, not capability.

### 5.3 Shadowing — leaning no

Matches Zig (immutable parameters, no shadowing). Benefit: the original value and its
transformations stay visible side by side — the base-converter bug printed `num` after dividing it
to 0. The usual cost, naming fatigue in transformation chains, is largely absorbed by pipes (§8).

---

## 6. Functions

### 6.1 Two body forms

```
fn is_even(value u32) bool = value % 2 == 0

fn collatz_steps(value u32) u32:
    ...
    return steps;
```

### 6.2 Function types and lambdas

- **Type:** `fn` with no name, no parameter names, no body — `fn(u32) bool`. In type position
  (after `let f`) it stops before `=`.
- **Lambda:** same two body forms — `fn(x u32) u32 = x * 2`, or `fn(x u32) u32: ... ;`.
- **Higher-order:** `fn make_adder(n u32) fn(u32) u32 = fn(x u32) u32 = x + n`.
- **As arguments:** `,` always belongs to the innermost open context.

### 6.3 Rules tightened

- "`fn` only at top level" becomes **named** `fn` only at top level. `fn IDENT` declares; `fn (`
  is a type or lambda, anywhere.
- `(x u32)` is a parameter list, `(u32)` a type list: one identifier is a type, two are name + type.
  Holds only while no type is spelled as two juxtaposed words — generics need delimiters
  (`List[u32]`). See §11 on lookahead.

---

## 7. Types, literals, inference

### 7.1 Basics discussed

`i8..i64`, `u8..u64`, `bool`, `c8`, `c32`, plus `f32` / `f64` and a size type (`usize`). Arrays,
**slices** (pointer + length — what actually gets passed), structs, tagged unions (enums are unions
without payloads), `?T` as sugar for a built-in union. Errors as values (a `Result`-style union or
Zig's `!T`) suggested as the missing item. Pointers: non-null by default, `?*T` nullable.

```
struct Point: x f32, y f32;
union Shape: Circle f32, Rect Point, Empty;
```

### 7.2 Inference — Rust-style, function-local

The sketch's annotations deferred a variable's type until a later use pinned it (`var steps = 0`
resolved to `u32` at `return steps`). That is **Rust's** integer type variable resolved by
unification, not Go's: Go gives `var steps = 0` its default type `int` at the declaration.

| | Go | Rust (the sketch) |
|---|---|---|
| When a literal-initialized variable gets its type | At declaration | At the use that pins it |
| Cost | More annotations | A small constraint solver; errors can surface far away |

Rules needed if kept:

1. **Function-local.** Signatures stay explicit; inference never crosses a function boundary.
2. **A default** for unconstrained numbers (Rust picks `i32`).
3. **Conflict reporting** at the second use, pointing back to the first; literal range checks after
   resolution.

**Sequencing:** local inference and literal typing now-ish (they shape every program); generic
argument inference later, out of the typeset research.

---

## 8. Methods vs pipes

Data-oriented: structs and functions, no methods. Options weighed:

1. **UFCS** (D, Nim) — `x.f(a)` is sugar for `f(x, a)`. Collides with `.` as module access.
2. **Namespace-scoped call syntax** (Zig) — `x.f(a)` resolves to `T.f(x, a)` in the type's
   namespace. No ambiguity, no vtables.
3. **First-argument pipes** (Elixir) — `x |> f(a)` means `f(x, a)`; `_` only when the value goes
   elsewhere. F# pipes into the last argument instead.

**Leaning:** 2 + 3. Odin noted as the "no methods at all" precedent. Pipe spelling open: `|>` reads
better split across lines, `->` / `=>` on one line (`=>` sits close to `>=`).

---

## 9. `with` and Handlers

```
with f = fs.open(path, fs.Mode.ReadOnly):
    with r = io.buffered(f):
        # f is consumed; using it here is an error
        ...;;
```

- **Handler:** a kind of struct (not a subclass — no inheritance) that manages a resource rather
  than being plain data. Python `__enter__` / `__exit__`, C# `IDisposable`, Go `io.Closer`.
- **Bound only by `with`.** Functions may still create and return them (`fs.open`, `io.buffered`).
- **Not copyable; moving consumes.** The inner `with` takes `f`, closes it via `r`, and the outer
  block knows not to close it again. These are **affine types** — Rust's ownership in miniature,
  with lifetimes tracked by visible blocks instead of a borrow checker.
- **Handler-ness spreads:** a struct with a Handler field is a Handler. A vector owns memory, so it
  is a Handler; containers become structs over Handlers.
- **Cleanup is rooted, not absent.** Closing a struct closes its fields — destructor behaviour under
  the hood. "No implicit destruction" holds in the sense that cleanup is always rooted at a visible
  `with`. State this explicitly if adopted.
- **Allocators:** a container's `with` is where its allocator is named (`with v = vec.new(alloc):`).

Still to settle:

| Item | Note |
|---|---|
| Lending | Passing a Handler to a function must not always consume it. A non-escaping lend for the call's duration — Hylo's mutable value semantics, Swift `inout` |
| Errors | `fs.open` can fail; `close` can fail (C's `fclose`). "Maybe a capture" |
| Long-lived resources | A pool in a struct cannot sit in a `with`; likely needs explicit close as an escape hatch |
| Many small containers | A `with` per vector is heavy and adds to `;;` stacks |
| Multiple bindings | `with a = ..., b = ...:` closing in reverse avoids nested stacks |

---

## 10. Smaller items

- **Casts.** `@cast('0', u8) + d` read loud. Infix `as` suggested (matches infix `in`), keeping `@`
  for intrinsics. See §11.
- **Digit separator.** Backtick rejected — breaks Markdown inline code, dead key on many layouts,
  easy to miss. `'` preferred (`1'000'000`, C++14; lexer treats it as a separator only between
  digits). `_` is now taken by the pipe placeholder.
- **Typesets.** `fn foo(x T in Nat, y U in Iterable)` — `in` kept: the same membership relation as
  `for x in range` and `x not in [..]`. `\` rejected (set difference); `<:` is subset, not
  membership; `~` is Go's underlying-type marker. Open: how `T` is introduced — leaning "first
  appearance followed by `in` binds it".
- **Variadics.** Tuples / records, format `{}` indexing into them. Far off. `(x)` vs 1-tuple
  ambiguity noted (Python's `(x,)`).
- **Formatting.** `write` vs `write_fmt`; compiler checks format strings against arguments at
  compile time (Zig, Rust), which would make type tags like `{u}` redundant.
- **Operators.** `and or not xor` for logic, `& | ^ << >> ~` for bits. Fix C's precedence bug
  (`x & 1 == 0`) — bind bitwise tighter than comparison, or require parens across families
  (Carbon). Decide overflow (wrap / trap / trap in debug).
- **Chained comparisons** (`0 <= d <= 9`) — put in the grammar deliberately; C parses `a < b < c`
  differently.
- **`[]` has three jobs** — array literal, indexing, generic arguments. `a[b]` needs the type checker
  in some cases (Go hit this).
- **Imports.** `use: io, rand, string;` falls out of the block rule for free; `use io` per line also
  works.

---

## 11. Drift — flagged, not resolved

| Here | Against | Note |
|---|---|---|
| `:` / `;` blocks, no braces | v1 §4, §4.6 (brace-delimited, "no dangling-else"); `aside-notes-02` §4 (`{ … }` wrapper, *subject to change*) | Reintroduces dangling else (§4.5) |
| `let x i32` | v1 §4 `param`, `let_stmt`; M1 `let x: i32` | `:` is now the block opener |
| Optional types, inference | `aside-notes-02` §4 / §8.6 — type mandatory, "optional only if type inference arrives"; v1 principle 3 (truncated) | This is that trigger, if taken |
| `var` for a mutable binding, `mut` for contents | `aside-notes-02` §5.1 — `mut` was the lean for the mutable *binding* | Also answers §5.4's deferred fork (mutability on binding vs type) — both, as two keywords |
| No shadowing (leaning) | `aside-notes-02` §9 — parked | |
| `(x u32)` vs `(u32)` | v1 §4.5 — one token of lookahead | Telling a parameter list from a type list needs the second token |
| `//` comments in several sketches | v1 §3.3 — `#` comments, `//` was integer division | The guessing game used `#`; the rest did not |
| `/` on integers, `c8` arithmetic (`'0' + d`) | v1 §6.2 | Likely clobbered with the rest of v1's operator rules |
| "Decide whether `%` truncates or floors" (advice given) | v1 §7 — Euclidean, D-014 | Advice missed the prior decision; D-014 is a likely clobber, but the reasoning stands as prior art |
| Infix `as` for casts | D-016, `@cast` planned (v1 §9.1); `aside-notes-02` §5.5 | D-016 likely clobbered |
| Functions without a return type (`convert_to_base`) | v1 principle 2 (truncated) — `void` explicit | |

---

## 12. Open and parked

| Item | When |
|---|---|
| Dangling else rule (§4.5) | When single-statement bodies arrive |
| Default type for unconstrained numbers | With inference |
| Shadowing | Leaning no; record when `var` lands |
| Handler lending, errors, long-lived resources | With references |
| Pipe spelling | Taste; any time |
| Tuples, variadics, format checking | Far off |
| Generics delimiter, typeset binding rule | Out of the typeset research |
| Overflow behaviour, operator precedence across families | When bitwise operators arrive |
| A short EBNF of the rules above | Offered; when wanted |

---

## 13. Conclusions — leanings, not decisions

1. **Blocks:** `:` opens, `;` closes exactly one, `,` separates, statement keywords also separate.
2. **`else` / `case` close the previous arm; single-statement bodies need no `:` / `;`;** optional
   labeled closers `;for`.
3. **`;;` accepted**, with an indentation-agreement warning on by default, auto-pairing and a
   formatter.
4. **`do`** for non-keyword single-statement bodies; **two keyword classes**.
5. **`give`** yields from the innermost block; **`return`** from the function.
6. **`match` requires `:`.**
7. **`let` / `var` for the binding, `mut` for contents, `set` to assign.**
8. **Parameters always immutable; no shadowing** (leaning).
9. **Named `fn` top-level only;** `fn(` is a type or lambda.
10. **Inference function-local, Rust-style;** signatures explicit.
11. **Zig-style dot calls plus first-argument pipes;** no methods.
12. **`with` + non-copyable Handlers** for resources.
13. **`in`** for typeset membership; **`'`** as digit separator.

---

## 14. Assessment record (CLAUDE.md §8.1)

Assessment was not stated during the discussion itself; recorded here.

| Concept | Score | Evidence |
|---|---|---|
| Affine types / move semantics | 6 | Arrived at non-copyable Handlers consumed by a nested `with`, with the outer block invalidated, unprompted and before the name was given. Not yet applied to a differently shaped case (lending to a function call was raised by Claude), nor compared with linear types or borrowing |
| Type inference (local, unification) | 5 | Annotated a correct deferred-resolution scheme by hand, but attributed it to Go; the Go/Rust distinction was supplied, not reached |
| Parser design: delimiters, lookahead, keyword-led statements | 7 | Derived that a keyword is itself a separator, and applied it to a new case — `do` before calls, ending at statement keywords — after seeing only `set` |

**`/ground-up` requests — the programmer's call (§8.3).** Both below 7, both well ahead of need.
Proposed scope for each: **reading only**, no sparring, until the feature is near.

- Affine types — Hylo's mutable value semantics; Rust's ownership chapter.
- Local type inference — Rust's integer type variables vs Go's untyped constants.

Reading to be verified reachable before it is given (§8.4); none is linked here.

---

## 15. Prior art named

Offside rule (Landin, ISWIM); Lisp's closer style; ALGOL 68 bracket pairs; Dijkstra's guarded
commands; Rebol / Red, Smalltalk, Factor blocks; GCC `-Wmisleading-indentation`; `lint` (1978);
gofmt; rustc's unclosed-delimiter heuristics; Swift SE-0003; Zig (parameters, shadowing, dot calls,
`noreturn`, `!T`); Rust (integer type variables, `!`, ownership); Go (untyped constants, `io.Closer`,
`~` in typesets, generics with `[]`); D / Nim UFCS; Elixir / F# pipes; Odin; Python `with`;
C# `using`; Java try-with-resources; Hylo; Swift `inout`; C++14 digit separator; Carbon operator
precedence.
