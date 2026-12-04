# D-035 — Exit codes are a small owned enum, not `errno` or `sysexits.h`

**Status:** Decided · **Session:** 13 · **Spec:** n/a — binary contract, observable by spec §11.1
trap tests

**Decided.** `kramac` exits with a value drawn from a small enum the project owns, declared in a
header whose comment states that it is **the binary's public contract**, not an internal detail.
Success is `0`. **The value `1` is left unused.** The remaining classes are numbered from `2`
upward. Names are prefixed `KRM_` to stay clear of `<stdlib.h>`'s `EXIT_SUCCESS` / `EXIT_FAILURE`.
Classes begin at success, usage error and input error; a compile-error class is added when there is
something to reject. The specific names, numeric values beyond the `0`-then-from-`2` rule, and the
header's filename are implementation detail and are not fixed here.

**Rejected.**

- *`errno` values as exit statuses.* Attractive because the classification already exists and
  `ENOENT` says exactly what happened. Rejected on three counts: an exit status is 8 bits, and
  values at or above 128 collide with the shell's "killed by signal N" convention; the `errno`
  *symbols* are standard but the *integers* are not, so a fixture asserting `2` for a missing path
  asserts a Linux detail; and it is the wrong granularity — one code per libc failure, where what is
  wanted is a handful of stable classes.
- *BSD `sysexits.h` (`EX_USAGE` 64, `EX_NOINPUT` 66, `EX_DATAERR` 65).* Genuine prior art with
  agreed meanings. Rejected because it is not POSIX, most compilers ignore it (`gcc` returns 1 for
  everything), and it is fifteen categories for a program that needs three. A list written one entry
  at a time is one that can be held in the head without re-reading a header.
- *Asserting only "non-zero" in fixtures.* Rejected because the fixture should record *what* was
  being checked; a usage error and an unreadable file are different claims.

**Why.** Three properties were needed at once: stable enough for fixtures to assert, small enough to
remember, and distinguishable from the ways the process can fail for reasons that are not the
program's own verdict.

**Consequences.**

- **`1` is reserved by the sanitizers.** A sanitized build exits `1` when ASan or UBSan fires
  (notes-09 §9.1, `-fno-sanitize-recover=undefined`). If `1` also meant "rejected the input as
  designed", the harness could not distinguish a correct rejection from a sanitizer catch, and the
  sanitized pass would silently stop being a check.
- **Values are append-only once a fixture asserts one.** Adding a class is free; renumbering an
  existing one silently breaks every case that checks it.
- The enum is **not** iterated over or used as an index; nothing depends on the values being
  contiguous, which is what makes leaving `1` out harmless and leaves room for a different scheme
  later.
- The numbers are duplicated outside the header, in the test driver's mapping from symbolic name to
  value, because a driver cannot include a C header. D-036 keeps that duplication to one place by
  having manifests name classes symbolically.

**Revisit if.** The classes stop being disjoint — for example, if a future need calls for composing
them as bit flags, or for a class that is both a usage and an input problem. Nothing in this entry
prevents that: only `0` for success and "start from `2`" are fixed.

**Reference.** `krama-notes-13-argv-exit-codes` §7; `krama-notes-09-git-make-workflow` §9.1;
`sysexits.h` (BSD).
