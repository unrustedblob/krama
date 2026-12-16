# 1

## 1 `sort -o out.txt in.txt`

Under POSIX

- `o` option
- `out.txt`: option argument
- `in.txt`: operand

Under GNU

- `o` option
- `out.txt`: option argument
- `in.txt`: operand

## 2 `sort in.txt -o out.txt`

Under POSIX

- All are operands

Under GNU

- `o` option
- `out.txt`: option argument
- `in.txt`: operand

GNU reorders the arguments while POSIX doesn't so in (2) POSIX finds `out.txt`,
an operand and proceeds to treat everything after it as an operand.

---

# 2

Under GNU defaults `rm *` would reorder `a b -i` to `rm -i a b` which would
prompt for removing files `a` and `b`. The file `-i` is not considered since the
`-i` from the expansion of `*` is treated as an option. When POSIXLY_CORRECT is
set, it removes all 3 files since `a` is an operand and everything after it is
treated as an operand including `-i`.
This depends on the locale for sorting, setting `LC_ALL=C` would order it
`-i a b`; the GNU case now has nothing to reorder.

---

# 3

Under `kramac` conventions as written in summary.md, an option argument is not
accepted and is treated as a usage error.
Let's assume it did accept option-arguments, following the principles the rule
would take a shape like:

```
kramac --option[=argument[,argument...]]
```
So the option arguments start after the `=` as a comma-separated (no space in
between) list. This helps remove the ambiguity of how the handwritten parser
could spot an option-argument.

```
kramac --option=arg file # arg is the option-argument for option
kramac --option file     # use the default value, file is an operand never an
                         # option-argument
```

The above design is driven by findings in Stage 4 of the lab; `color` taking an
optional argument and the parser defaulting to `always` as an operand instead of
the option-argument in `--color always`.

Given the above, `pack --level=9` would be the way a user would request for a
comopression level 9.

`pack --level a.txt` would default level to 6 and treat `a.txt` as the operand.

---

# 4

Since `kramac` only accepts a single file, assuming the Makefile also runs
`kramac` for each file so `kramac file1.krm`, `kramac file2.krm`...

This depends on the glob. If it's  `*.krm` then when it runs for `-v.krm` it
flags a usage error as `-` is reserved for when short options arrive.

Stage 1 `ls *` does work with short options and with the reordering, `-l` is
treated as an option with `a` and `b` as files/operands. Both short options and
reordering are not allowed for `kramac` options.

The Makefile should pass `./*` meaniong `-v.krm` would be passed to `kramac` as
`kramac ./-v.krm` which is valid and `-v.krm` is read as an operand. 

---

# 5

If `kramac` only has long options then treating `-name` and `--name` as the same
could be considered acceptable since there is no  `-n/a/m/e` options anyway and
missing a `-` (typo) still does the expected thing e.g., `kramac -lex` lexes,
so does `kramac --lex`; `lex` is the significant part of it and it makes it so
finding a `-` while parsing the arguments says "this is an option" and doesn't
need to do a forward check to check for the second `-`.
Golang has short options and so simply stops grouping otherwise `-name` would
run `-n -a -m -e` instead of `--name` (assuming they follow/use `getopt_long_only`).
Given the above, the simplest situation that would make it problematic is when
short options do arrive. The design would then hinge on disallowing grouping to
prevent any conflict. This also creates a problem if `kramac` wants to (as it
does) keep things as close to POSIX as possible and ensure `-name` and `-n ame`
(`ame` is the option-argument for option `n`) to work the same way (POSIX
convention 12/2.a). Allowing `-name` to work as `--name` means breaking two
POSIX conventions - grouping and manner of accepting option-arguments.

---

# 6

The main issue with keeping `--` reserved and raising a usage error is that it
is no longer possible to write `kramac -- *` or a set of files. Granted `kramac`
only takes one file now but when this does extend to support more than one file
tools like the test driver and `make` benefit from this as it providesw a nice
safeguard to option-like filenames (more the test drtiver really).

---

# 7

A possible future `kramac` command line that could put it in `git`'s position
could be one where certain arguments need to be passed to a C compiler. Krama
transpiles to C and still needs to be compiled by a C compiler. So the situation
could arrive where `kramac` could have arguments that are needed to be passed to
a C compiler invocation (say `gcc`).

```
kramac --transpile file -- -DSOME_MACRO
```
In the above everything after `--` should be passed to `gcc` as its arguments
(in a subprocess call perhaps). So it's possible to use `--` to disambiguate
where the operands for `kramac` end and where the options for `gcc` begin. The
other option would be to use `cc-options` followed by a comma-separated list.

```
kramac --transpile --cc-options=-DSOME_MACRO,-march=native file
```
The above just doesn't look as clean and is arguably more processing work for
the `kramac` argument parser. The comma-separated list also brings in a problem.
Below is an example that compares the two forms.

```
# Form 1
kramac --transpile --cc-options=-fsanitize=address,undefined,leak file

# Form 2
kramac --transpile file -- -fsanitize=address,undefined,leak
```
- Form 1 has a problem, the parser cannot distinguish `undefined`,`leak` as
option-arguments of `fsanitize` or separate options themselves. They could be
passed to `gcc` as `gcc -fsanitize=address undefined leak`.

- With form 2, this problem goes away since every operand is passed directly to
`gcc` as written; it's saying "everything after `--` are the command line arguments
to `gcc` so take all of it and call `gcc` with it".

## Note on using `--`

Given `kramac`'s lean towards being POSIX convention compliant and that most likely
the operands that would be passed to it are files, I'm making an inference based
on two rules:

1. Every `kramac` option starts with a `--`. Even with short options, the inference
holds, so `-` also works here.

2. Option-arguments are mandatory. If and when short options do arrive it's
`-o arg` and `arg` is never an operand. For long options I'll follow the model
from question 3 `--option=argument`; `--option argument` always parses `argument`
as an operand.

### Inference

(1) and (2) reduces the need for `--` in the POSIX sense, when the parser encounters
the first argument without a `-` prefix it knows it's an operand. So I'm inferring
that reusing `--` for separating `kramac` and `cc` arguments would be less intrusive
as the POSIX meaning of `--` should be a rare occurrence.

> This still keeps things dogmatic, it still uses `--` for one purpose so a
marker for end of options would still be needed. One option is to use the bare
`-` for this if `kramac` doesn't read from `stdin`. `-` at the end with nothing
after it could still imply `stdin` if needed.
>
> Of course a simple `--end` also solves it without the above.

---
