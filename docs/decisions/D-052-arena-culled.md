# D-052 — The arena is culled until something built needs it

**Status:** Decided · **Session:** A-04 · **Spec:** n/a (implementation)

**Decided.** The arena allocator is removed along with its unit test and the Makefile's unit-test
step. The last commit holding it is tagged `archive/arena-1`, and its open issues are closed as not
planned. `fatal` stays, since `main` still allocates the source buffer. The arena's decisions —
D-003, D-024 to D-029 — are `Clobbered by D-052`.

**Rejected.**

- *Keeping the arena for the AST.* Built, tested and reviewed, so nothing would need redoing when the
  AST arrives. Rejected: it was never initialized or used, and under D-049's principle 2 nothing
  stays because it might be needed. Meanwhile it carries a unit test, STYLE.md rules and six
  *Deliberately incomplete* rows for code that does no work.
- *Keeping the source but dropping it from the build.* Nothing deleted. Rejected: unbuilt code rots
  unchecked, and the next reader cannot tell whether it still compiles.
- *Removing it without a tag.* History keeps it either way. Rejected: a tag makes recovery one
  command rather than a search through the log.

**Why.** The project's own principles, turned on the project: nothing stays ahead of its first use.
Clobbered rather than superseded, because the arena was not judged wrong — the need it answers has
not arrived (D-047).

**Consequences.**

- `make check` loses its unit-test step, and "39/39 unit tests" stops being the last-green measure.
- PROJECT.md's arena rows leave *Deliberately incomplete* with the code, in the same commit.
- `m1/fatal-cleanup`'s "make the arena's allocation failure exit `OOM`" item disappears.
- STYLE.md's arena rules (§9.2, and the arena mentions in §3.6, §9.1, §9.5 and §14) go in the STYLE.md
  pass. Examples that merely name `arena_alloc` stay as illustrations.
- A lighter unit-test model, beside the code it tests, is parked until unit tests are next needed.

**Revisit if.** The AST stage arrives. The arena is the first candidate, and D-003 to D-029 are the
first reading.

**Reference.** `aside-notes-04` §2–§3; the `archive/arena-1` tag.
