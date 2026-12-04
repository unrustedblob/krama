# D-047 — A new status, `Clobbered by D-###`, for decisions taken out of scope

**Status:** Superseded by D-072 · **Session:** A-02 · **Spec:** n/a (process)

**Decided.** An entry removed from scope by a decision about different ground takes the status
`Clobbered by D-###`, naming the decision that removed it. It was not judged wrong; it stopped
applying. `Superseded by D-###` keeps its meaning: a new decision covering the same ground
differently.

| Status | Meaning | Example |
|---|---|---|
| `Superseded by D-###` | A new decision covers the **same ground** differently | The grammar-grows decision supersedes D-018 |
| `Clobbered by D-###` | A decision about **different ground** removed it from scope | The M1 descope clobbers D-014 |

**Rejected.**

- *`Superseded by` for both.* No new vocabulary. Rejected because a supersede needs a replacement to
  point at, and Euclidean division (D-014) has none — it simply left the language. Writing
  "superseded" there would claim a replacement that does not exist.
- *`Deferred` or `Reopened`.* Both say the question is still live. A clobbered decision is not
  waiting to be answered; it has no question left until its ground returns.
- *"Dangling" or "Detached"* as the word. Neither fits a record going out of scope. "Clobber" is
  git's own word for overwriting something out from under you.

**Why.** Without the boundary every clobber can be argued as a supersede, and the index stops saying
whether a decision was wrong or merely left behind. That difference matters when its ground comes
back: a clobbered decision is the first place to look, while a superseded one was already answered
again.

**Consequences.**

- The index's status values gain `Clobbered by D-###`.
- An entry and its index row change status in the same commit (D-046).
- The M1 descope's out-of-scope language decisions and the arena cull's decisions take this status,
  each confirmed entry by entry when it is marked.
- A clobbered entry's text is never edited; only its status changes, as with a supersede.

**Revisit if.** An entry fits neither status cleanly twice — then the boundary is drawn in the wrong
place.

**Reference.** `aside-notes-02` §7; git's "would clobber existing tag" refusal, which gave the word.
