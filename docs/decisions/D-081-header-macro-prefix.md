# D-081 — Every macro in a header carries the prefix `KRAMA_`

**Status:** Decided · **Session:** 29 · **Spec:** n/a (transpiler source)

**Decided.** Every macro defined in a header is named with the prefix `KRAMA_`. Include guards
already follow it (STYLE.md §2.2). Enumerators keep `KRM_` (D-035). One exception: `X`, the
conventional name of an X-macro's expansion macro, defined and removed with `#undef` inside one
header.

**Rejected.**

- *A prefix only for macros that are part of a public contract.* Fewer renames. Rejected: every
  macro in a header reaches every includer, contract or not, and a `.c` file's own header comes
  before its system headers (STYLE.md §3.5).
- *`KRM_` with a family sub-prefix.* Shorter, and one prefix for the project. Rejected: macros and
  enumerators would share one prefix and differ only by family.
- *A separate guard prefix, such as `KRMAC_`.* Frees `KRAMA_` for helpers. Rejected: guards are
  header macros under the same rule, and `KRMAC_` is one letter from D-060's `KRMC_`.
- *`#undef` at the end of a `.c` file.* Considered as a second measure. A `.c` file ends its
  translation unit, so the `#undef` removes nothing that any other code could see.

**Why.** An object-like macro rewrites every later identifier with its spelling, silently, when
the result still compiles. Generic names such as `SUCCESS` and `STR` in a header put that rewrite
in front of every file that includes it. A project prefix makes a collision with another header
near impossible. `X` is safe without one: a header's `#define X` over an includer's own `X` is a
redefinition, which `-Werror` refuses before the `#undef` runs.

**Consequences.**

- **`exit_codes.h`'s helpers are renamed** with `KRAMA_`.
- **STYLE.md §2** records the rule and its exception.
- **`krama-notes-17` §7's macro-prefix question is answered**, and leaves PROJECT.md's
  `m1/fatal-cleanup` bullet.

**Revisit if.** The emitted runtime is written: D-060 calls `KRM_` the runtime's macro prefix.
Or a second X-macro list makes `X` ambiguous.

**Reference.** `krama-notes-17` §7; `krama-notes-29`; D-035; D-060; GCC: macro redefinition
warnings.
