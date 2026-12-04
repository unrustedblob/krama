# D-050 — Tests compare the emitted C text, and the emitted C must compile

**Status:** Decided · **Session:** A-02 · **Spec:** supersedes part of v1 §11.1

**Decided.** A transpiler test compares the C that `kramac` emits against an expected file, and
compiles that C. The program is not run and its output is not seen. The whole corpus reruns every
milestone.

**Rejected.**

- *Comparing behaviour instead — run the program, check its result.* Survives any change to how the
  C is formatted. Rejected for now: new M1's programs do nothing observable beyond a return value,
  and the text is what this stage of the transpiler produces.
- *v1 §11.1's position that golden C text is too brittle.* Correct about the cost: every formatting
  or `#line` change rewrites every expected file. Revisited under D-048 and accepted for now.

**Why.** The text is the transpiler's output, so it is the thing to pin. Compiling it adds the one
check that needs no execution: the C is valid.

**Consequences.**

- A fixture whose expectation flips is the corpus reporting that the language moved — expected, not
  a failure of the test.
- Unread variables fail the compile check under `-Werror` (`-Wunused-variable`); M1's `return` of a
  name is partly what keeps its own output clean.
- Property tests — every valid program generated at random transpiles to C that compiles — are
  deferred until there is more logic to test.

**Revisit if.** A formatting or `#line` change rewrites most expected files at once, or programs gain
observable output worth checking.

**Reference.** v1 §11.1; Csmith-style random program generation for the deferred property test.
`aside-notes-02` §6.
