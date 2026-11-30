# D-034 — Stop at the first lexical error

**Status:** Decided · **Session:** 11 · **Spec:** n/a — implementation behaviour, spec §3 is silent

**Decided.** On encountering a lexical error the lexer reports it and stops; it does not scan on
looking for further errors. The report is emitted from a single place and the process exits
non-zero.

**Rejected.**

- *Record the error and keep scanning.* The stronger option on user experience: a file with three
  stray bytes takes one compile to diagnose instead of three, and the lexer is the cheapest phase in
  which to continue — skipping the offending byte needs no recovery heuristic, unlike the parser.
  Rejected **for now** as premature: it makes the sink a collecting data structure before anything
  has been collected, and nothing yet demands more than one error at a time.
- *Stopping permanently.* Rejected — the multi-error case is a real need, just not this branch's.
  Hence the trigger below rather than a "permanent" marking.

**Why.** The simplest mechanism that proves the behaviour, extended once the behaviour is proven.
The switch is cheap because the report has one call site: it changes what that call site does, not
how the lexer is structured.

**Consequences.**

- The sink at this stage is a function that prints and exits, not a structure that collects.
- A kind for a byte matching no rule barely earns its place under this decision — with the scan
  stopping, no later phase ever consumes such a token; at most it carries the span and slice to the
  report. Under the reverse decision it is what keeps the token stream intact past the bad byte.
- **Invalid fixtures are written with exactly one lexical error each.** Their `.expected` output is
  then identical under both behaviours and survives the switch untouched.
- The token-buffer bound (every token covers at least one byte; EOF is the only zero-width token)
  must survive whatever the sink becomes. A zero-width error token would be a second exception and
  needs a second slot.

**Revisit if.** A fixture needs two or more lexical errors reported from one run. The trigger
announces itself: that fixture fails under stop-at-first, so the corpus reports the moment the
decision expires. The step from one error to many is the hard one; from two to three is free
(zero-one-infinity).

**Reference.** `krama-notes-11-lexer-design` §5; zero-one-infinity rule.
