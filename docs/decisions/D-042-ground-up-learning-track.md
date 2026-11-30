# D-042 — `/ground-up`: a parallel learning track, assessed, outside the transpiler

**Status:** Decided · **Session:** A-01 · **Spec:** n/a (process) — refines D-023; CLAUDE.md §8

**Decided.** CLAUDE.md gains §8, `/ground-up`: a declinable detour for one concept, run as a
learning track parallel to the milestones and belonging to none of them. Claude estimates
understanding of any concept that comes up, on an anchored 1–10 scale with the evidence stated, and
requests a packet below 7, naming a topic and a scope. An accepted packet runs through reading, a
guide set and, where the scope includes code, sparring in one of C, C++, Zig, OCaml, Go or Rust.
Code is reviewed until no concept finding is open and no language misuse remains, and C code must
also reach fluency 7. Only then is a held-back check set issued. Clearing needs 7 on the check set
plus a written summary, and the programmer confirms the release. Declines are recorded and never
erased.

Everything the track produces lives under `learn/`: a folder per topic, a folder per packet inside
it, the packet as that folder's `README.md`, and one ledger, `learn/README.md`, with topic, scope
and language columns. Each packet runs on its own branch, `learn/<topic>/<packet>`, and may outlive
any number of stage branches. Sparring C is held to STYLE.md like all other C in the repository.

**Rejected.**

- *Leaving it informal, with PROJECT.md's "friction drives exercises" convention as the only
  mechanism.* It already exists and costs nothing. Rejected on its record: the alignment exercise
  was scheduled on 2026-09-17 and carried forward untouched in every log entry since. A convention
  with no entry point and no exit condition gets deferred indefinitely.
- *`/ground-up` as a fifth role.* Roles are sticky and hold until another is named. A packet has its
  own exit condition and then returns to whatever role was standing.
- *A single question set, given either before or after the work.* Given before, it steers the
  reading (the pretesting effect) but lets the assessment measure whether the questions' answers
  were found. Given after, it measures honestly (retrieval practice) but leaves the work unaimed.
  Split instead: a guide set up front, and a different check set held back.
- *A tighter trigger: request only for concepts the active work depends on.* Fewer interruptions.
  Rejected because the request is declinable: a loose trigger costs one sentence of judgement,
  while a tight one hides gaps the programmer might have wanted to close. The proposed scope keeps
  it cheap.
- *Requiring each language's fluency target before the check set.* Rejected: a first exercise in a
  new language would turn into a fluency programme, and the concept would wait behind the syntax.
  The gate is correct usage, not fluent usage — except in C, the language of the work, where the
  floor is 7.
- *Measuring language fluency by working without references.* It can't be observed, and it measures
  the wrong skill. What separates 6 from 7 is knowing which questions a call's contract raises.
  Consulting a reference never lowers a score.
- *A separate sparring repository.* Practice code in five other languages would stay well away from
  `kramac`. Rejected on indirection: PROJECT.md would link into another repository, every packet
  would mean switching between two, and the learning would sit beside the evidence rather than
  inside it.
- *Scoping STYLE.md to `src/` and `tests/`.* Lighter, since include-guard rules mean little in a
  toy program. Rejected because CLAUDE.md §1 already says STYLE.md governs "the C written in this
  repo", and practice code is where the transpiler's habits are built.
- *Running a detour on the stage branch that surfaced it, with `m<N>/learn-<concept>` only for
  backward runs.* The first design: a stage's merge would show the gap beside the code that needed
  it. Rejected because the track belongs to no milestone. On a stage branch, an open packet either
  holds the merge until it clears or is cut short to let it through, and a packet can outlive the
  stage that raised it. A milestone number in a learning branch's name says something untrue.
- *A flat `learning/<concept>/` with `learning/LEDGER.md`.* Rejected: a second packet on the same
  topic needs a sibling, not a rename, and `LEDGER.md` is one more name to remember. A folder's
  `README.md` is what GitHub renders when the folder is opened, so the ledger is the page a visitor
  sees at `learn/`.
- *`learn(<concept>)` as a scoped commit type.* Rejected: sparring work does not divide cleanly by
  concept — an exercise under memory may teach alignment — so the scope vocabulary would be
  open-ended. The type is unscoped, like `build`.
- *Hare, TypeScript, Haskell, Swift, Ada/SPARK, Odin or Gleam as sparring languages.* Hare shares
  C's paradigm and is the language Claude assesses least reliably. TypeScript's types are erased
  over a dynamic runtime. Haskell's laziness is a detour of its own. Swift (reference counting) and
  Ada/SPARK (proving the absence of overflow) had real merit and remain candidates. Odin overlaps
  Zig. Gleam reads most familiarly but has no mutation and no loops, so cursor-and-buffer problems
  become lessons in the language rather than the concept; OCaml carries the compiler material.

**Why.** The project's aim is the experience of building, and gaps compound: alignment was
misunderstood twice before it was worked by hand. A mechanism that makes gaps visible, leaves the
decision with the programmer, and demands evidence at both ends turns friction into practice.
Sparring outside C tests whether a concept has been learned or only its C spelling. Running it as a
separate track keeps it from costing the main line its momentum, which is what would make the
programmer decline it.

**Consequences.**

- CLAUDE.md goes to 1.2. §8 is added; §2 gains a line on `learn/` (Claude writes its prose, never
  an exercise's code) and a paragraph stating that workflow help — commit messages, review files,
  issue text, git and `gh` steps — is not project code; §5's preamble, §7 and the closing
  reference are updated. The anchor tables live in
  CLAUDE.md because they govern how Claude scores; the ledger records the results and defines its
  own columns.
- STYLE.md §3.1's layout gains `learn/`, with a version bump. Where a STYLE.md rule means nothing
  in a sparring program, that is raised as an amendment, not quietly skipped.
- **The gate never builds sparring code.** `make check` must not need Zig, OCaml, Go or Rust, on the
  principle of D-037: Python is a test-side requirement, never a build requirement. Each exercise
  builds on its own. Whether the format gate sweeps C under `learn/` is checked against the
  Makefile, not assumed.
- `.gitignore` gains each sparring language's build output.
- **COMMITS.md gains learning branches.** `learn/<topic>/<packet>` is the one exception to
  short-lived branches, merged with `--no-ff` when the packet reaches a final status. No branch may
  be named `learn` or `learn/<topic>`, because Git stores refs as paths. The deferred merge hook
  gains a third pattern.
- **The ledger is shared by every packet branch.** Two open branches that each add a row conflict in
  `learn/README.md` at merge. Under the one-active-packet limit (CLAUDE.md §8.7) this is rare, and
  the resolution is keeping both rows.
- A declined packet has no branch; its ledger row is committed on the branch the session is on.
- `PROJECT.md` gains two duties: a declined request is noted under **Didn't**, and an open or paused
  packet is named in **Current**.
- **Publishing.** The written summaries are *Road to Krama*. They were first planned for the GitHub
  wiki (`aside-notes-01` §8.4). `aside-notes-04` §7 moved them to GitHub Pages before this entry
  landed, and that is what applies. Either way, the free plan needs the repository to stay public.
- D-023 stays `Decided`. This entry extends it rather than replacing it, following D-024 and D-027,
  which refine D-003.
- Nothing here touches `src/`, `tests/` or the build.

**Revisit if.**

- Declines outnumber acceptances over a stretch. The trigger is then too loose to tell anything.
- Scores stop moving after clearances: the check set is measuring something other than
  understanding.
- A language slot goes unused for a whole milestone.
- Packet branches start conflicting routinely in the ledger — then the ledger is in the wrong place.

**Reference.** Bjork, *desirable difficulties*; the pretesting effect and the testing effect
(retrieval practice); interleaving; the Feynman technique; D-023; D-037; D-041; PROJECT.md
*Conventions* ("friction drives exercises"); `aside-notes-01`, `aside-notes-04` §7.
