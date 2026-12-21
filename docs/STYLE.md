# Krama — C Coding Standards

**Version:** 1.13 · **Date:** 2026-12-21
**Status:** Living. A rule enters with the first code that needs it (D-073).
**Target standard:** C23 (`-std=c23`, pinned)

Rules only. Rationale for individual decisions lives in `docs/decisions/`; language rules live in
`spec/krama-spec-v2.md`.

These rules govern the C in this repository. Python, used only for test and doc tooling, is covered
by its own row in §13 and nowhere else.

This document holds formatting, the reservations the C standard and POSIX make, and the conventions
the code in the tree exercises — nothing ahead of it. Anything not written here is undecided: raise
it rather than inventing a convention (§13).

Section numbers are stable. A gap is a rule removed in 1.12; version 1.11 in git still holds it.

---

## 1. Formatting

Enforced by `.clang-format`. Do not hand-format against it.

| | |
|---|---|
| Indent | 8 spaces, never tabs |
| Column limit | 100 |
| Braces | Linux, same line, except function definitions |
| Single-statement bodies | Always braced |
| `case` labels | Not indented relative to `switch` |
| Pointer | `char *p` — bound to the declarator |
| `const` | West: `const char *p` |
| Alignment of consecutive declarations | Off |

Run `make fmt` before committing. Never commit a file clang-format would change.

---

## 2. Naming

| Kind | Style | Example |
|---|---|---|
| Enum tags | `PascalCase` | `enum KRMExitStatus` |
| Functions | `snake_case` | `exit_codes_dump` |
| Variables and parameters | `snake_case` | `exit_status`, `file_sz`, `msg` |
| Enum members | `SCREAMING_SNAKE`, prefixed | `KRM_EXIT_SUCCESS`, `KRM_EXIT_ERR_USAGE` |
| Macros | `SCREAMING_SNAKE`, prefixed in a header (§2.6) | `KRAMA_EXIT_CODES_H` |

### 2.1 Rules

- **Length tracks scope.** A three-line scope wants `i`, `p`, `n`. Anything crossing a function
  boundary must explain itself. Long names in tight scopes are noise.
- **Use word separation.** Every word boundary gets an underscore, including inside an abbreviation:
  `file_sz`, not `filesz`. Abbreviating shortens a word; it does not remove the boundary. Approved
  short forms are in §2.4.
- **Contrast is a naming property.** Where two names in one scope hold the same kind of value, they
  differ in the dimension that distinguishes them and are identical everywhere else. `file_sz` and
  `read_sz` are one word apart, and that word is the whole difference.
- **Never end an identifier with `_t`.** POSIX reserves that suffix.
- **Never begin an identifier with `_`.** Reserved for the implementation.

### 2.2 Case in prefixes

**`Krama` in prose. `krama` in code.** Identifiers, paths and the file extension are lowercase;
running text uses the capitalized form. A macro takes the uppercase form §2 gives it:
`KRAMA_EXIT_CODES_H`.

### 2.3 No `typedef` on enums

Write `enum KRMExitStatus`, not a typedef'd `KRMExitStatus`. The keyword at the use site says it
is a compound type.

### 2.4 Approved abbreviations

An abbreviation is a word, not a compression. Shorten a word to the form the codebase already uses
everywhere, or write it out — never truncate ad hoc at the point of use.

This table records the short forms the code uses, and grows as code adds them; adding one is a
small change and a welcome one. Not every short name belongs here: a name kept short because its
scope is short (§2.1) is a variable name, not an abbreviation.

**Suffixes.** A measurement's units are part of its name.

| Suffix | Means | Example |
|---|---|---|
| `_sz` | size in **bytes** | `file_sz`, `read_sz` |

**Bare short forms.** Accepted as written. Each may also end a compound name: `box_msg`,
`resolve_arg`.

| Form | Means |
|---|---|
| `buf` | buffer |
| `fp` | `FILE *` stream |
| `msg` | message text |
| `arg` / `args` | one argument / the arguments as a whole, such as a `va_list` |
| `err` | error |
| `impl` | implementation |
| `str` | string |

The tables list each form in lowercase, and it applies in any case: `str` also covers `STR`.

### 2.5 Identifiers do not appear in user-facing text

A diagnostic names the thing, not the variable holding it. `"could not open input file"`, never
`"fp could not be opened"`. Identifiers are an implementation detail, and a rename should not be
able to change what a user reads.

### 2.6 Macros in headers carry `KRAMA_`

Every macro defined in a header is named `KRAMA_…`, include guards included (§3.3). A header's
macros reach every file that includes it, and an object-like macro silently rewrites any later
identifier with its spelling.

One exception: `X`, the expansion macro of an X-macro list, defined and removed with `#undef`
inside the header. See D-081.

---

## 3. Files and headers

### 3.1 Project layout

```
README.md          project overview
PROJECT.md         current state and work log
CLAUDE.md          assistant interaction rules — see D-023, D-043
Makefile
ruff.toml          Python lint and format settings — see §13
src/               all sources and headers, flat
tests/             .krm / .expected pairs and the driver
spec/              language and transpiler specification
docs/              discussion notes, decisions, reviews, quick-ref, STYLE.md, COMMITS.md
tools/             scripts supporting the docs and build — stdlib only
learn/             the /ground-up track: topic and packet folders, README.md ledger — see D-042
build/             object files and binaries — gitignored
```

`spec/` is kept separate from `docs/` deliberately: the spec is normative, the notes are the record
of how it got that way. When the spec loses context, the notes supply it.

`tools/` scripts use the Python standard library only — no virtualenv, no dependency file, nothing
to bootstrap on a fresh clone. Same reasoning as the zero-dependency test suite.

C under `learn/` follows this document like any other C in the repository (D-042). Each exercise
builds on its own, with the §12 flags; the Makefile's gate never builds anything under `learn/`.
Where a rule means nothing in a sparring program — a `KRAMA_` guard on a header that is not a Krama
module, say — raise it as an amendment here rather than skipping it.

Flat `src/` with headers beside their sources. The `include/` versus `src/` split exists for
libraries that install public headers; kramac is a binary with no public API, so there is nothing to
separate. One `-Isrc` covers it.

Objects build out of tree into `build/`, so `src/` stays free of artefacts and `make clean` is
`rm -rf build`.

### 3.2 Module layout

A module is a header, with a `.c` beside it when it has code: `exit_codes.h` and
`exit_codes.c`. A `.c` gets a header only when another translation unit needs something from
it — not for symmetry. `main.c` has no header.

**No project-wide umbrella header.** Each file includes exactly what it uses.

### 3.3 Include guards

Traditional guards, not `#pragma once`.

```c
#ifndef KRAMA_EXIT_CODES_H
#define KRAMA_EXIT_CODES_H
// ...
#endif // KRAMA_EXIT_CODES_H
```

Name is `KRAMA_<MODULE>_H`. No leading underscore. Comment the `#endif` with the macro name.

### 3.4 Headers are self-contained

Every header compiles standalone: it includes what it uses and forward-declares what it needs. No
header may depend on the includer having included something first.

### 3.5 Include order in `.c` files

```c
#include "exit_codes.h"     // this file's own header, first

#include <stdio.h>          // C standard and POSIX headers
#include <stdlib.h>
```

Project headers come last, in a group of their own: `main.c` includes `exit_codes.h` after its
system headers.

Own header first is a self-test for §3.4. Blank line between groups; `clang-format` sorts within
groups but will not move entries between them.

A feature-test macro, where one is needed, comes before every include: `main.c`'s
`_POSIX_C_SOURCE` (D-038).

---

## 5. Types

### 5.1 Selection

Use the type that says what the value **is**.

| Use | For |
|---|---|
| `size_t` | Sizes, counts, indices, results of `sizeof` and `strlen` |
| `int` | `main`'s return, and C library returns passed straight through |
| `char` | Only for C string data (`const char *`). Never for arithmetic |

### 5.5 Casts

Every cast is a place the compiler was overruled.

- No cast without a reason that could be stated out loud.
- Comment any narrowing cast with why the discarded bits do not matter.

---

## 6. Structs

### 6.1 Initialization

**1. Initialize at declaration when a meaningful value exists.** The common case.

**2. When no meaningful value exists yet, move the declaration** to the point where one does.
Declare as late as scope allows.

**Never initialize merely to silence an uninitialized warning.** `-Wmaybe-uninitialized` performs
real flow analysis; writing `= {0}` or `= nullptr` to quiet it replaces a compile-time error with a
silent zero-valued or null-dereference bug. If the warning fires, either the logic has a hole or the
declaration is in the wrong place. Fix that instead.

---

## 7. Enums

### 7.1 Enums, not `#define`

Closed sets of related values are enums: `enum KRMExitStatus`. `#define` constants are textual,
unscoped, untyped, and invisible in a debugger. This is a rule about naming values, not about
macros generally — see §8.4.

A value of an enum is held in the enum type, never `int`:

```c
static const char *exit_codes_to_str_(enum KRMExitStatus exit_code);   // yes
static const char *exit_codes_to_str_(int exit_code);                  // no — discards the type
```

One exception: the value `main` returns is an `int` (§5.1), even while it holds an enumerator.

---

## 8. Functions

### 8.1 Prototypes

- Parameter names in prototypes, matching the definition. They are documentation.
- Pointer parameters to data the function does not modify are `const`.
- Use C23 attributes, not compiler extensions: `[[noreturn]]`, not `_Noreturn`, not
  `__attribute__((...))`.

### 8.4 Macros

Macros are permitted for the work only a macro can do:

- Include guards and conditional compilation (§3.3).
- Stringification. `#` has no functional equivalent.
- Capturing the call site. `__FILE__`, `__LINE__` and `__func__` expand where they are written, so a
  helper that reports its *caller's* position cannot be a function.
- A value the preprocessor or a system header must read: a feature-test macro (§3.5).
- One list expanded several ways: an X-macro list, which keeps an enum, its names and its
  compile-time checks in step (D-079). Token pasting (`##`) that builds the names inside such a
  list belongs to this job.

A macro doing one of these says which, in a comment. A macro that cannot name one should have been a
function.

When writing one: parenthesise the body and every parameter use; evaluate each parameter exactly
once, or state in the comment that it does not. `SCREAMING_SNAKE` (§2) is what tells the call site
it is not a function — do not spend that signal on a macro that had no need of it.

See D-022.

---

## 9. Memory

### 9.1 Cleanup on failure

Where several acquisitions in one function can each fail, use a **`goto` cleanup ladder**: labels in
reverse order of acquisition, each falling through to the next, so every failure path unwinds
exactly what succeeded. This is the one accepted use of `goto` in this codebase.

### 9.6 Out of memory

`malloc` returning NULL is neither an input error nor an assertion (§11) — the input is fine and the
transpiler is fine. It is a third category: **environment failure**.

Print to `stderr` and exit with `KRM_EXIT_ERR_OOM`. Not `abort()` — there is no bug to inspect in a
core dump.

---

## 10. Comments

### 10.1 The default is no comment

Code should speak. A comment that restates what the code plainly does is noise, and worse, it rots
independently of the code it describes.

```c
// loop over the tokens          <- no. The for loop says this.
for (size_t i = 0; i < n; i++)
```

A comment earns its place when it closes a **logic gap** — something a reader cannot recover from
the code:

- **Why** this approach and not the obvious one.
- **Why** something that looks wrong is correct.
- An invariant the code depends on but does not state.
- A reference to the decision that produced it: `// See D-035 for why 1 is skipped`.

Prior art: the Hare compiler.

### 10.2 Style

- **`//` everywhere**, in both source and headers.
- **Doc comments are plain prose** above the declaration, in the header. No Doxygen markup, no
  `@param`, no `@return`. Restating a parameter's name is the same failure as §10.1's loop comment.
- clangd surfaces the preceding comment on hover with no markup and no configuration. The editor is
  the documentation viewer.
- **Every `.c` and `.h` opens with a one- or two-line file comment** naming what the module is. This
  is the one comment always worth writing, because it cannot be inferred from any single
  declaration.

### 10.4 Markers

Exactly two, and no others. A larger vocabulary is one nobody distinguishes.

| Marker | Means |
|---|---|
| `// TODO(ref): ...` | Work deliberately deferred |
| `// NOTE: ...` | Something a reader needs that the code cannot say |

Both are permitted in committed code and are not review findings.

A committed `TODO` should reference a decision ID or a milestone —
`// TODO(D-021): intern once the symbol table exists` is a plan; `// TODO: fix this` is a wish, and
will still be there in a year.

---

## 11. Assertions versus environment failures

Two failures. Never substitute one for the other. Each is written where it occurs, with no shared
failure module (D-080).

| | Environment failure | Assertion |
|---|---|---|
| Means | Something outside kramac failed — memory, a file, a system call | kramac itself is wrong |
| Response | Message to `stderr`, `exit` with its class | File, function, line and value to `stderr`, `abort()` |

Diagnostics — the input program is wrong — join this table when the lexer brings the sink (D-033).

---

## 12. Compiler-enforced rules

These warnings are errors (`-Werror`).

| Flag | Enforces |
|---|---|
| `-std=c23` | Pinned language standard — never left to the compiler default |
| `-Wall -Wextra` | Baseline |
| `-Wpedantic` | §8.1 — compiler extensions where ISO C has a standard spelling |
| `-Wmissing-prototypes` | A non-static function without a visible prototype |
| `-Wstrict-prototypes` | `f()` instead of `f(void)`. Weakened under C23; kept for style |
| `-Wsign-compare` | Signed/unsigned comparison |
| `-Wswitch` | Unhandled enum case (implied by `-Wall`) |
| `-Wconversion` | §5.5 — implicit narrowing |
| `-Wshadow` | Shadowed declarations |
| `-Wvla` | Variable-length arrays |
| `-Wmaybe-uninitialized` | §6.1 — read before assignment. GCC |
| `-Wfree-nonheap-object` | Freeing something that was not allocated. GCC |
| `-Wformat-signedness` | A format specifier whose signedness disagrees with its argument. GCC |

`make check` runs `fmt_check`, `all` and `san_build`: the format gate, the build, and the sanitized
build (`-fsanitize=address,undefined -fno-sanitize-recover=undefined`). It does not yet run the
harness or the sanitized binary.

---

## 13. Deferred

Anything not written in this document is undecided. It is settled when the first code needs it, not
before — raise it rather than inventing a convention on the spot (D-073).

| Item | Settled so far |
|---|---|
| Python conventions — the test driver (`tests/harness/kramat.py`) and `tools/` scripts | Python 3.13 (`D-040`), standard library only (`D-037`), invoked as `python3`. Module names are short and lowercase (PEP 8), never `test_*.py` or `*_test.py`, which pytest collects. Formatted and linted with ruff, run by the author, under the repository's `ruff.toml`: ruff's defaults except a 100-column line, a Python 3.13 target, and the extensionless hooks under `tools/hooks/` included. The repository file takes precedence over any user-level ruff config, so every clone checks to the same settings. **Not part of `make check`:** the gate checks the C of kramac; the harness's correctness is in the gate because `make check` runs it, its style is not. **Revisit** if ruff's defaults change the formatting, or if Python formatting is ever wanted in the gate. |

---

## 14. Review checklist

Quick pass before requesting review.

- [ ] `make fmt` produces no changes
- [ ] Builds clean under §12 flags
- [ ] Every header compiles standalone; own header included first in its `.c`
- [ ] No identifier ending `_t` or beginning `_`
- [ ] Every short form in an identifier appears in the §2.4 table
- [ ] Every macro defined in a header is prefixed `KRAMA_`, except `X`
- [ ] Same-kind values in one scope are named contrastively
- [ ] No identifier names appear in user-facing text
- [ ] `size_t` for sizes, counts and indices
- [ ] Closed sets of values are enums, not `#define`
- [ ] No unexplained casts; narrowing casts say why the lost bits do not matter
- [ ] Nothing initialized solely to silence an uninitialized warning
- [ ] Assertions guard kramac's own invariants only
- [ ] No comment restates what the code already says
- [ ] Every file opens with a one-line module comment
- [ ] Every macro names, in a comment, which of the §8.4 jobs it does
- [ ] Every committed TODO references a decision ID or milestone
