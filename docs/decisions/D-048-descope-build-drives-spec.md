# D-048 — Milestone 1 is descoped; the spec is built, not designed up front

**Status:** Decided · **Session:** A-02 · **Spec:** replaces v1's milestone 1; v2 describes the new M1

**Decided.** Each milestone is a very small increment, and its scope is decided as it is built. Spec
v2 describes only the new milestone 1 and grows one milestone at a time. Spec v1 stays in the
repository, frozen and tagged `[obsolete]`, so that entries citing it by section still resolve; it
has no authority over the language.

**Rejected.**

- *Keeping v1's milestone 1* — a single `main`, three scalar types, five arithmetic operators,
  Euclidean division with traps and type-directed `@print`. Complete and already reasoned through.
  Rejected because building towards it showed the scope to be more than can be reasoned about at
  once.
- *Ghuloum's approach as written: a fixed target language, the compiler grown towards it.* Keeps the
  language coherent from the start. Rejected because there is no formed language to fix; the target
  would be a guess.
- *Deleting spec v1.* Nothing obsolete left in the tree. Rejected: entries cite it by section
  (D-014's §7, D-036's §11.1), and those citations must keep resolving.

**Why.** Krama goes one step past incremental compiler construction: the language itself is
discovered. Milestones are atomic and must compose; each addition carries its own reasoning instead
of inheriting it from an up-front design, and earlier features are revisited as later ones need
them. That evolution is part of the learning.

**Consequences.**

- **Cost, accepted knowingly.** Features that want up-front design — a memory model, the type
  system — are where retrofitting gets expensive. With no formed language in mind, the cost cannot
  be estimated in advance anyway.
- Language and design principles replace v1 §1.1 (D-049).
- v1's out-of-scope decisions are marked `Clobbered by D-048`, entry by entry (D-047).
- Infrastructure built regardless of language scope stays labelled M1: `main` taking a path, the
  exit codes (D-035), the harness. Branch names already in `main`'s history are permanent.

**Revisit if.** A milestone has to rework more than the one before it to land — the retrofitting cost
showing up in practice rather than in theory.

**Reference.** Ghuloum, *An Incremental Approach to Compiler Construction* (Scheme Workshop 2006);
chibicc's early commits; Siek, *Essentials of Compilation* (2023). `aside-notes-02` §2,
`aside-notes-04` §5, `krama-notes-25` §1.
