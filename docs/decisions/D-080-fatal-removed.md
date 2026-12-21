# D-080 — `fatal` is removed; failures are written in place

**Status:** Decided · **Session:** 29 · **Spec:** n/a (transpiler source)

**Decided.** kramac has no shared failure module. A failure that is not a bug in kramac is written
where it occurs: a test, a message to stderr, and `exit` with its class from `exit_codes.h`. A bug
in kramac prints the file, function, line and the failing value to stderr, then calls `abort()`.
No user-facing message carries a source position (STYLE.md §2.5).

**Rejected.**

- *One `FATAL` macro with a path enum*, the form `fatal.h` had. One call shape for every failure.
  Rejected: the path enum said how to die, not why, so the exit class could not follow the
  failure (`krama-notes-17` §5). It also put a source position into user-facing text.
- *Split macros, `FATAL_EXIT_IF` and `FATAL_ABORT_IF`.* Built, then dropped. Each name says its
  path. Rejected: the exit macro had no §8.4 job, and the abort macro had one call site.
- *A macro with no condition, for the abort path only.* Captures the call site, a real §8.4 job.
  Rejected: one site. A macro for one site is a convention with no evidence (D-073).
- *An `EXIT_IF` macro, or an `exit_if` function.* Shorter call sites. The macro has no §8.4 job.
  The function evaluates its arguments even when the condition is false, and loses format
  checking: C23 has no standard format attribute, and STYLE.md §8.1 forbids the extension.

**Why.** Every wrapper tried had either no job only a macro can do, or one call site. An inline
`if` costs two lines and hides nothing: the exit class, the message and the condition are all
visible where the failure is.

**Consequences.**

- **`fatal.h` and `fatal.c` are deleted.** `krama-notes-17` §5's three options for `fatal`'s exit
  status lapse, and so does §4's reserved `KRM_ERR_PATH_EXIT` / `_GOTO` naming.
- **STYLE.md §11** is rewritten without `fatal` and its two paths. Its examples in §2, §2.2, §3.2,
  §3.3, §3.5 and §7.1 change to names the code has now.
- **`krama-notes-29` items 81 and 83 lapse.** Item 82 (`KRMExitStatus`'s spelling) stays open.
- r001 findings 5.1 and 5.2 are resolved by the removal.

**Revisit if.** The diagnostic format is decided (spec §11 item 3, D-033): a shared prefix such
as `kramac:` would favour one function or macro for every message. Or a second abort site
appears.

**Reference.** `krama-notes-17` §4–§5; `krama-notes-29`; review `m1/dump-exit-codes` r001 §5;
D-022; D-033; D-073.
