# D-029 — Zero-size allocation requests abort

**Status:** Clobbered by D-052 · **Session:** ## · **Spec:** n/a (implementation)

**Decided.** `arena_alloc(arena, 0)` is a transpiler bug. It reports through `FATAL_PATH_ABORT`
rather than returning. The precondition — `size` must be greater than zero — is documented in
`arena.h`, so it is part of the API contract rather than an implementation quirk.

**Rejected.**

- *Permissive: return the current cursor.* What the code did before this entry, and genuinely
  defensible — the pointer returned is valid, aligned and non-null, which avoids `malloc(0)`'s real
  problem of possibly returning `NULL` and being misread as failure. Rejected because two zero-size
  requests return the *same* address. Two callers each believe they own a distinct object and
  silently share storage, with no crash and nothing for AddressSanitizer to see, since arena memory
  is never freed (STYLE.md §9.2). The failure mode is not the call itself but the next one.
- *Return `nullptr` for a zero-size request*, mirroring what `malloc` is permitted to do. Rejected
  because `arena_alloc`'s contract is that it never returns null and callers therefore do not check
  (STYLE.md §9.6). Adding a single null-returning case reintroduces a check at every call site, to
  serve a condition that is a bug in the caller anyway.
- *Treat it as a diagnostic rather than an assertion.* Rejected on STYLE.md §11's split: a
  diagnostic means the *input program* is wrong. No funC source can cause a zero-size arena request;
  only a defect in the transpiler can.

**Why.** Nothing in milestone 1 has a legitimate reason to request zero bytes. Every way the
request can arise is a symptom of something else — a node count that came out zero, a length that
underflowed, a `count * sizeof(...)` where `count` was empty. Aborting turns all of those into a
stack trace at the point of the mistake instead of a shared pointer discovered three phases later.
Strictness is also cheap here in a way it would not be in a library: every caller is internal and
known.

**Consequences.**

- `arena.h` carries the precondition; a caller does not have to read `arena.c` to learn it.
- The abort path is currently unverified. The in-process unit suite cannot test a path that ends the
  process, and a process-per-case driver does not exist yet — recorded in `PROJECT.md`'s
  *Deliberately incomplete* table rather than left implicit.
- This is the first `FATAL_PATH_ABORT` reachable from a caller's arguments rather than from an
  internal invariant, which makes the missing death-test harness concrete rather than theoretical.

**Revisit if.** A caller appears with a legitimate zero-size request — a node type with a genuinely
empty child array, where allocating zero elements is meaningful rather than mistaken. At that point
permissive-and-unique becomes the better contract, and the aliasing problem has to be solved rather
than avoided.

**Reference.** STYLE.md §11 (assertions versus diagnostics); §9.6 (allocation failure is not
propagated).
