# D-045 — `pre-push` refuses local-only markers and checks nothing else

**Status:** Decided · **Session:** 24 · **Spec:** n/a (process) — detailed in COMMITS.md *Notes —
deferred* (the `pre-push` note)

**Decided.** `tools/hooks/pre-push` reads the subjects of the commits leaving the machine: for each
ref pushed, every commit reachable from its local SHA and from none of the remote's tracking refs.
It refuses the push if any subject starts with `wip`, `fixup!`, `squash!` or `amend!`. The match is
an exact, case-sensitive prefix of the subject as git stores it, so `WIP: x` and ` wip: x` are not
markers. Every offending commit, across every ref in the push, is named in one message, followed by
the fix (`reset --soft` or `rebase -i`). A deletion sends nothing and is skipped. If the outgoing
commits cannot be listed, the push is refused: a check that cannot run does not pass. Nothing else
about a subject is checked — that is `commit-msg`'s job.

**Rejected.**

- *An allowlist of COMMITS.md's types, refusing any subject that does not start with one.* It would
  have stopped the two untyped commits that reached `ground-up` (`krama-notes-23` §1) even after a
  `commit --no-verify`. Rejected because it makes `pre-push` a second message validator. A merge
  subject such as `tool/commit-hook: …` starts with no type, so the allowlist would need the merge
  patterns and the label rules as well: a copy of `commit-msg`, kept in step by hand, and two copies
  drift.
- *Matching only the `wip` type's shapes, `wip:` and `wip(`.* It agrees with `commit-msg`, which
  treats `wip` as a type. Rejected: a bare `wip`, the commonest spelling of all, would pass, and
  anything else starting `wip` can reach `pre-push` only through `--no-verify` anyway.
- *Case-insensitive matching, or ignoring leading whitespace,* so that `WIP: x` and ` wip: x` are
  refused too. Rejected: git writes `fixup!`, `squash!` and `amend!` in lowercase at the very start
  of the subject, COMMITS.md defines `wip` in lowercase, and both spellings need
  `commit --no-verify` to exist. The hook guards against mistakes made inside the conventions, not
  against a deliberate bypass of them.
- *`main..local` as the outgoing range.* It misses commits whenever local `main` is ahead of the
  remote's: a branch cut from it sends `main`'s unpushed commits too (`krama-notes-23` §7).
- *The remote SHA on the hook's stdin as the range's lower bound.* It is the remote's live value,
  but it names one ref only, and it is all zeros for a new branch, leaving nothing to subtract. The
  tracking refs cover every branch the remote holds, so one rule serves new and existing branches.
- *Reporting only the first offending commit.* Each fix would reveal the next one on the next push.
- *Letting the push through when the outgoing commits cannot be listed.* Rejected: r003 group 3
  showed a `wip:` commit reaching the remote that way, with no message.

**Why.** No local hook is a guarantee: `git push --no-verify` skips `pre-push` just as
`git commit --no-verify` skips `commit-msg`. A hook catches mistakes, not a determined bypass. The
mistake this workflow actually makes is pushing a local-only commit by accident, which Rule 3 and
Rule 4 (D-041) make permanent. The cheapest check that stops it is worth more than a broader one
that duplicates the other hook. Tracking refs are a snapshot, and a stale one only adds commits to
the check, which is the safe direction.

**Consequences.**

- `commit-msg` and `pre-push` keep separate jobs. A malformed subject without a marker, made with
  `commit --no-verify`, is pushed; only a server-side check or CI could stop it.
- COMMITS.md's `pre-push` note lists the four markers. The hook holds its own copy, kept in step by
  hand, like `commit-msg`'s tables.
- A push to a remote with no tracking refs — a URL, or a newly added remote — checks the branch's
  whole history. `origin/main` was checked on 2026-11-29 and holds no marker subject, so old history
  does not block a mirror push.
- The hook must fail closed when listing fails; until the r003 group 3 fix lands, it does not.

**Revisit if.** A second contributor or CI arrives, and a server-side check can replace the local
guard (D-041's own trigger). Git gains another autosquash marker. Or a marker spelling outside the
four turns up on a pushed commit.

**Reference.** githooks(5), `pre-push`; git-rev-list(1), `--not` and `--remotes`; git-commit(1),
`--fixup`; `krama-notes-23` §7; review r003; D-041.
