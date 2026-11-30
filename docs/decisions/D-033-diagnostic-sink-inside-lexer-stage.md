# D-033 — Diagnostic sink is settled inside the lexer stage, not before it

**Status:** Decided · **Session:** 11 · **Spec:** n/a (process) — amends STYLE.md §13

**Decided.** The two STYLE.md §13 rows covering error-handling mechanics (propagation, return
conventions, diagnostic sink shape) and the assertion mechanism move their trigger from *"Before the
lexer"* to *"During the lexer stage, before it merges."* The gate is unchanged — no lexer stage
merges without both settled — but the work may start before they are.

**Rejected.**

- *Keeping "Before the lexer."* Its merit is that spec §2.1 really does have the scanner emitting
  diagnostics, so the lexer cannot be finished without a sink. Rejected because the trigger was a
  guess at when the need would arrive, and the need arrives *inside* the stage: the first lexical
  error is the first concrete thing a sink has to report. Designing against it beats designing
  against an imagined version of it.
- *Dropping the trigger and settling the sink whenever it becomes inconvenient.* Rejected because it
  removes the gate. The rows exist so the sink is designed once, deliberately, rather than accreted
  from whatever the first `fprintf` happened to do.

**Why.** §13's own premise: each item is settled *"when the work reaches it, not before — a
convention invented ahead of its first real use tends to be wrong in a way nobody notices until it
is load-bearing."* The AST-first ordering put the sink before any error existed to report. Moving
the trigger applies the premise the section already states, and costs nothing, because the merge
gate still holds.

**Consequences.**

- The lexer stage may begin with no sink designed. What it may not do is merge.
- A crude first report is expected and acceptable, provided it is emitted from **one place**, so
  the sink later replaces a single call site rather than scattered writes.
- D-034 is the first piece of the sink settled under this trigger.
- The assertion mechanism row moves with it, since the two are halves of one question: how this
  program reports that something is wrong.
- STYLE.md version bumped for the amendment.

**Revisit if.** The lexer stage grows large enough that "before it merges" stops being a meaningful
bound — i.e. a stage's worth of error-reporting code accumulates before the shape is settled. The
answer then is a smaller stage, not a later trigger.

**Reference.** `krama-notes-11-lexer-design` §9; STYLE.md §13 preamble.
