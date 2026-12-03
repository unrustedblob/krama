# D-067 — kramac builds with GCC 14 and Clang 19, the oldest pair providing what the source uses

**Status:** Decided · **Session:** 26 · **Spec:** n/a (toolchain) · supersedes D-019's compilers

**Decided.**

- kramac's build floor is the oldest GCC and Clang pair that both provide every C23 feature its
  source uses. Today that is GCC 14 and Clang 19, forced by `constexpr` object definitions (N3018,
  Clang 19).
- A higher floor is avoided. It rises only by an entry naming the feature that forced it.
- The format gate uses clang-format-19.

D-019 stays otherwise: kramac's source is C23. Only its "GCC 14 or Clang 18" changes.

**Rejected.**

- *Full C23* (GCC 15, Clang 21). Rejected: a floor set by features nobody uses — `#embed`,
  `[[reproducible]]`, storage classes for compound literals. Decimal floating point is optional in
  the standard and missing from Clang regardless.
- *Clang 18,* D-019's figure. Rejected: Clang 18 lacks C23 `constexpr`.
- *A `constexpr` compound literal for the exit-code table* (N2819). Rejected: it alone would raise
  the Clang floor to 21; a named `constexpr` array of `char` arrays needs only N3018.
- *Testing only the newest compilers installed.* Rejected: a floor that is claimed but never built
  is not a floor.

**Why.** The floor should be the cheapest toolchain that works, and it should be the one tested.

**Consequences.**

- C23 `constexpr` allows a pointer only if it is null, so a table of strings is an array of `char`
  arrays, not of `const char *`. The column width must count the terminating NUL: a string exactly
  the width is legal C and silently loses it.
- The build and the compile check run at the floor versions (D-066).

**Revisit if.** kramac needs a feature its floor pair lacks.

**Reference.** GCC 14 release notes; Clang's C status page; WG14 N3018 and N2819.
