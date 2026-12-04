# D-049 — Two principle sets: the language's in the spec, the design's in the decisions index

**Status:** Decided · **Session:** A-02, 25 · **Spec:** replaces v1 §1.1

**Decided.** v1 §1.1's six principles are truncated, not carried over. Two numbered sets replace
them, each grown only as milestones earn entries:

- **Language principles** — what Krama is — open spec v2. The first: *statically typed*.
- **Design principles** — how Krama is decided — head `docs/decisions/README.md`:
  1. Follow the straight and narrow until a real fork.
  2. A construct is added only when a real need calls for it.
  3. When in doubt, prior art first — good and bad.
  4. Every construct starts dogmatic and may be relaxed to pragmatic. Relaxing pragmatic to
     permissive needs a record that justifies it. A relaxation must not reinterpret a valid program.

**Rejected.**

- *Carrying v1's six principles over.* Ready-made. Rejected: they were written for a designed-up-front
  language (D-048) and had not been earned by anything built.
- *Language principles in STYLE.md.* One less place to look. Rejected: STYLE.md governs the C in
  the repository (CLAUDE.md §1), and language rules there would make a second authority over the
  language.
- *"Strongly typed" as a language principle.* Rejected for now: the term has no agreed definition.
  The intended reading — distinct types never interact directly, no implicit conversion — is defined
  at the milestone that first tests it.
- *Principles kept in the notes only.* No placement to argue about. Rejected: notes are records, not
  authority.

**Why.** The two sets answer different questions and have different readers. Language principles
bind every program; design principles bind every decision, which is why they sit above the index
that records them. Principle 4 is one-directional because relaxing a rule never rejects an old
program, while tightening one breaks programs that were valid.

**Consequences.**

- A new construct's first spec text is its strictest form.
- A test for principle 2: something may be left out now only if its later arrival is purely
  additive. An empty `()` stays in M1 because requiring it later would invalidate every M1 program.
- Relaxing rejects nothing old, but it does flip rejection fixtures; a fixture flipping from pass to
  fail is the alarm.
- How a relaxation is decided is process, deliberately left out of principle 4.

**Revisit if.** A principle is overridden twice — then it is a preference, not a principle.

**Reference.** The robustness principle (Postel's law) as the inverse of principle 4, and RFC 9413
on its costs. `aside-notes-02` §3, `krama-notes-25` §1.
