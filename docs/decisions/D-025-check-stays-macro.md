# D-025 — `CHECK` stays a macro until the lexer tests land

**Status:** Clobbered by D-052 · **Session:** ## · **Spec:** n/a (test suite) — STYLE.md §8.4

**Deferred.** `CHECK` in `tests/test_arena.c` remains a function-like macro. It does not currently do
any of the five jobs STYLE.md §8.4 lists, so §8.4 as written says it should have been a function.
The exception is deliberate and time-boxed: the question is reopened when the lexer tests give
`CHECK` a second consumer.

**Rejected.**

- *Convert it to a function now.* Correct under §8.4 as the rule stands, and cheap: the counter is
  taken by name and mutated, which a `struct TestCounter *` parameter does identically, and the
  printf-style arguments would go through `vfprintf` exactly as `fatal` already does. Rejected as
  premature — with a single consumer there is no evidence about what the interface wants, and the
  conversion costs the same whenever it happens.
- *Keep it as a macro and add `#cond` to justify it.* Would settle the question permanently in the
  macro's favour and would genuinely improve failure output, since a red test would print the source
  text of the condition alongside its message. Rejected because it inverts §8.4's test: the rule is
  *name the job the macro does*, not *find a job for the macro already written*. If the failure
  output wants the condition text, that should be decided on its own merits and the macro then
  justified by it — not the reverse.
- *Leave the macro uncommented.* The §14 checklist now requires every macro to name its job, and
  silence would read as an oversight a year from now rather than as a deferral with a trigger.

**Why.** §8.4's discriminator is whether the macro does work that has no non-macro spelling. `CHECK`
currently does not, which makes converting it the default answer. But the test suite has exactly one
consumer, and one call site is not enough evidence about what an interface wants — the shape that
looks obvious with one caller is routinely wrong with two. The lexer tests are the second consumer
and arrive soon enough that waiting costs a comment rather than a milestone. Deferring with a named
trigger is cheaper than converting now and converting back.

**Consequences.**

- `CHECK` carries a §8.4 comment stating that it does not yet name a job, written as
  `// TODO(D-025): ...` per §10.4 so the deferral is traceable rather than looking like a lapse.
- A documented exception to §8.4 now exists. It is an exception, not an amendment — §8.4 is
  unchanged and no other macro inherits this latitude.
- The question at the trigger is narrow and already framed: **does the failure output want the
  condition's source text?** If yes, `CHECK` is a macro permanently and its comment names
  stringification. If no, it becomes an ordinary function taking `struct TestCounter *`.
- This lands in the same conversation as STYLE.md §13's deferred testing conventions — corpus
  layout, `.func` / `.expected` naming, driver contract — which have the same trigger.

**Revisit when.** The lexer tests land and `CHECK` has a second consumer.

**Reference.** D-022, which established the name-the-job test this entry is a temporary exception to.
