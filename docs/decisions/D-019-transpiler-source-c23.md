# D-019 — Transpiler source targets C23

**Status:** Decided · **Session:** 07 · **Spec:** n/a (implementation, not language)

**Decided.** The transpiler is compiled with `-std=c23`, pinned explicitly in the Makefile.

**Rejected.**
- *C99.* Would require the negative-array-size idiom for compile-time assertions, `<stdbool.h>`,
  `#define`/`enum` workarounds for scalar constants, and `__attribute__` extensions for
  `noreturn`.
- *C11.* Gets `_Static_assert` and anonymous unions but not `constexpr`, keyword `static_assert`,
  fixed-underlying-type enums, or standard attributes.
- *Leaving the standard unpinned.* A compiler upgrade would then silently change language semantics
  and break build reproducibility — the same argument as pinning the clang-format version.

**Why.** C23's additions remove sharp edges the coding standards were otherwise written to work
around, rather than adding conveniences. Concretely: `constexpr` repeals the "const is not a
constant expression" wart; keyword `static_assert` needs no header; fixed-underlying-type enums
shrink high-volume struct tags; standard attributes replace compiler extensions; `bool` needs no
include.

**Consequences.**
- Toolchain floor: GCC 14+ or Clang 18+.
- STYLE.md §5.3, §5.4, §6.2, §6.4, §7.3, §8.1 are written against C23 and would need reverting
  if this changed.
- clangd and clang-format support for the newest syntax may lag; verify editor integration before
  relying on a feature.
- `-Wstrict-prototypes` loses its correctness role, since `f()` and `f(void)` are equivalent in C23.
- **Open verification:** fixed-underlying-type enums may weaken `-Wswitch` exhaustiveness checking.
  Test before adopting `enum TokenKind : uint8_t`. If the warning stops firing, keep the plain enum.

**Independent of D-020.** This governs only what compiles the transpiler. It places no constraint
on what the transpiler emits.
