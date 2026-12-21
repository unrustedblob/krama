# D-075 — `kramac --dump-exit-codes` prints the exit-code table; the cross-check lands before `--lex`

**Status:** Superseded by D-079 · **Session:** 29 · **Spec:** §9 — supersedes one consequence of D-039

**Decided.** kramac takes either one source path or the single flag `--dump-exit-codes`, never both.
With the flag it writes one line per exit class to stdout: the value, a space, and the enumerator's
full name, in ascending order of value. Every value printed is the one the compiler assigned to
that enumerator, never a separately kept count. The harness's cross-check against its own parse of
`exit_codes.h` (#21) lands on the harness-remainder branch, not with `--lex`.

**Rejected.**

- *Waiting for `--lex`, as D-039 planned.* It would add no flag that exists only for the harness.
  Rejected because under the descope (D-048) `--lex` has no date, and the harness is about to run
  the `args` corpus with #21's window still open.
- *The flag combined with a path.* Nothing needs both yet. Either-or keeps the invocation to one
  argument.

**Why.** A cross-check is only as strong as the independence of its two sides. If the dump's values
came from anything but the compiler, they could share the parser's mistake and agree with it.
Values the compiler assigned make a misread header show up as a disagreement.

**Consequences.**

- **Spec §9** gains the flag beside the source path.
- **D-039's last step no longer waits for `--lex`.** D-039 stays `Decided`; this replaces one
  consequence, as D-039 did for D-035.
- **The output format is read by the harness**, so it is public interface like the header itself.
- **The cross-check compares names in both directions**, so a name missing on either side fails
  instead of passing.
- **The `args` stage gains cases:** the flag alone, and the flag with a path.
- PROJECT.md's header-parser row closes when the cross-check lands.

**Revisit if.** A second consumer needs more than names and values, or a real need arises to combine
the flag with a path.

**Reference.** D-035; D-039; D-048; issue #21; `krama-notes-21` §3.
