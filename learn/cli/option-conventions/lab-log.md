## Tool Versions

1. GNU bash - 5.2.37(1)
2. ls - 9.7
3. gcc - 14.2.0-19
4. python3 - 3.13.5
5. git - 2.47.3
6. getopt - 2.41.5 

## Guide Set

1. Long options are a deviation from the guidelines and in usch cases the OPTIONS
section in the help text should state so. `--dump-exit-codes` touches guideline 3
of the conventions.
3. The POISX guideline 10 states the first `--` which is not an option argument
should be treated as the "end of options" marker. `git` uses the `--` to
disambiguate revisions and paths and so cannot always be used to mark the end
of options. `git` instead provides `--end-of-options` for this.


## Stage 1


### Prediction

`ls *` prints a list of all files in cwd.

**Post Run**

Incorrect. Inetersting, it outputs something like `ls -l` but without the `-l`
file...

**Post Review**

The `*` is expanded by the shell before the call to `ls`. So `ls` is called like
`ls a b -l`. With the GNU reordering it gets processed like `ls -l a b` which is
why it prints only line for only `a` and `b` since the `-l` was consumed as an
option.

Notes:
- Setting `POSIXLY_CORRECT=1` does not reorder the options/operands and so
option parsing stops at `a` and `-l` is treated as an operand.
- Setting `LC_ALL=C` along with `POSIXLY_CORRECT=1` sorts the expansioon of `*`
based on the C locale so `-l` comes first, so it behaves the same as `ls *`
wihtout both of them set.
- Using `./*` expands to `./a ./b ./-l`, none of which are parsed as options
- Using a lone `--` specifically means "option parsing stops here" so whatever
`*` expands to are treated as operands

### Question

The user typed no option, yet one arrived. Where did it come from? Name the two
ways out you just used, and which guideline each relies on.

### Ans

The option came from `*`, which is an operand not an option. Per guideline 4, an
option must start with a single `-` and `*` doesn't.
The `ls -- *` says "end of options" ans then `*` which then lists all the files
(glob) - equivallent to `ls` - this is guideline 10.
`ls ./*` is the same as `ls` since `./*` is not an option and the `*` here acts
as a glob.
Looks like `ls *` runs a chain of common/useful options in cwd.


## Stage 2

### Prediction

1. `ls a -l`: Prints the long list format for `a`

2. `POSIXLY_CORRECT=1 ls a -l`: Give an error of unknown option `a` or that its not
a valid option format

**Post Run**

1 was correct, 2 was incorrect, since `a` is not an option it treats it as an
operand and since operands must follow options, `-l` is also an operand not an
option. Though this incorrect prediction points more to my lack of knowledge
regarding `ls` than of oprion parsing.

### Question

Which guideline does the first one break, and what did GNU have to do to argv to
make it work? (Guide question 2.)

### Ans

The first one breaks guideline 9. GNU reorders `argv` so that it behaves as if
all options were placed before the operand.


## Stage 3

### Prediction

1. `verbose` as the long option with operand `x`
2. `verbose` as the long optiop with operand `x`
3. Does not recognize option `ver`. `x` as the operand
4. `version` as the long option with operand `x`

**Post Run**

All corect except (3) which was partially right; didn't mention that it says the
option is ambiguous.

### Question

A script written against (2) worked. A new option arrived in (3). What happened
to the script, and who is at fault? Find the same story in gitcli(7).

### Ans

The script breaks since `ver` is an ambiguous option in (3). The fault is with
the script since the `getopt` contract states that the abbreviation must be
unique; implies it rests with the user not `getopt`.
In gitcli(7), this is explained with the `--option`, `--opt` story. It mentions
to use the full name in scripts so the ambiguity problem goes away but it
(should be) fine for manual interaction.

## Stage 4

### Prediction

1. `color` long option with `always` as the argument and `x` is the operand
2. `color` long option with both `always` and `x` as operands
3. Error as `color` needs an option-argument. `always`, `x` as operands

**Post Run**
(1), (2) correct, (3) incorect, not an error; `always` is parsed as the
option-argument; lines up with guideline 7 of POSIX, since it's mandatory, it has
to be the argument. 

`ls --color always` fails as it cannot find a file named "always" it isn;t being
read as an option-argument. Exit status is 2

### Question

Where did always go in (2), and why can a parser not do better? Which POSIX
guideline rules this out?

### Ans

`always` got parsed as an operand instead of an option-argument. Since the
option-argument is optional there is no deterministic way to know if `always`
was meant to be an operand or the argument. The POSIX guideline 7 makes optional
arguments mandatory so this is avoided entirely.

## Stage 5

### Prediction

1. `-l -v -- a`
2. `-l -v 'x' -- a`
3. `-v 'lx' -- a`

**Post Run**

All correct

### Question

In (3), what is lx? What does grouping cost the reader of a command line, and
would kramac need it if it never has short options?

### Ans

In (3) `lx` is the option argument to `v`. The reader would have to know if the
options took arguments and figure out from there what the arguments are. They
also need to know the "description" of each option which is not entirely clear
from just the single letter. `kramac` doesn't need grouping as it has no short
arguments yet.

## Stage 6

### Prediction

1. `hi`. The `hi` from `echo` is piped to `cat`s' `stdin` which it ouputs because
of the line `-` --option-- **operand**.
2. Exits 1. Unknown option `-l`.
3. Prints the contents of file `-l` which is empty
4. `from stdin` in `stdoiu`, same reason as (1).
5. `-l -- -l`, parsed the first `-l` as an option and the second one as an
operrand.

**Post Run**

> Missed recording, updated post review

All correct

**Post Review**

Updates:

1. Included missed record in "Post Run" section
2. A line `-` is an operand not an option (POSIX guideline 13)

### Question

In (5), how many -l options were parsed, and what became of the rest? (Guide
questions 3 and 4.)

### Ans

Only one `-l` was parsed as an option. The second one was parsed as an operand,
the lone `--` terminates "option lookup", the first `l` belongs to the `getopt`
command as an option argument for `-o`

## Stage 7

### Prediction

1. Unknown option.
2. Unknown option.
3. Unknown option.
4. Unknown option.
5. Unknown option.

**Post Run**

Assumed exit status of 2 for all of them. The 5 of them did fail with unknown
option but `ls` and `python` exited 2 while `cat` and `gcc` exited 1 and `git`
exited 129

### Question

Did any of them treat it as a file name? Which exit statuses agree with each
other, and how does kramac's KRM_EXIT_ERR_USAGE (2, D-035) sit among them?

### Ans

None of them treated it as a file name. `ls` and `python3` exit 2, `gcc` and
`cat` exit 1 and `git` exits 129. `kramac` agrees with `ls`/`python3`.

### The Curious Case of `gcc`

Initially when running it after the prediction, I put in the non-typo version
(I typo-ed the typo) and ran `gcc --dump-exit-codes` which unsurprisinlgy failed
but surprisingly did not mention `gcc: error: unrecognozed command-line option ...`
but instead just said `gcc: fatal error: no input files` - somewhoe it recognized
or "matched" `--dump-exit-codes` to something. I checked `gcc --help` and there
are is a `-pass-exit-codes` and some `--dump*` options (*  is wildcard), given
the rules not sure how this works out.

Assuming `gcc` uses `getopt_long_only` (becaause a lot of their options are just
`-long-option-here` (single quote)) I still can't gauge how that could be parsed.

Note, using the typo version `--dmp-exit-codes` does result in the "unknown
command-line option" output.
