# D-021 — String interning for identifiers

**Status:** Deferred · **Session:** 07 · **Spec:** n/a (implementation)

**Deferred.** Milestone 1 keeps identifiers as `{ptr, len}` slices into the source buffer (D-004).
No intern pool.

**The question.** Should each unique identifier spelling get one canonical allocation, so that
comparing two identifiers is pointer equality rather than length-plus-`memcmp`?

**Rejected as a motivation.** Interning *keywords* up front to replace scan-time keyword
recognition. Spec §3.3 post-filters `IDENT` against 8 keywords — a length check and a handful of
`memcmp`s. Interning performs equivalent work under a different name, and the real win in that path
is already captured: once keywords are distinct `TokenKind` values, the parser compares integers.

**Why it will be worth doing later.**
- **Symbol lookup becomes pointer comparison.** The type checker resolves every `VarRef` against a
  scope; interned, that is `a == b`. With nested scopes, functions, and struct fields this is the
  checker's hot path.
- **Uniqueness becomes a structural invariant**, not a discipline. Tables keyed on names get a
  free perfect hash — the pointer itself.
- **Names acquire a home for attached data.** `is_keyword`, later `is_builtin`, a precomputed hash,
  and a cached mangled name all live on the entry. Range predicates over the token enum do not
  scale past keywords: `@print` / `@cast` / `@sizeof` are not a contiguous range of anything.

**Revisit when.** The type checker gains a real symbol table with nested scopes. That is the point
at which pointer-equality lookup stops being theoretical.

**Consequences when adopted.**
- Partially supersedes D-004. Slices remain — spans need them — but *identity* moves to the pool.
- **Spans must stay on the token, not on the interned entry.** One entry for `x`, but the `x` on
  line 4 and the `x` on line 9 need different spans. Easy to conflate.
- The arena (D-003) is the right substrate: interned strings never die. Hash buckets are the
  growable part and stay separately allocated.
- Adds a hash table and one allocation per unique spelling — structure the current design does not
  have.

**Target design.** Clang's `IdentifierTable`: one entry per unique spelling, keywords pre-populated
with their token kind stored on the entry, so scanning becomes "intern, then read the kind off the
result" with no separate keyword check at all. The argument for interning is not that it is faster
than what milestone 1 does — it is that it collapses two lookups into one.

**Reference.** *Crafting Interpreters* ch. 20, closing section (clox interns every string).
Clang Internals Manual, Lexer and Preprocessor Library. Lisp symbols / obarray as the idea in its
original form.
