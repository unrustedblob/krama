# D-064 — Every name read must be declared, and every binding must be read

**Status:** Decided · **Session:** 26 · **Spec:** v2 (M1)

**Decided.** A `return` of a name must refer to a binding declared before it. Every binding must be
read. Both are errors, reported by a checker phase after parsing.

**Rejected.**

- *Marking every emitted binding `[[maybe_unused]]`.* Rejected: a C23 attribute, above the emitted
  C's floor (D-065), and it would hide the problem rather than reject it.
- *Dropping `-Wunused-variable` from the compile check.* Rejected: it weakens D-050's check to
  accommodate the emitter.
- *Leaving undeclared names parked* (`aside-notes-02` §9). Rejected: the pass that finds an unread
  binding is the same one that finds a read with no declaration, and either one lets valid Krama
  emit C that does not compile.

**Why.** Valid Krama must emit C that compiles. An unread `krmc_x` fails the compile check under
`-Werror`; an undeclared `krmc_y` fails compilation outright. Each phase rejects what it is the
first able to see, and only name resolution sees these.

**Consequences.**

- M1 gains a small checker phase.
- Redeclaring a name in the same block stays out of M1 (`aside-notes-02` §4) and is rejected by the
  same pass.

**Revisit if.** A deliberate "unused" form is wanted — an explicit exemption, as Go's blank
identifier and Zig's `_ = x;` sit on top of a hard error.

**Reference.** Go's unused-variable error; Zig's unused-local error.
