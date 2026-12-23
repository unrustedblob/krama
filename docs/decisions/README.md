# Krama — Decisions Index

Rationale record. The **specification** (`spec/krama-spec-v2.md`) says what Krama *is*; this document says
why, what was rejected, and when to reopen.

**Precedence:** where this document and the spec disagree, **the spec wins**. If a decision changes,
edit the spec *and* add a new entry here that supersedes the old one. Never edit a decided entry in
place.

**IDs** are permanent and never reused. `D-###` in commit messages and code comments points here.

## Design principles

How Krama is decided (D-049). Grown only as milestones earn entries.

1. Follow the straight and narrow until a real fork.
2. A construct is added only when a real need calls for it.
3. When in doubt, prior art first — good and bad.
4. Every construct starts dogmatic and may be relaxed to pragmatic. Relaxing pragmatic to
   permissive needs a record that justifies it. A relaxation must not reinterpret a valid program.

---

## Index

| ID | Decision | Status | Session |
|---|---|---|---|
| D-001 | Transpile to C, not to machine code or IR | Decided | 01 |
| D-002 | Build an AST rather than syntax-directed translation | Decided | 01 |
| D-003 | Arena allocator for the AST | Clobbered by D-052 | 01 |
| D-004 | String slices into one source buffer | Decided | 01 |
| D-005 | Spans on every token | Decided | 01 |
| D-006 | Verification scope: semantics + interpreter + properties | Clobbered by D-050 | 01 |
| D-007 | No implicit conversion anywhere | Clobbered by D-049 | 02 |
| D-008 | Type-directed `@print`, not fixed format specifiers | Clobbered by D-048 | 02 |
| D-009 | Cascading recursive descent over Pratt | Clobbered by D-048 | 02 |
| D-010 | Iterative EBNF plus a separate associativity table | Clobbered by D-048 | 02 |
| D-011 | Fixed-width types, defined by spec not host | Decided | 03 |
| D-012 | `#` line comments | Clobbered by D-057 | 04 |
| D-013 | `/` has no integer signature | Clobbered by D-048 | 04 |
| D-014 | Euclidean division for `//` and `%` | Clobbered by D-048 | 05 |
| D-015 | Trap on integer division faults | Clobbered by D-048 | 05 |
| D-016 | `@` prefix denotes the intrinsic namespace | Clobbered by D-048 | 05 |
| D-017 | Single unary minus, not recursive | Clobbered by D-048 | 06 |
| D-018 | Milestone restrictions live in the checker, not the grammar | Superseded by D-051 | 06 |
| D-019 | Transpiler source targets C23 | Decided | 07 |
| D-020 | Emitted C standard | Superseded by D-065 | 07 |
| D-021 | String interning for identifiers | Deferred | 07 |
| D-022 | Macros permitted for what only macros can do | Decided | 08 |
| D-023 | Assistant interaction rules live in CLAUDE.md | Decided | 09 |
| D-024 | Arena initial capacity is fixed, not caller-supplied | Clobbered by D-052 | ## |
| D-025 | `CHECK` stays a macro until the lexer tests land | Clobbered by D-052 | ## |
| D-026 | `arena_reset` deferred past milestone 2 | Clobbered by D-052 | ## |
| D-027 | Block header and buffer are separate allocations | Clobbered by D-052 | ## |
| D-028 | Pointer cursor with a `size_t` companion, not an offset | Clobbered by D-052 | ## |
| D-029 | Zero-size allocation requests abort | Clobbered by D-052 | ## |
| D-030 | Short-lived local branches, merged with `--no-ff` | Superseded by D-041 | ## |
| D-031 | Commit scope is optional; issue numbers go in trailers only | Decided | ## |
| D-032 | The language is named Krama; `.krm`, `kramac` | Decided | ## |
| D-033 | Diagnostic sink is settled inside the lexer stage, not before it | Decided | 11 |
| D-034 | Stop at the first lexical error | Decided | 11 |
| D-035 | Exit codes are a small owned enum, not `errno` or `sysexits.h` | Decided | 13 |
| D-036 | Test corpus is one manifest per stage, invocation explicit | Decided | 14 |
| D-037 | Test driver is Python, standard library only | Decided | 14 |
| D-038 | Transpiler targets POSIX.1-2008; emitted runtime stays ISO C | Decided | 16 |
| D-039 | The harness parses `exit_codes.h` for its exit-code map | Superseded by D-079 | 18 |
| D-040 | The test driver's minimum Python is 3.13 | Decided | 21 |
| D-041 | Stage branches are pushed; pushed history is final; reviews are tracked as issues | Decided | 22 |
| D-042 | `/ground-up`: a parallel learning track, assessed, outside the transpiler | Decided | A-01 |
| D-043 | `CLAUDE.md` is tracked in the repository | Decided | A-01 |
| D-044 | Python lint settings live in a repository `ruff.toml` | Decided | 23 |
| D-045 | `pre-push` refuses local-only markers and checks nothing else | Decided | 24 |
| D-046 | Decisions live one per file, indexed by a hand-kept README | Decided | 26 |
| D-047 | A new status, `Clobbered by D-###`, for decisions taken out of scope | Superseded by D-072 | A-02 |
| D-048 | Milestone 1 is descoped; the spec is built, not designed up front | Decided | A-02 |
| D-049 | Two principle sets: the language's in the spec, the design's in the decisions index | Decided | A-02, 25 |
| D-050 | Tests compare the emitted C text, and the emitted C must compile | Decided | A-02 |
| D-051 | The grammar grows each milestone | Decided | A-02 |
| D-052 | The arena is culled until something built needs it | Decided | A-04 |
| D-053 | `let` declares an immutable binding, with a mandatory type and initializer | Decided | A-02 |
| D-054 | Blocks open with `:` and close with `;`; a type follows its name directly | Decided | 25 |
| D-055 | `,` is required before a non-keyword statement and an error before a keyword | Decided | 25 |
| D-056 | `()` is required in a function header even with no parameters | Decided | 25 |
| D-057 | M1 has no comments, and `#` is left unclaimed | Decided | 25 |
| D-058 | M1's token classes, with `i32` a reserved type token | Decided | 25 |
| D-059 | Identifiers are ASCII letters, digits and `_`, not starting with a digit | Decided | 26 |
| D-060 | Krama names are emitted with the prefix `krmc_` | Decided | 26 |
| D-061 | Integer literals are decimal, with no leading zero | Decided | 26 |
| D-062 | Source text is ASCII, and a non-empty file ends with a newline | Decided | 26 |
| D-063 | An M1 program is the fixed header `fn main() i32:` around its body | Decided | 26 |
| D-064 | Every name read must be declared, and every binding must be read | Decided | 26 |
| D-065 | Emitted C compiles unchanged under every published C standard from C99 up | Decided | 26 |
| D-066 | The compile check runs both GCC and Clang | Decided | 26 |
| D-067 | kramac builds with GCC 14 and Clang 19, the oldest pair providing what the source uses | Decided | 26 |
| D-068 | Spec v2 is one document in two parts: the language and the architecture | Decided | 26 |
| D-069 | The repository layout stays as it is; the story arc lives in `krama-book` | Decided | 25 |
| D-070 | `learn/` summaries stay in `learn/` | Decided | 25 |
| D-071 | Emitted C is compared after clang-format normalizes both sides | Decided | 27 |
| D-072 | Clobbered means removable; superseded means the reasoning carries on | Decided | 28 |
| D-073 | STYLE.md records only what the code exercises | Decided | 28 |
| D-074 | Commit scopes name only parts of the tree that exist | Decided | 28 |
| D-075 | `--dump-exit-codes` prints the exit-code table; the cross-check lands before `--lex` | Superseded by D-079 | 29 |
| D-076 | A check set's questions live in the packet README; its answers in `check-set.md` | Decided | 29 |
| D-077 | A packet review lives in the packet folder, as `review/rNNN.md` | Decided | 29 |
| D-078 | kramac's command line follows POSIX §12.2, with long options only and `--` reserved | Decided | 29 |
| D-079 | The harness reads its exit-code map only from `kramac --dump-exit-codes` | Decided | 29 |
| D-080 | `fatal` is removed; failures are written in place | Decided | 29 |
| D-081 | Every macro in a header carries the prefix `KRAMA_` | Decided | 29 |
| D-082 | Every exit class's value fits in an exit status | Decided | 30 |

**Status values:** `Decided` · `Deferred` · `Superseded by D-###` · `Clobbered by D-###` · `Reopened`

**Session** is the numbered discussion note the entry came from (`krama-notes-NN-*`).
Entries before D-033 predate that convention and carry `##`.
`A-NN` marks an entry that came from an aside note (`aside-notes-NN-*`) rather than a
`krama-notes` session.

---

## Entries

### D-0XX — [Template]

**Status:** Decided · **Session:** ## · **Spec:** §#

**Decided.** One or two sentences. What the rule now is.

**Rejected.** Each alternative that was seriously considered, with its actual merit stated — not a
strawman. If nothing was rejected, this was not a decision worth an entry.

**Why.** The argument that settled it.

**Consequences.** What this forces elsewhere. Downstream work created, constraints imposed on other
components, things now unrepresentable.

**Revisit if.** The condition that would justify reopening. If there is genuinely none, write
"Permanent — reversing this is a breaking language change."

**Reference.** Prior art, papers, or implementations. Optional.

---

## Notes on use

- **Entries are append-only once `Decided`.** To change one, add a new entry and set the old one's
  status to `Superseded by D-###`. The trail matters more than tidiness.
- **Not everything needs an entry.** If there was no real alternative, it is a spec fact, not a
  decision. Aim for entries where a reasonable person could have chosen otherwise.
- **"Revisit if" is the field that earns its keep.** It converts a decision from permanent to
  conditional, which most of them are. Spec §4.3 (`return` as block terminator) is a decision with
  an explicit trigger — that trigger belongs here.
- **Reference IDs from code** where a non-obvious implementation choice traces back to one:
  `/* Euclidean adjustment, see D-014 */`.
- **Owed decisions are not numbered.** A decision reached in discussion is `DR-OWED-<source>-NN`
  until it is written here — `<source>` is its note (`22` for `krama-notes-22`, `A01` for
  `aside-notes-01`). IDs are assigned in the order entries land, and the source note's owed table
  then records the ID.
- **Owed decisions can lapse.** One that stops being relevant before it is written is struck in its
  source note's owed table, not superseded or clobbered: it never had an entry. A `Decided` entry
  still needs a supersede.
