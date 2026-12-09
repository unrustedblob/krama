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

`ls a -l`: Prints the long list format for `a`

`POSIXLY_CORRECT=1 ls a -l`: Give an error of unknown option `a` or that its not
a valid option format

