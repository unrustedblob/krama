# D-082 — Every exit class's value fits in an exit status

**Status:** Decided · **Session:** 30 · **Spec:** n/a — binary contract, as D-035

**Decided.** Every exit class's value lies in 0–255, the range a POSIX parent receives from a
process's exit status. kramac's build refuses an exit-code set with a value outside that range,
negative values included. This adds one rule to the set D-079 has the build refuse. The harness
reads a value from the dump as ASCII digits only.

**Rejected.**

- *No bound.* The rules D-079 lists have no lower bound, and `UNKNOWN` has no upper one. A class
  given `-3` builds and exits as 253; one given 258 exits as 2, which reads as `USAGE`. Each is a
  silent change of class, which D-035 exists to prevent.
- *The bound checked in the harness.* It would see the values only after the build succeeded, as
  text, through a second reader. Rejected for D-079's reason: a property of the enum is proven
  where the values are defined.

**Why.** An exit status is 8 bits (D-035, *Rejected*). A value outside 0–255 is not refused by
the operating system but truncated, so the class a parent sees is not the one kramac chose. The
build is the one place that sees every value before any run.

**Consequences.**

- **D-079's list of refused sets gains this rule.** D-035 and D-079 stay `Decided`.
- **`exit_codes.h`'s comment** lists the new check with the others.
- **The dump never prints a `-`.** The harness refuses any value that is not ASCII digits.
- **The new check is proven once** by a planted fault watched failing, as D-079's checks were.

**Revisit if.** A platform that kramac targets passes more than 8 bits of exit status to the
parent, or the classes need a narrower range (see D-035 on values at or above 128).

**Reference.** D-035; D-079; POSIX.1-2008 `exit()` and `wait()` (the low 8 bits of the status).
