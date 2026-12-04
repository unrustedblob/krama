# D-009 — Cascading recursive descent over Pratt

**Status:** Clobbered by D-048 · **Session:** 02 · **Spec:** §10.2

**Decided.** One parser function per precedence level, mapping one-to-one onto the precedence table.

**Rejected.** Precedence climbing / Pratt parsing — one function driven by a binding-power table.

**Why.** The EBNF-to-code correspondence is literal and checkable by eye, which serves the
verification aim directly. funC's operator set is deliberately small, so the extra functions are
affordable.

**Consequences.**
- Each new precedence level costs a function and a rewiring of the chain.
- Adding an operator mid-chain means editing two functions.

**Revisit if.** Comparison, equality, and logical operators push the count past roughly eight
functions. **Planned migration, with a twist:** when refactoring to Pratt, *keep the old parser* and
differential-test the two on randomly generated expressions, asserting identical ASTs. A
verification harness falls out of a refactor that was happening anyway.
