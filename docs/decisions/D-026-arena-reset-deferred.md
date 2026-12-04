# D-026 — `arena_reset` deferred past milestone 2

**Status:** Clobbered by D-052 · **Session:** ## · **Spec:** n/a (implementation) — refines D-003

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
