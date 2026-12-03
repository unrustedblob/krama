# D-060 — Krama names are emitted with the prefix `krmc_`

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1)

**Decided.** Every Krama identifier is emitted into C as `krmc_` followed by the name verbatim: `x`
becomes `krmc_x`. The prefix is fixed, so the same source always emits the same C. `KRMC_` is
reserved for a later need (constants, perhaps). The runtime keeps `KRM_`, and never uses `krmc_`
or `KRMC_`.

**Rejected.**

- *Banning names C reserves.* Rejected: the language would inherit C's keyword list and every future
  C keyword with it.
- *A random prefix.* Rejected: D-050 compares emitted C against expected files, and reproducible
  builds need the same output every time.
- *`KRM_`.* Rejected: the runtime's macro prefix; a Krama name `FATAL_OOM` would collide.
- *`KRMC_`.* Workable. Rejected for now: all-caps reads as a macro, and kramac emits none.

**Why.** Prefixing decouples Krama names from C: a Krama variable may be called `int`, `exit`, `_X`
or `main` without touching C's namespace. The mapping is one-to-one, since the prefix is constant
and the rest is copied as is.

**Consequences.**

- New C keywords can never collide with a Krama name — C23's `bool`, `nullptr` and the rest
  included.
- The program stub's `main` is not a Krama name and is emitted as C's `main` (D-063).

**Revisit if.** Krama code has to be called from hand-written C by its source name.

**Reference.** Name mangling: Itanium C++ ABI §5.1; Cython's `__pyx_` prefixes.
