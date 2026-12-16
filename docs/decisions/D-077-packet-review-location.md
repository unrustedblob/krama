# D-077 — A packet review lives in the packet folder, as `review/rNNN.md`

**Status:** Decided · **Session:** 29 · **Spec:** n/a (process) — CLAUDE.md §8.4

**Decided.** A review of a `/ground-up` packet is recorded as
`learn/<topic>/<packet>/review/rNNN.md`, beside the packet. `docs/review/README.md`'s header
fields, `rNNN` count, escalation steps and *Not filed* section apply. Its *Issues* and
*Filed as* sections apply only when a packet finding is filed as an issue.

**Rejected.**

- *`docs/review/<branch>/rNNN.md`, as for stage branches.* One place for every review, and
  `docs/review/README.md`'s layout example already names `learn/git/reachability/`. Rejected
  because it keeps the learning apart from its evidence, which is the reason D-042 rejected a
  separate sparring repository, and because those rules are built for code reviews that file
  issues.

**Why.** CLAUDE.md §8 puts a packet's work beside its `README.md`, in whatever sub-folders it
needs. A review is part of that work.

**Consequences.**

- CLAUDE.md §8.4 *Review* cites this entry.
- `docs/review/README.md` *Layout* drops `learn/git/reachability/` from its example and points
  packet reviews here.
- `learn/README.md` *Packet folder* lists `review/rNNN.md`.
- First used by `cli/option-conventions` (`review/r001.md`).

**Revisit if.** Packet findings start being filed as issues routinely, so that the issue rules
become the main part of a packet review.

**Reference.** CLAUDE.md §8; D-041; D-042; `docs/review/README.md`.
