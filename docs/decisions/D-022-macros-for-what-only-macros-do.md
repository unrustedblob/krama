# D-022 — Macros permitted for what only macros can do

**Status:** Decided · **Session:** 08 · **Spec:** n/a (implementation) — STYLE.md §8.4

**Decided.** STYLE.md gains §8.4, naming the five jobs that have no non-macro spelling: include
guards and conditional compilation, `#`/`##`, call-site capture via `__FILE__` / `__LINE__` /
`__func__`, taking a type as an argument, and a value the preprocessor itself must read. A macro
doing one of these names which, in a comment; a macro that cannot name one should have been a
`static inline` function. §7.1's clause about `#define` gains a scope qualifier.

**Rejected.**

- *Leaving it unwritten.* No rule is smaller than a rule, and nothing in the guide actually banned
  macros. But it restricted `#define` in two places (§5.4, §7.1) and permitted it nowhere, and
  silence in a rules document is read as prohibition. §7.1's "textual, unscoped, untyped, and
  invisible in a debugger" is an argument about naming values; lifted out of context it reads as a
  general indictment, and out of context is how a rule gets read during review a year later.
- *A general prohibition with narrow exceptions.* The honest written form of what was previously
  assumed. Rejected because the premise does not hold: what C23 removed the need for is the
  macro-as-scalar-constant, and `static inline` had already displaced the macro-as-function long
  before that. Neither touches the five remaining jobs, so a prohibition would be a rule whose
  exceptions are its entire content.
- *`constexpr` tables as a way to avoid macro-built tables.* Considered directly, as an alternative
  route to the enum-to-string problem §7.6 defers X-macros for. **Tested and rejected on the
  language, not on taste:** C23 requires a `constexpr` object of pointer type to be initialized with
  a null pointer constant, so `constexpr const char *names[]` does not compile; the 2D form
  `constexpr char names[][N]` compiles but silently drops the NUL when a string exactly fills its
  row, with no warning under `-Wall -Wextra -Wpedantic`; and elements of a `constexpr` aggregate are
  not constant expressions, so there is no compile-time indexing to be had. `static const char
  *const` remains correct and is what §5.4 already blesses. Verified on GCC 13; re-verify on the
  GCC 14+ floor.
- *A new top-level section.* Placed where it belongs topically — near §5 or §7 — it would renumber
  sections that D-019 cites by number. Appended after §14 it would sit orphaned past the review
  checklist. §8.4 puts it beside §3.7 and §8.1, next to the thing a macro is most often mistaken
  for.

**Why.** The restriction was written from an assumption that macros are a footgun as a class. They
are not; two specific uses were, and both have replacements. The rule that actually discriminates is
not "avoid macros" but "name the job" — the five listed jobs have no alternative spelling, and
anything else does, which makes the list itself the test.

**Consequences.**

- §7.1 amended to carry its own scope. §5.4 and §7.1's substance are untouched: both concern the
  macro-as-constant, which stays replaced.
- The two items §13 defers to "before the lexer" — the assertion mechanism and the diagnostic sink —
  now have their permission in place. Both need the caller's `__FILE__` and `__LINE__`, which forces
  a macro; that no longer has to be relitigated while designing them.
- New review item: every macro's comment names its job. §14 checklist gains a line.
- STYLE.md 1.1 → 1.2.
- Does not reopen D-019. C23 is what makes `constexpr` available for the constants; the macro jobs
  listed here predate it and are unaffected by the standard target.

**Revisit if.** A sixth job appears that the list does not cover. The list is the rule, so a macro
nobody can file under one of the five is either a mistake or evidence the list is incomplete — and
which of those it is has to be argued, not assumed.

**Reference.** Gustedt, *Modern C*, which treats macros as ordinary tools with a naming discipline
rather than as a hazard. Linux's `__user` / `__iomem` and Microsoft's SAL annotations as the prior
art for annotation macros, and the reason they are worth little without a tool that reads them.
