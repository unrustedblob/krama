# D-063 — An M1 program is the fixed header `fn main() i32:` around its body

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1)

**Decided.**

- An M1 program is `fn main() i32:`, a body, and the `;` that closes it. Only whitespace may come
  before `fn` or after the closing `;`. The header is matched as tokens, so it may share a line
  with the body.
- The header is a stub: it exists because the emitted C needs somewhere to land. Nothing in it is
  checked beyond the tokens themselves.
- `main` is not reserved. `let main i32 = 1` is valid.
- An empty file, or one that is only whitespace, is an error: the parser expects `fn` and finds the
  end of input.

**Rejected.**

- *A bare `let x i32 = 10` program, wrapped in `main` by the emitter.* Rejected: once functions
  arrive, top-level statements would either remain a second way to write a program, or be removed,
  breaking every M1 program. C# 9's top-level statements and Swift's `main.swift` live with that.
- *`main` as a keyword.* Rejected: it is no keyword in C, Go, Rust or Zig, and its meaning is
  deferred.
- *An empty file exiting 0 with a message.* Rejected: accepting it now and rejecting it later would
  be a tightening; exit 0 promises C was produced; and it would be Krama's first warning.

**Why.** A fixed header is purely additive towards real functions: the general `fn NAME(…)` form
will contain M1's line as one case.

**Consequences.**

- The header emits `int main(void)` (D-065).
- `fn foo() i32:` is a syntax error in M1. Its fixture flips to a different error when functions
  arrive (D-051).
- What a function is, what `main` means as an entry point, and which phase rejects a missing `main`
  are all deferred.

**Revisit if.** The first milestone with a second function.

**Reference.** GCC's `-pedantic` warning on an empty translation unit; Go's "expected 'package'".
