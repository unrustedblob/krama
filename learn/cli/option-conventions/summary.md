# Summary

## 1. `kramac` Option Convention

### Reiterating Principles

> The list below is as of this writing, the full (and valid) set will be
available in docs/decisions/README.md - the decisions ledger. 

1. Follow the straight and narrow until a real fork.
2. A construct is added only when a real need calls for it.
3. When in doubt, prior art first — good and bad.
4. Every construct starts dogmatic and may be relaxed to pragmatic. [...]

### Current State

Currently `kramac` has 2 situations:

1. Accept **only** a file as input
2. Accept **only** the option `--dump-exit-codes` - Dump information about the
exit codes to `stdout`

So the usage would look somehting like the below, per POSIXs' mutually exclusive
options idiom:

```
Usage:
  kramac <path-to-file>
  kramac --dump-exit-codes
```

There is no `--help` or `--version` option so the message yet.

There are no short options, just the one long option so `kramac`can't follow
the POSIX conventions of only single character flags. Given principle (4) it
would mean the opposite, `kramac` only has long options until a DR states
otherwise. The only option also requires no option-arguments so `kramac`s long
options don't have arguments.

### Convention (for Now)

- `kramac` accepts only long options
- Long options follow the GNU pattern `--long-option`
- `kramac`s options do not take arguments

> Given the pedantic nature of all of this, a rule that `kramac`s options can't
have operands following it could have been written but `--lex` is (most likely)
the next option in the pipeline and that requires a file to follow it so that
rule has been left out.

## 2. GNU Departures from POSIX

1. The available option takes no arguments and can't have any oeprands
following it - given principles (1), (2) and (4), `kramac` doesn't "handle" them.
So a `kramac --long=arg` is just one arg `long=arg` which matches nothing and
prompts usage.
2. Given there is only one option, having more than one is also a usege error;
thre's nothing to reorder and again given principle (4) - `kramac` won't (can't)
reorder the options.
3. Abbreviations at this point do seem to make sense a `--dump` doing what the
full command spells but that breaks principle (4) as that would make `kramac`
more pragmatic than evidence suggests is required...

## 3. Lone `-` and `--`

Given the current state, these are invalid. `kramac` doesn't read from `stdin`
(`-` out) and its only option can't have anything following (`--` out).

## 4. `kramac`s Option Parser

For the current state, it will simply be handwritten and mostly contained in
`main` perhaps as its own function. As of this writing, the situation does not
warrant deep analysis on which `getopt` to use or writing a custom (even if naive)
parser
