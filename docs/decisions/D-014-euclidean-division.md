# D-014 — Euclidean division for `//` and `%`

**Status:** Clobbered by D-048 · **Session:** 05 · **Spec:** §7

**Decided.** `//` and `%` yield the unique `(q, r)` with `a = qb + r` and `0 ≤ r < |b|`. The
remainder is always non-negative.

**Rejected.**
- *Truncated* (C's native behavior). Free to emit — no helper at all — but `-7 % 2 = -1`, so the
  result cannot be used as an index without a guard.
- *Floored* (Python). Remainder carries the divisor's sign. Agrees with Euclidean whenever the
  divisor is positive; diverges only on negative divisors.

**Why.** The division algorithm from number theory is the Euclidean one, and a non-negative
remainder makes `i % n` safe as an array index unguarded — the case where truncation actually bites.
Cost is identical to floored: both need a helper, both are a few lines.

**Consequences.**
- Requires a runtime helper; `//` and `%` are not emitted as native C operators.
- The helper must not form `|b|` directly — that overflows at `INT32_MIN`.
- The differential interpreter must implement this independently (D-006), not call the helper.
- Uniqueness of `(q, r)` means property tests fully characterize correctness for these operators.

**Revisit if.** Signed modulo appears in a measured hot path and the helper's branch costs something
real. Note that reversing this is a **breaking language change**, not an optimization.

**Reference.** Boute, *The Euclidean definition of the functions div and mod*.
