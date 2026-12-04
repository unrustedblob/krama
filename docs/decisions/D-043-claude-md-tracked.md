# D-043 — `CLAUDE.md` is tracked in the repository

**Status:** Decided · **Session:** A-01 · **Spec:** n/a (process) — supersedes one consequence of
D-032

**Decided.** `CLAUDE.md` is removed from `.gitignore` and committed. From here on it changes through
ordinary commits, like any other document.

**Rejected.**

- *Keeping it ignored.* In its favour: the file governs an assistant, not the code, and nobody needs
  it to build or understand Krama. Rejected because the repository makes a claim — that the code was
  written by its author under a mentoring regime — and the rules of that regime are the evidence for
  the claim. An ignored file also can't be reviewed, diffed or bisected, and a fresh clone doesn't
  receive it (D-032 already recorded that cost).
- *Publishing it only in the README or on the site.* Visible, but a copy, and two copies drift
  (CLAUDE.md §1). PROJECT.md 2026-11-08 Friction 3 is that drift happening.

**Why.** Transparency. Once tracked, the file shows what the assistant was allowed to do and when
that changed. Together with the issue history, the Friction entries, the review files and the *Road
to Krama* posts, it is part of the evidence that the work was done rather than generated. The reason
does not depend on any one tool: all review happens in the Claude project, and the file reaches it
through the project context (`aside-notes-04` §8).

**Consequences.**

- D-032's consequence "CLAUDE.md is gitignored … a fresh clone does not receive it" no longer holds.
- STYLE.md §3.1 already lists `CLAUDE.md`, so it needs no change for this entry.
- The project context's copy becomes a mirror of the tracked file, not a second original. The
  1.1-versus-1.1 drift closes when this lands.
- Git history for the file starts at the commit that tracks it. Earlier versions exist only in the
  version header.
- PROJECT.md's *Deliberately incomplete* row for CLAUDE.md tracking is removed.

**Revisit if.** The file comes to hold something that shouldn't be public.

**Reference.** D-023; D-032; D-042; `aside-notes-04` §8.
