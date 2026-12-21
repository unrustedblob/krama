# D-079 — The harness reads its exit-code map only from `kramac --dump-exit-codes`

**Status:** Decided · **Session:** 29 · **Spec:** §9 — supersedes D-039 and D-075

**Decided.** kramac takes either one source path or the single flag `--dump-exit-codes`, never
both. With the flag it writes one line per exit class to stdout: the value, a space, and the
enumerator's full name. Every value printed is the one the compiler assigned. The output promises
no order. The harness builds its name → value map from this output alone. It does not read
`exit_codes.h`. kramac's build refuses an exit-code set that breaks D-035: `SUCCESS` not 0,
`USAGE` not 2, any value of 1, two classes with one value, or a value above `UNKNOWN`.

**Rejected.**

- *The header parse with a dump cross-check* (D-039, D-075). Two readers of one truth, one of
  them hand-rolled in Python. The cross-check was only as strong as the independence of the two
  sides, and the parser's light rules needed their own self-check.
- *Generated `exit_codes.h` and `.c` from a data file.* One source of truth outside C. Rejected:
  spec §10 says building kramac needs no interpreter, so the generated files are committed and
  must be re-checked.
- *`#embed` of a data file.* It gives bytes, not tokens, and needs GCC 15 against the GCC 14
  floor (D-067).
- *The dump alone, with names made by stringizing.* Simplest. A name swapped with another value
  would still print, and nothing would refuse it.
- *Ascending order in the dump, checked at compile time.* The checks can prove it. Rejected: no
  consumer reads the order. The harness builds a map.

**Why.** The checks D-039 put in the harness are properties of the enum, so the compiler can
prove them where the values are defined. A broken set then fails the build, before any test
runs. With the checks in kramac, the harness needs a reader, not a checker, and the dump is a
reader's whole job. D-039 rejected one list generating the enum as machinery for a handful of
classes. It is now the thing that lets each class be checked by name at compile time.

**Consequences.**

- **D-039 and D-075 are superseded.** The #21 cross-check is not built. #21 is resolved by this
  entry, not by code.
- **Spec §9** drops "in ascending order of value".
- **`exit_codes.h` is no longer a parsed format.** Its comment states the compile-time checks.
- **The harness loses `parse_c_int`, the header parser and the self-check.** Manifests still
  name classes symbolically (D-036); the names resolve through the dump.
- **STYLE.md §8.4** gains a job for one list expanded several ways (item 93).
- **The compile-time checks are proven once,** each by a planted fault watched failing. No
  standing test guards against a check being deleted.
- PROJECT.md's header-parser row closes, and the harness-remainder bullet loses the cross-check.

**Revisit if.** A second consumer needs more than names and values, or needs the order. Or a
check D-035 needs cannot be written as a compile-time check.

**Reference.** `krama-notes-29` §6–§7; D-035; D-036; D-039; D-075; issue #21.
