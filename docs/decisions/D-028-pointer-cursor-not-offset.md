# D-028 — Pointer cursor with a `size_t` companion, not an offset

**Status:** Clobbered by D-052 · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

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
