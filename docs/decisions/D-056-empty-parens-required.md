# D-056 — `()` is required in a function header even with no parameters

**Status:** Decided · **Session:** 25 · **Spec:** v2 (M1)

**Decided.** A function header carries its parameter list in parentheses, even when it is empty:
`fn main() i32:`.

**Rejected.**

- *Dropping `()` while M1 has no parameters.* Principle 2 at first glance: nothing in M1 passes a
  parameter. Rejected: requiring `()` once parameters arrive would invalidate every M1 program — a
  tightening. Leaving it out now is not purely additive.

**Why.** An empty `()` is not a separate construct; it is the strict spelling of "takes no
parameters". The test for leaving something out now is whether its later arrival is purely
additive, and here it is not.

**Consequences.** None beyond the header; `(` and `)` are M1 tokens.

**Revisit if.** Never on its own; dropping `()` later would be a relaxation and needs a record.

**Reference.** `krama-notes-25` §1; D-049, principle 2's additive test.
