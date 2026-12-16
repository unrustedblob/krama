# Command-line option conventions — packet

**Ledger:** `cli` / `option-conventions` · score at open **6** · opened 2026-12-08
**Branch:** `learn/cli/option-conventions`
**Surfaced by:** `m1/dump-exit-codes` — kramac's first option, `--dump-exit-codes` (D-075), and
item 20 of that session: an unknown `--option` exited `INPUT` while `USAGE`'s comment claimed it
**Scope:** reading + lab — commands to run in a throwaway directory, no program to write; ends in a
short written summary
**Evidence at open:** reached "a leading `-` is an option" unprompted, checked it against gcc and
zig, and knew POSIX allows file names that start with `-`. Held that GNU "almost completely
supports POSIX"; it departs in three places. Did not know the conventions had a standard behind
them.

**Why this packet exists.** kramac will grow options (`--verbose`, `--lex`, `--transpile`, perhaps
short forms). The convention they follow is being chosen now (DR-OWED-29-01), before an abstraction
is built around it. This packet records what was checked before choosing.

---

## Brief

Every command-line tool answers the same questions: what is an option, what is an operand, where
does one end and the other begin, and what happens to an argument nobody expected. POSIX answers
some of them for single-letter options. GNU answers more, for long options, and in doing so breaks
a few of POSIX's rules. Other tools (Sun's CLIP, git, Go) chose differently again. This packet reads
the rules, then makes each one fail in front of you, so the choice for kramac is made knowing what
each rule costs.

## Guide set

The aim, phrased as questions. Answer them in `lab-log.md` as the reading and lab answer them.

1. Does POSIX *forbid* long options, or does it simply not define them? Which guideline does
   `--dump-exit-codes` touch?
2. What exactly does GNU add, and which of its additions conflict with POSIX?
3. What problem does `--` solve, and why did git need a second marker?
4. What should a lone `-` mean, and what follows for a tool that does not read standard input?

## Reading

Read in this order. Each is free and was checked reachable on 2026-12-08.

- **POSIX.1-2008, Base Definitions §12** —
  <https://fog.misty.com/perry/osp/susv4/basedefs/V1_chap12.html>.
  §12.1 gives the vocabulary (option, option-argument, operand); §12.2 gives the fourteen
  guidelines. Issue 7 is the edition D-038 targets. Short, and everything below is written against
  it. Read before stage 1.
- **POSIX Rationale §A.12** —
  <https://fog.misty.com/perry/osp/susv4/xrat/V4_xbd_chap12.html>.
  Why each guideline exists, and where historical utilities were allowed to break them. Read it for
  the reasons, which are what you weigh when deciding where kramac departs.
- **glibc manual, "Argument Syntax"** —
  <https://www.sourceware.org/glibc/manual/2.42/html_node/Argument-Syntax.html>.
  The GNU layer on one page: long options, `--name=value`, abbreviation, reordering. Read before
  stage 2.
- **GNU Coding Standards §4.8, and the Table of Long Options** —
  <https://www.gnu.org/prep/standards/html_node/Command_002dLine-Interfaces.html>,
  <https://www.gnu.org/prep/standards/html_node/Option-Table>.
  GNU's policy rather than its parser: follow POSIX, spell common options the same everywhere,
  always provide `--version` and `--help`. The table is a naming reference for kramac's options.
- **Solaris `Intro(1)`, the CLIP section** —
  <https://docs.oracle.com/cd/E23823_01/html/816-5165/intro-1.html>.
  Sun's answer to the same question: GNU-style long options with the POSIX conflicts and the
  ambiguous constructs removed. The nearest prior art to the proposal on the table. Read the POSIX
  guidelines it restates, then its own from 14 on.
- **Oracle `getopt_long(3C)` / `getopt_clip`** —
  <https://docs.oracle.com/cd/E19082-01/819-2243/6n4i0992l/index.html>.
  The NOTES section lists, one by one, how CLIP's parser differs from GNU's.
- **Linux `getopt_long(3)`** — <https://man7.org/linux/man-pages/man3/getopt_long.3.html>.
  Read the SYNOPSIS and STANDARDS lines against D-038.
- **`gitcli(7)`** — <https://git-scm.com/docs/gitcli/2.50.0>.
  A case study: what happens when `--` is already spent on something else, and what abbreviated
  options cost once a program grows.
- **Command Line Interface Guidelines, "Arguments and flags"** —
  <https://clig.dev/#arguments-and-flags>.
  A modern, opinionated summary written from practice. A counterweight to the standards.
- **Go's `flag` package** — <https://pkg.go.dev/flag>.
  A deliberate departure: one dash or two mean the same, and there is no grouping. Read for what is
  given up by leaving POSIX.

---

## Lab

### Rules for the lab

- **Predict, then run.** Before each step marked **▶ predict**, write the prediction in
  `lab-log.md`, then run it and write what happened. A wrong prediction is the most useful line in
  the log.
- **Work in a throwaway directory outside the repository**, for example `~/opt-lab`. Only
  `lab-log.md`, `summary.md` and `check-set.md` live in `learn/cli/option-conventions/`.
- Record at the top of the log: `bash --version`, `ls --version`, `gcc --version`,
  `python3 --version`, `git --version` and `getopt --version` (util-linux's `getopt(1)`, which
  wraps the same parser as `getopt_long(3)` and is how this lab exercises it without writing code).
- After every command whose outcome is a failure, also record `echo $?`. Whose exit status it is
  matters (PROJECT.md Friction, 2026-09-18).

### Stage 1 — data that becomes an option

```
mkdir ~/opt-lab && cd ~/opt-lab
touch a b
touch -- -l
```

**▶ predict** what `ls *` prints. Run it. Then `ls -- *` and `ls ./*`.

> Log question: the user typed no option, yet one arrived. Where did it come from? Name the two
> ways out you just used, and which guideline each relies on.

### Stage 2 — options after operands

**▶ predict** each, then run:

1. `ls a -l`
2. `POSIXLY_CORRECT=1 ls a -l`

> Log question: which guideline does the first one break, and what did GNU have to do to `argv` to
> make it work? (Guide question 2.)

### Stage 3 — abbreviation, and the option added later

`getopt` prints how it parsed the arguments. `-o ''` means no short options; `-l` lists the long
ones.

**▶ predict** each, then run:

1. `getopt -o '' -l verbose -- --verb x`
2. `getopt -o '' -l verbose -- --ver x`
3. `getopt -o '' -l verbose,version -- --ver x`
4. `getopt -o '' -l verbose,version -- --version x`

> Log question: a script written against (2) worked. A new option arrived in (3). What happened to
> the script, and who is at fault? Find the same story in `gitcli(7)`.

### Stage 4 — the optional option-argument

`::` after a name makes its argument optional; `:` makes it required.

**▶ predict** each, then run:

1. `getopt -o '' -l color:: -- --color=always x`
2. `getopt -o '' -l color:: -- --color always x`
3. `getopt -o '' -l color: -- --color always x`

Then, with real tools: `ls --color always`, and note the exit status.

> Log question: where did `always` go in (2), and why can a parser not do better? Which POSIX
> guideline rules this out?

### Stage 5 — grouping

**▶ predict** each, then run:

1. `getopt -o lv -- -lv a`
2. `getopt -o lv: -- -lvx a`
3. `getopt -o lv: -- -vlx a`

> Log question: in (3), what is `lx`? What does grouping cost the reader of a command line, and
> would kramac need it if it never has short options?

### Stage 6 — `--` and the lone `-`

**▶ predict** each, then run:

1. `echo hi | cat -`
2. `cat -l`
3. `cat -- -l`
4. `echo 'print("from stdin")' | python3 -`
5. `getopt -o l -- -l -- -l`

> Log question: in (5), how many `-l` options were parsed, and what became of the rest? (Guide
> questions 3 and 4.)

### Stage 7 — the unknown option

Each of these is a typo for an option the tool does not have. **▶ predict** what each does, and its
exit status, then run:

1. `ls --dmp-exit-codes`
2. `cat --dmp-exit-codes`
3. `gcc --dmp-exit-codes`
4. `python3 --dmp-exit-codes`
5. `git --dmp-exit-codes`

> Log question: did any of them treat it as a file name? Which exit statuses agree with each other,
> and how does kramac's `KRM_EXIT_ERR_USAGE` (2, D-035) sit among them?

---

## The summary

Write `summary.md`, in your own words, a page at most:

1. The convention kramac should follow, stated as rules someone else could implement.
2. For each of GNU's three departures from POSIX — reordering, abbreviation, optional
   option-arguments — what it buys, what it costs, and whether kramac takes it.
3. What a lone `-` and a `--` mean to kramac today, and why.
4. What the choice means for the parser, given D-038 and the `getopt_long(3)` STANDARDS line.

The summary feeds DR-OWED-29-01 and its answers to items 22–24 of the session that opened this
packet. It is reviewed with the log; the check set is held back until then (CLAUDE.md §8.5).

---

## Check set

Issued 2026-12-15, once every *concept* finding from the review was settled
(CLAUDE.md §8.5). Answer in `check-set.md` in this folder, citing each question
by number, in your own words and with the reasoning shown. Each question names
the level it probes. The score is the highest level answered solidly with every
level below it also solid.

1. **[5–6]** `sort -o out.txt in.txt` and `sort in.txt -o out.txt`. Name the
   role of each argument (option, option-argument, operand) under POSIX, then
   under GNU. Where do the two readings differ, and why?
2. **[5–6]** A directory holds `a`, `b` and a file named `-i`. What does `rm *`
   do under GNU defaults, and under `POSIXLY_CORRECT=1`? Does the answer depend
   on anything besides `rm`?
3. **[7–8]** A tool `pack` takes a compression level that should default to 6
   when the user gives none. Under kramac's convention, specify how a user asks
   for level 9, what `pack --level a.txt` means, and how the default is reached.
   Say which stage of the lab ruled out the obvious design.
4. **[7–8]** A Makefile runs kramac on every file a glob finds. Someone adds
   `-v.krm` to the directory. What does the build show under kramac's rules, how
   does that differ from what `ls *` showed in stage 1, and what should the
   Makefile pass instead?
5. **[9–10]** Go's `flag` package treats `-name` and `--name` alike and has no
   grouping. Give one situation where that model would serve kramac better than
   its current convention, and one where it would be the wrong choice.
6. **[9–10]** kramac makes a bare `--` a usage error so a later meaning stays
   open. Argue the other side: who is hurt by that choice today, and with which
   idiom? When would reserving `--` be the wrong call?
7. **[9–10]** git needed `--end-of-options` because `--` already had a job.
   Describe a future kramac command line that would put kramac in git's
   position, and say which marker you would give which job.
