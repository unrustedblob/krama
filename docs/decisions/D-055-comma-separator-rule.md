# D-055 — `,` is required before a non-keyword statement and an error before a keyword

**Status:** Decided · **Session:** 25 · **Spec:** none yet — `,` is not an M1 token

**Decided.** When `,` arrives, it separates statements only where the next statement is not
keyword-led. Before a keyword it is an error, not an optional extra. M1's statements are all
keyword-led, so `,` is not in M1; in M1 source it is an unknown character (D-051).

**Rejected.**

- *`,` optional before a keyword.* Lets a grammar rule exist ahead of need. Rejected: two valid
  spellings of one program is permissive, below where a construct starts (D-049, principle 4).
- *`,` in M1 anyway.* Rejected: nothing in M1 needs it, and its later arrival is purely additive.

**Why.** A keyword already ends the previous statement, so a `,` before one says nothing. One
spelling per program.

**Consequences.**

- `fn main() i32: let x i32 = 10 return x;` is valid on one line.
- `aside-notes-05` §4.1's "a stray top-level `,` is merely pedantic" is overruled.

**Revisit if.** A non-keyword statement arrives — then the rule is first exercised.

**Reference.** `aside-notes-05` §4.1, `krama-notes-25` §1. Go's unused imports as an error, the
same posture towards redundancy.
