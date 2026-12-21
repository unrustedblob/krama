# D-076 — A check set's questions live in the packet README; its answers in `check-set.md`

**Status:** Decided · **Session:** 29 · **Spec:** n/a (process) — CLAUDE.md §8.5

**Decided.** When a packet's check set is issued, its questions are added to the packet's
`README.md` under `## Check set`. The answers go in `check-set.md` in the packet folder, by
question number.

**Rejected.**

- *Questions and answers together in `check-set.md`.* Each answer sits directly under its
  question, which is easier to read and to review. Rejected because the README then no longer
  shows the whole packet, and the held-back set no longer sits beside the guide set it must differ
  from (CLAUDE.md §8.5).

**Why.** The README is the packet because Claude carries nothing between sessions (CLAUDE.md
§8.4). A check set kept only in a chat, or in a throwaway document, is lost to the next session.

**Consequences.**

- CLAUDE.md §8.5 cites this entry.
- `learn/README.md` *Packet folder* lists `check-set.md`.
- First used by `cli/option-conventions`.

**Revisit if.** A packet needs more than one check set, for example after a failed attempt, and
one section in the README no longer holds them clearly.

**Reference.** CLAUDE.md §8.4, §8.5; D-042.
