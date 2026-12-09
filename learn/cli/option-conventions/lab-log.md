## Stage 1


### Prediction

`ls *` prints a list of all files in cwd.

**Incorrect** Inetersting, it outputs something like `ls -l` but without the `-l`
file...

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

