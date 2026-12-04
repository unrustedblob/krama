# D-054 — Blocks open with `:` and close with `;`; a type follows its name directly

**Status:** Decided · **Session:** 25 · **Spec:** v2 (M1)

**Decided.** `:` opens a block and `;` closes exactly one `:`. A type follows the name it annotates
with no separator: `let x i32 = 10`. Newlines carry no meaning. M1's whole program:

```
fn main() i32:
    let x i32 = 10
    return x;
```

**Rejected.**

- *Braces* (v1, and `aside-notes-02`'s `fn main(): i32 { … }`, marked subject to change). Rejected
  for the lighter `:` / `;` pair from `aside-notes-05`: every block gets an opener, so later
  conditions need no parentheses.
- *`name: type`*. Rejected: `:` now opens blocks, and one token with two jobs is a lookahead problem
  waiting to happen.
- *Significant indentation* (the offside rule). Rejected: `aside-notes-05`'s goal is no significant
  whitespace or newlines.

**Why.** A block opener ends whatever precedes it, which is what lets keyword-led statements and
conditions stand without extra punctuation.

**Consequences.**

- Blocks ending together stack closers (`;;`). Accepted as the design's cost when nesting arrives.
- `aside-notes-05`'s permissive leanings — optional labelled closers, single-statement bodies,
  indentation as a warning — are drift, re-graded to dogmatic when each construct arrives
  (`krama-notes-25` §4).

**Revisit if.** Misplaced `;` errors become common in the corpus once nesting exists.

**Reference.** `aside-notes-05` §2–§3, `krama-notes-25` §1. Lisp's "closers are for the parser,
indentation is for humans".
