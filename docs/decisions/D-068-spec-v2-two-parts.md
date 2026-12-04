# D-068 — Spec v2 is one document in two parts: the language and the architecture

**Status:** Decided · **Session:** 26 · **Spec:** v2 (structure)

**Decided.** Spec v2 stays one document for now, with the language and the transpiler's
architecture as separate top-level parts. Each part describes only what is built (D-048). It
splits into two documents at the first architecture change that would bump the spec's version
without any language change.

**Rejected.**

- *One undivided document,* as v1. Rejected: the language and the architecture change for different
  reasons at different times — replacing an arena with a pool should not touch a document about
  `let`.
- *Two documents now.* Rejected: both parts are tiny; the split waits for the coupling to cost
  something.

**Why.** Separate parts now make the later split mechanical.

**Consequences.**

- The architecture part holds only the built driver contract today: `main` taking a path, and the
  exit codes (D-035). The lexer, parser, checker and emitter join it as their code lands.
- CLAUDE.md §1 already says the spec governs both; it gains a row when the split happens.

**Revisit if.** The split trigger fires.

**Reference.** `krama-notes-26`.
