# Krama — Language and Transpiler Specification, v2

**Version:** 2.1 · **Milestone:** 1 · **Status:** Draft · **Date:** 2026-12-20
**Supersedes:** `krama-spec-v1.md`, which stays in the repository, frozen and `[obsolete]` (D-048).

> This is the reference document. Where it disagrees with the discussion notes, this document wins.
> It describes only what is built or decided for the current milestone, and grows one milestone at a
> time (D-048, D-051). Why each rule is what it is lives in `docs/decisions/`.

The specification has two parts (D-068). **Part I** is the language: what a Krama program is and
what C it means. **Part II** is the transpiler: how `kramac` is invoked, what it reports, and how
it is tested. Open items are in §11.

---

# Part I — The language

## 1. Overview

Krama is a small, statically typed language that transpiles to C. A milestone-1 program is a single
fixed function header around immutable bindings and a `return`:

```
fn main() i32:
    let x i32 = 10
    return x;
```

### 1.1 Language principles

What Krama is (D-049). Grown only as milestones earn entries.

1. **Statically typed.**

---

## 2. Source text

- A source file is a sequence of ASCII bytes. Any byte above 127 is a lexical error (D-062).
- Whitespace is space (`0x20`), tab (`0x09`) and line feed (`0x0A`). Carriage return and every other
  control byte are lexical errors; CRLF line endings are rejected.
- A non-empty source file ends with a line feed. A missing final line feed is a lexical error.
- Line breaks carry no meaning. Whitespace separates tokens and is otherwise discarded.

---

## 3. Lexical grammar

### 3.1 Tokens

```
word        = ( letter | "_" ) { letter | digit | "_" } ;
number      = digit { letter | digit | "_" } ;

KEYWORD     = "fn" | "let" | "return" ;
TYPE        = "i32" ;
IDENT       = word that is neither a KEYWORD nor a TYPE ;
INT_LIT     = "0" | nonzero { digit } ;
PUNCT       = "(" | ")" | ":" | "=" | ";" ;

letter      = "a".."z" | "A".."Z" ;
digit       = "0".."9" ;
nonzero     = "1".."9" ;
```

### 3.2 Scanning rules

- **Maximal munch.** The scanner takes the longest `word` or `number` it can, then classifies it.
- **Words are classified by table** (D-058). A `word` that matches a KEYWORD or TYPE spelling is
  that token; any other `word` is an IDENT. So `letx` is one IDENT, and `i32` is never an IDENT.
- **Identifiers** follow C's rule: a letter or `_`, then letters, digits or `_` (D-059). `x`, `x1`,
  `_x` and `_9x` are identifiers.
- **A `number` must be an `INT_LIT`.** A `number` with a leading zero (`010`) or with letters or `_`
  attached (`2x`, `2u`, `1_000`) is a lexical error — one malformed literal, not a literal followed
  by a name (D-061).
- **Any other character is unknown**, and a lexical error. This includes `,`, `#`, `{`, `@`, every
  operator character, and every printable character no token uses (D-051, D-055, D-057).
- **Every token carries a span**: line, column and byte offset.

### 3.3 Literal typing

An `INT_LIT` has type `i32`.

---

## 4. Syntactic grammar

```
program     = header body ";" EOF ;
header      = "fn" IDENT "(" ")" TYPE ":" ;      (* IDENT must be "main"; TYPE must be "i32" *)
body        = { let_stmt } return_stmt ;
let_stmt    = "let" IDENT TYPE "=" INT_LIT ;
return_stmt = "return" ( INT_LIT | IDENT ) ;
```

### 4.1 Rules

- **The header is a fixed stub** (D-063). It is the token sequence `fn` `main` `(` `)` `i32` `:` and
  nothing else; any other name or type in it is a syntax error. Nothing in it is checked beyond the
  tokens themselves.
- **`:` opens a block and `;` closes exactly one `:`** (D-054). In M1 the only block is the body,
  and the `;` after `return_stmt` closes it.
- **Statements are keyword-led.** A keyword ends the statement before it; M1 has no separator token
  (D-055).
- **Only whitespace may come before `fn` or after the closing `;`.**
- **An empty file**, or one that is only whitespace, is a syntax error: the parser expects `fn` and
  finds the end of input (D-063).
- **A type position accepts only a TYPE token** (D-058). `let i32 i32 = 1` is a syntax error.
- The grammar needs **one token of lookahead** throughout.

### 4.2 Properties guaranteed by the grammar

- Every `let` has a type and an initializer (D-053).
- Every program ends in exactly one `return`, last in the body.

---

## 5. Types

| Krama | Emitted C | Definition |
|---|---|---|
| `i32` | `int32_t` | 32-bit two's complement signed integer |

`i32` is the only type in M1.

---

## 6. Bindings and names

- **`let NAME TYPE = INIT`** declares an immutable binding (D-053). M1 has no mutable form and no
  assignment.
- **A name read must be declared.** The `IDENT` in a `return_stmt` must name a binding declared by
  an earlier `let` in the body (D-064).
- **Every binding must be read.** A binding never read is an error (D-064).
- **A name is declared at most once.** A second `let` of the same name is an error (D-064).
- **Names are not reserved beyond KEYWORD and TYPE.** `let main i32 = 1` is valid.
- The type of an `INT_LIT` initializer is `i32`, and must match the declared type. In M1 the two can
  only agree.

These checks run after parsing, in a checker phase: only name resolution can see them.

---

## 7. Errors

| Class | Raised for | Phase |
|---|---|---|
| Lexical | §2 and §3 violations | Lexer |
| Syntax | §4 violations | Parser |
| Name | §6 violations | Checker |

- Each phase rejects what it is the first able to see (D-051).
- The lexer stops at the first lexical error (D-034).
- A program with any error produces no C.

---

## 8. Translation to C

### 8.1 Emitted program

A valid program translates as follows (D-060, D-065):

| Krama | Emitted C |
|---|---|
| (always) | `#include <stdint.h>` |
| `fn main() i32:` … `;` | `int main(void) {` … `}` |
| `let NAME i32 = LIT` | `const int32_t krmc_NAME = LIT;` |
| `return LIT` | `return LIT;` |
| `return NAME` | `return krmc_NAME;` |

The reference example translates to the following. The layout shown is illustrative; only the
characters that survive formatting are the contract (§8.4).

```c
#include <stdint.h>

int main(void) {
    const int32_t krmc_x = 10;
    return krmc_x;
}
```

### 8.2 Names

- Every Krama identifier is emitted as `krmc_` followed by the name verbatim (D-060). The mapping is
  fixed, so the same source always emits the same C.
- `main` in the header is not a Krama name; it is emitted as C's `main`.
- `KRM_` and `KRMC_` are not used for Krama names: `KRM_` belongs to the runtime, `KRMC_` is
  reserved.

### 8.3 The exit status

`main` returns C's `int`. An `i32` passes through it unchanged; the operating system keeps only the
low 8 bits of an exit status, so a program returning `300` exits with status `44`. Krama inherits
this behaviour.

### 8.4 Conformance of the emitted C

The emitted C must compile, unchanged, under each of `-std=c99`, `-std=c11`, `-std=c17` and
`-std=c23` with `-pedantic-errors`, using both GCC and Clang at the toolchain floor (D-065, D-066,
D-067). C99 is the floor; it rises only by a decision naming the construct that forced it.

Emitted C is compared against its expected file after both are passed through clang-format-19
with the repository's `.clang-format`. The two must then match byte for byte: the same characters
and the same whitespace. The emitter's own layout is not part of the contract.

---

# Part II — The transpiler

## 9. Invocation

- `kramac` has two valid command lines; any other is a usage error:
  - `kramac <file>` — `<file>` is the path of a source file.
  - `kramac --dump-exit-codes` — writes the exit-code table to standard output and exits `0`. One
    line per exit class: its value, a space, and its name, in ascending order of value (D-075).
- Options follow the Utility Syntax Guidelines of POSIX.1-2008, Base Definitions §12.2 (D-078),
  with these deviations:
  - **Guideline 3:** options are long only, spelled `--name`. There are no short options.
  - **Guideline 10:** `--` is not recognized; it is a usage error.
  - **Guideline 13:** `-` is not recognized; it is a usage error.
- Options take no option-arguments. Any other argument that begins with `-` is a usage error. A file
  whose name begins with `-` is named with a path, as in `./-x.krm`.
- It exits with a status from a small owned set: `0` is success, `1` is never used (it is reserved
  for sanitizer failures), and every other class is numbered from `2` upward (D-035). The set's
  header is the binary's public contract. A usage error exits `KRM_EXIT_ERR_USAGE`.

The lexer, parser, checker and emitter join this part as their code lands (D-068).

---

## 10. Testing

- **The corpus** is a set of `.krm` sources with their expected outputs, described by one manifest
  per stage (D-036).
- **The driver** is a Python script using only the standard library, on Python 3.13 or newer
  (D-037, D-040). Building `kramac` needs no interpreter.
- **A valid case** passes when its emitted C matches the expected file (§8.4) and compiles under
  every standard and compiler §8.4 names.
- **A rejected case** passes when `kramac` exits with the expected class, named symbolically in
  the manifest, never by number (D-035, D-036). Checking its diagnostic waits on §11, item 3.
- **A sanitized build** (`-fsanitize=address,undefined`) runs the same corpus. A sanitizer failure
  exits `1`, which no class uses.
- The whole corpus reruns every milestone; a case whose expectation flips is the corpus reporting
  that the language moved (D-050, D-051).

---

## 11. Open items

| # | Item | Notes |
|---|---|---|
| 1 | Where the emitted C goes | A file in an output folder. The folder's name, where it sits, its file names, and what happens to old output are decided during implementation |
| 2 | The exit class for a rejected program | D-035 adds a compile-error class "when there is something to reject"; M1 now rejects programs |
| 3 | Diagnostic format | What an error message contains (path, line, column, text). `krama-notes-11`'s format is stale |
| 4 | Stopping in the parser and checker | D-034 covers the lexer only |
| 5 | Integer literals out of `i32` range | Parked until kramac transpiles |
| 6 | `#line` directives | Not emitted in M1; arrive when diagnostics need to point into `.krm` source |
