# D-027 — Block header and buffer are separate allocations

**Status:** Clobbered by D-052 · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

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
