# D-078 — kramac's command line follows POSIX §12.2, with long options only and `--` reserved

**Status:** Decided · **Session:** 29 · **Spec:** §9

**Decided.** kramac follows the Utility Syntax Guidelines of POSIX.1-2008, Base Definitions §12.2,
with these stated deviations:

- **Guideline 3.** Options are long only, spelled `--name` (GNU's form). There are no short options.
- **Guideline 10.** A bare `--` is a usage error. It is reserved, so that the POSIX meaning, the end
  of options, can be adopted later without changing a valid command line.
- **Guideline 13.** A lone `-` is a usage error. kramac does not read standard input, so the operand
  has no meaning yet.

Today, options take no option-arguments. Any other argument that starts with a single `-` is a
usage error, reserved for short options; a file whose name starts with `-` is named as
`./-x.krm`. An unknown option exits `KRM_EXIT_ERR_USAGE`. The valid command lines are
`kramac <file>` and `kramac --dump-exit-codes` (D-075); any combination is a usage error.

**Rejected.**

- *Any argument that is not a known option is a path.* The behaviour before this entry, and the
  simplest. Rejected because a mistyped option then exits `KRM_EXIT_ERR_INPUT`, as a missing
  file, which contradicts what `KRM_EXIT_ERR_USAGE` claims to cover.
- *GNU reordering.* Options may be appended in any order, after operands. Rejected because an
  operand can silently become an option: a shell glob that expands to a file named `-l` passes it as
  an option.
- *GNU abbreviation.* Shorter command lines. Rejected because every new option can break a command
  line that worked (`gitcli(7)`), and prefix matching lets a typo through without a word.
- *GNU optional option-arguments.* A default, with a variant spelled `--lex=detail`. Rejected because
  no parser can tell an optional option-argument from an operand. The `=` form alone parses without
  ambiguity, so a mandatory `--name=value` stays open.
- *`--` as end of options now.* Nothing needs it while no option takes an operand.

**Why.** POSIX is the most constrained published rule set for options, so following it is the
dogmatic start that principle 4 asks for. Each reserved form — `-x`, `--`, a lone `-` — is an
error today, so giving it a meaning later is a relaxation that does not reinterpret a valid
command line.

The guideline-3 deviation follows from the same principle. kramac has one option,
`--dump-exit-codes`, and it is long. Adding short options now would mean deciding, before any
evidence, which options are used often enough to earn a short form (`-l` beside `--lex`, say), and
then every rule short options bring with them: grouping, option-arguments attached or separate, and
the reserved `-W`. Long only is the narrowest set that covers the one option there is. Short options
arrive by a later entry, when a need shows which ones earn them.

**Consequences.**

- **Spec §9** becomes kramac's OPTIONS text: the valid command lines, and each deviation stated by
  guideline number, as POSIX's `echo` states its own.
- **The `args` stage gains cases:** `-`, `-x`, `--`, an unknown `--option`, the flag with a path in
  either order, and `./-x.krm`.
- **`KRM_EXIT_ERR_USAGE`'s comment** ("an option it does not accept") holds as written.
- **D-038 is unchanged:** nothing here needs an interface outside POSIX.1-2008.
- **`--help` and `--version`**, which the GNU Coding Standards require, are not adopted. They
  arrive when a need does.

**Revisit if.** An option needs an argument; short options are wanted; kramac reads standard input,
which gives a lone `-` its guideline-13 meaning; or an option needs to pass operands through,
which gives `--` its meaning.

**Reference.** POSIX.1-2008 Base Definitions §12.2; glibc manual, "Argument Syntax"; Solaris
`Intro(1)`, CLIP; `gitcli(7)`; `learn/cli/option-conventions/` (`summary.md`, `review/r001.md`);
D-035; D-038; D-049; D-075.
