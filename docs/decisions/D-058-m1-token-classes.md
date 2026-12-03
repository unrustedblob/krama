# D-058 — M1's token classes, with `i32` a reserved type token

**Status:** Decided · **Session:** 25 · **Spec:** v2 (M1)

**Decided.** M1's tokens fall into five classes, plus end-of-input:

| Class | M1 members |
|---|---|
| KEYWORD | `fn` `let` `return` |
| TYPE | `i32` |
| IDENT | every other identifier-shaped word |
| LITERAL | an integer literal (D-061) |
| PUNCT | `(` `)` `:` `=` `;` |

The lexer scans a whole identifier-shaped word, then classifies it against its table. A type
position accepts only TYPE in M1. Punctuation kinds name the character, never a role.

**Rejected.**

- *`i32` as a predeclared identifier, checked after parsing* (Go, Zig, Pascal). Rejected: a TYPE
  class lets the parser reject `let i32 i32 = 1` by position, from a list kept only in the lexer.
- *A reserved-name list inside the parser.* Rejected: a second copy of the lexer's knowledge, two
  lists that must agree.
- *Role-named punctuation* ("block open"). Rejected: a role depends on position, which is the
  parser's to assign.

**Why.** Every M1 declaration is announced by a keyword, so the parser never needs to know what a
name denotes, only where it stands — Krama needs no lexer hack.

**Consequences.**

- `| IDENT` joins type position when user-defined types arrive, additively.
- The guarantee holds only while every type sits in a keyword-announced slot; the first construct
  that puts a type elsewhere reopens it.

**Revisit if.** A type appears outside a keyword-announced slot.

**Reference.** `krama-notes-25` §1. C's lexer hack as the cautionary tale; chibicc's single punct
kind.
