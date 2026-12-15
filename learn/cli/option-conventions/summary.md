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

There are no short options, just the one long option so `kramac` can't follow
the POSIX conventions of only single character flags. Given principle (4) it
would mean the opposite, `kramac` only has long options until a DR states
otherwise. The only option also requires no option-arguments so `kramac`s long
options don't have arguments.

However, leaning towards the most bound rule set - POSIX - is the dogmatic
approach in practice so the OPTIONS section would state that a bare `--` and
any option prefixed with a single `-` is a usage error as both of these are
reserved should they be needed.

### Convention (for Now)

- `kramac` ahs only two valid ways to run, with a file name or the option
`--dump-exit-codes` (mutually exclusiove). The option followed by file is a
usage error until a valid option for it arrives (potentially `--lex`)
- `kramac` accepts only long options
- Long options follow the GNU pattern `--long-option`
- `kramac`s options do not take arguments
- A bare `--` (POSIX: end of options marker) is a usage error
- Any option prefixed with a single `-` is a usage error; removes future
ambiguity between files (today) and options tomorrow. Using `./-x.krm` is
treated as an operand


## 2. GNU Departures from POSIX

1. Optional arguments cannot be "strictly" parsed so an option-argument could be
read as an operand instead. The aside benefit of keeping them mandatory is that
there is no expected default behavoiur leavving less room for drift between updates.
On the flip side a default behaviour could be desireable for instance `--lex`
could do a default dump like `x IDENT` and `--lex=detail` coud include some info
like `x IDENT 5:10` (line:column).
The available option takes no arguments and can't have any oeprands
following it - given principles (1), (2) and (4), `kramac` doesn't "handle" them.
So a `kramac --long=arg` is just one arg `long=arg` which matches nothing and
prompts usage.
2. Reordering could potentially treat an expected operand as an option. Given
there is only one option, having more than one is also a usege error; thre's
nothing to reorder and again given principle (4) - `kramac` won't (can't)
reorder the options. Wherre reordering could help is not needing to worry about
the order of things so `kramc file --lex` and `kramac --lex file` are the same in
effect. This shelps in running subsequent commands and adding options at the end
to `kramac file --lex` -> `kramac file --lex --parse` -> `kramac file --lex --parse --dump-AST`
3. Abbreviations break when a new option with an overlapping abbreviation arrives.
Also, a prefix rule let a misspelled option through to the compiler without a word - 
`gcc --dump-exit-codes` does not say usage error
At this point do seem to make sense a `--dump` doing what the full command spells
but that breaks principle (4) as that would make `kramac` more pragmatic than
evidence suggests is required...

## 3. Lone `-` and `--`

Given the current state, these are invalid. `kramac` doesn't read from `stdin`
(`-` out) and its only option can't have anything following (`--` out). `--` is
reserved and if added would comply with POSIX and mean "end of options"

## 4. `kramac`s Option Parser

POSIX's `getopt` can't parse `--dump-exit-codes`, and `getopt_long` would be
`kramac`'s first interface outside POSIX.1-2008, which D-038 says needs its own
justification.
For the current state, it will simply be handwritten and mostly contained in `main`
perhaps as its own function.
As of this writing, the situation does not warrant deep analysis on which `getopt`
to use or writing a custom (even if naive) parser
