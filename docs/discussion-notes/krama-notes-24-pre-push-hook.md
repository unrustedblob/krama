# krama-notes-24 — the `pre-push` hook

**Dates:** 2026-11-22 → 2026-11-30 · **Branch:** `tool/commit-hook` · **Session:** 24 (D-045)
**Covers:** step 6 of the hook handover — what git hands `pre-push`, the outgoing range, the hook's
scope, its review (r003, r004) and fix — plus the docs and context housekeeping around it.

---

## 1. Starting state

- The handover (`claude/handover-tool-commit-hook-step6.md`, since deleted) was read and confirmed.
  Its §1 was already stale: the `wip` acceptance in `commit-msg` had been committed and pushed as
  `441d65c` minutes before the handover was written; note-23 followed as `85d9e86`.
- The project context was compared against the disk copy of every document note-23 leads to. All
  matched; nothing was rewritten.
- Two documents disagreed: COMMITS.md's `pre-push` note listed three markers while the handover and
  PROJECT.md listed four. `amend!` was added to the note, and PROJECT.md **Current** and its *Hooks*
  row were brought up to date (`91ca90e`).

## 2. What git hands `pre-push`

Found by printing it, predicting before each run:

- `argv`: the script path, the remote's name as given, and its URL. A non-zero exit aborts the whole
  push, every ref in it.
- One stdin line per ref: `<local ref> <local sha> <remote ref> <remote sha>`. Refs are full names
  (`refs/heads/main`, not `refs/main`); a tag push sends a line too.
- The **local sha** is the tip of what is being pushed — HEAD only when that branch is checked out.
  With a refspec (`HEAD~1:refs/heads/x`) the local ref field is written as given.
- The **remote sha** is the remote's live value for that one ref, asked during the push — not
  `origin/<branch>`. A ref the remote does not have gives forty zeros; a deletion has zeros as the
  *local* sha.
- Each stdin line keeps its newline; `print` adds another.

## 3. The outgoing range

- Three different hashes: the local tip (stdin), the remote's live value for one ref (stdin), and the
  **tracking refs** (`refs/remotes/<remote>/*`) — the machine's own snapshot of every branch the
  remote had at the last fetch or push.
- **Outgoing = reachable from the local sha, minus reachable from any of the remote's tracking refs.**
  Parent links point backwards, so a walk from B never reaches B's children; "reachable from B" was
  read backwards once and corrected.
- The stdin remote sha cannot be the lower bound: it covers one ref, and is zeros for a new branch. A
  first version special-cased zeros by passing the branch alone, which subtracted nothing and listed
  history to the root commit. With the tracking refs the special case disappears: one rule for new
  and existing branches.
- Staleness is safe: an old tracking ref subtracts too little and checks a few extra commits.
- `git rev-list <local sha> --not --remotes=<remote>` does the walk. The remote name comes from
  `argv[1]`, not stdin; the local sha, not the local ref name, is what is listed.

## 4. Parsing, and the calls' contracts

- `"".split("\n")` is `['']` — one empty field, not an empty list. `"".splitlines()` is `[]`, so an
  empty listing never enters the loop, and the trailing line break goes with it.
- `split(" ")` breaks the subject into words and fails on a one-word subject; `split(" ", 1)` keeps
  the subject whole. An empty-message commit prints as `<hash> ` (trailing space, checked with
  `repr`). `rstrip` on the whole output removes that space from the last line only, so the same commit
  yields two different lines depending on where it sits; `partition(" ")` returns
  `(hash, "", "")` for a bare hash and gives the same answer either way.
- `rev-list --format=…` prints a `commit <hash>` header line per commit; `--pretty=oneline` does not.
- `str.startswith` takes a tuple of prefixes.
- Arguments go to `subprocess.run` as a list. A command built by splitting a string breaks any
  argument holding a space — which is how r003's group 3 got through.

## 5. Scope — D-045

- **Allowlist of types** (refuse anything not starting with a COMMITS.md type) was weighed: it would
  have caught the untyped commits that motivated the branch, even after `commit --no-verify`.
  Rejected because a merge subject (`tool/commit-hook: …`) has no type, so the allowlist would need
  `commit-msg`'s merge rules too — a second validator, and two copies drift.
- `--no-verify` exists on both commands: `commit --no-verify` skips `commit-msg`, `push --no-verify`
  skips `pre-push`. No local hook is a guarantee; enforcement would need a server or CI.
- **Rule:** refuse outgoing subjects starting `wip`, `fixup!`, `squash!` or `amend!`; exact,
  case-sensitive prefixes. `WIP: x` and ` wip: x` pass — both need a deliberate `--no-verify` to
  exist. Every offender across every ref is reported in one message, with the fix stated once.
  A failed listing refuses the push.
- Recorded as **D-045** (owed as `DR-OWED-24-01` until written; the label is closed).
- `make check` stays out of the hook (D-041): it runs as the push gate, by hand.
- `[UnhandledError]` names the failed command and stops there, as in `commit-msg`: diagnosing a
  failing git command is not the hook's job.

## 6. Reviews

- **r003** (against `7b36cf1`, everything after `0380a11`): about seventy inputs in a scratch repo
  with a bare remote. `commit-msg`'s r002 inputs and new outliers (length boundaries, comment
  handling, label identity, octopus merges) all pass; r002's *Not filed* items are tracked. One
  finding, **group 3**: a `wip:` commit pushed to a remote path containing a space went through
  silently — the split arguments made `rev-list` fail, and its exit status was unchecked. Filed as
  **#26** by Claude Code from an approved title.
- **r004** (against `6876e1d`): 3.1 and outliers (`'` and `$` in the path, an unlistable hash, a
  failed listing followed by a clean line) all refuse as D-045 requires. #26 closes when the fix
  reaches `main`.
- Checked by the programmer: both hooks tracked as `100755`; `origin/main` holds no marker subject,
  so a mirror push to a fresh remote is not blocked by old history.

## 7. Context and the size of DECISIONS.md

- At 105 KB, DECISIONS.md is too large for Claude to read whole in one pass, which the project
  mirror requires. The programmer uploaded it; uploads land at the root with no folders.
- A ledger-plus-entry layout (`docs/decisions/README.md` as the index, one file per decision) was
  discussed: small files mirror cleanly and a session reads only the entries it cites. Not decided;
  uploading the `docs` folder is the stopgap.

## 8. Assessments (CLAUDE.md §8.1, §8.2)

| Concept | Score | Evidence |
|---|---|---|
| Branches as pointers, reachability | 3 → 5 | Placed a new branch's remote value at the commit it was cut from (3). Chose the right commits on a shape where "the branch it happened on" fails, but read reachability from the parent towards children (4). Collapsed new and existing branches into one rule once shown where tracking refs live (5). Mixed the stdin remote sha with the tracking refs twice before that |

| Language | Score | Evidence |
|---|---|---|
| Python | 5 | Chose `splitlines`, `partition` and `startswith(tuple)` after reading each call's contract; worked out `"".split` from the REPL. Indexing records by position and building `argv` from a string surfaced in review rather than before it |

The `git/reachability` ledger row still says 3.

## 9. Process friction

- **Claude was wrong twice in r003:** that a remote name could not hold a space (a path or URL can),
  and that a tag on a tree makes `rev-list` fail (it exits 0 with no output). The first was caught
  by building the input; the second is recorded in r004 as the reviewer's error.
- **"Ready" before it was committed, twice.** A review needs pushed commits; the hook was announced
  done while it was uncommitted, and later while a `wip:` commit sat on top. The second time the
  hook's own push check was what stood in the way.
- **A rebase detour:** a squash first ran into the already-pushed docs commit and was backed out
  with `reset HEAD~1` before anything was pushed.
- Running every claim in a scratch repo found the one real defect, and both of Claude's errors.

## 10. Owed

- **The `git/reachability` ledger row:** score 3 → 5, with the evidence in §8.
- **The note-23 §14 leftovers:** the COMMITS.md *Notes — deferred* heading; the review README's line
  for tool branches; STYLE.md §13's hooks row and line 8's spec path; the *Deliberately incomplete*
  rows (type and scope lists hard-coded in `commit-msg`; cleanup limits it cannot see); how a fresh
  clone gets `core.hooksPath`.
- **PROJECT.md:** **Current** rewritten and the branch's log entry, then the merge.
- **Later:** the DECISIONS.md layout (§7).

| Owed label | Became |
|---|---|
| `DR-OWED-24-01` | D-045 |
