# Krama — M1 syntax, token classes, principles, layout

**Date:** 2026-11-09 / 2026-11-30
**Status:** Discussion record. **Not normative.** Follows `handover-m1-descope`; supersedes its §3
(M1 program and token set), revises its §2 (design principles) and settles its §9 layout tension.
Owed decisions are `DR-OWED-25-NN` (`krama-notes-22` §9).

> Where this and the spec / `DECISIONS.md` disagree, those win until the decisions here are recorded.

---

## 1. Settled

### Principles

- Language principles: unchanged — **1. Statically typed** ("strong" still undefined).
- Design principles grow from two to four (DR-OWED-25-01, revises DR-OWED-A02-05):
  1. Follow the straight and narrow until a real fork.
  2. A construct is added only when a real need calls for it (`let` stays immutable until `var` is needed).
  3. When in doubt, prior art first — good and bad.
  4. Constructs start **dogmatic**; dogmatic → pragmatic is allowed; pragmatic → permissive needs a
     record. A loosening must not reinterpret a valid program.
- Why 4 is one-directional: loosening never rejects an old program; tightening breaks valid ones.
- Corpus effect: loosening flips only *rejection* fixtures (expected); a pass flipping to fail is the alarm.
- How a dial-down is decided is process, deliberately left out of the principle.
- Working test for principle 2: drop a thing now only if its later arrival is **purely additive**.

### Spec

- New syntax replaces v1's grammar entirely; v1 has no authority over the language.
- Spec v1 stays in the repository, frozen, with an `[obsolete]` header tag (citations still resolve).
- `[stale]` (a note, still informative) and `[obsolete]` (a spec, no authority) are distinct.

### M1 program shape (DR-OWED-25-02)

- `fn main() i32:` — `:` opens the block, `;` closes exactly one `:`.
- `let x i32 = <literal>` — name, then type, no `:`; type and initializer mandatory.
- `return` a literal or a name; `;` after it closes `main`.

### Separators and parameters

- `,` is **out of M1** — no M1 statement needs it (both are keyword-led).
- `,` rule when it arrives: required before a non-keyword statement, **error** before a keyword (DR-OWED-25-03).
- `()` required even when empty — dropping it now would force a tightening later (DR-OWED-25-04).

### Comments

- `#` comments **out of M1**; `#` in M1 source is a lexical error (DR-OWED-25-05).
- `#` kept unclaimed for a possible operator; comments return once the operator list settles.
- Fixtures are described by their case manifest (`krama-notes-18`), not inline comments.

### Token classes (DR-OWED-25-06)

- Classes: KEYWORD, TYPE, IDENT, LITERAL, PUNCT (plus end-of-input as bookkeeping).
- KEYWORD: `fn` `let` `return` · TYPE: `i32` · LITERAL: integer · PUNCT: `(` `)` `:` `=` `;`.
- `i32` is a reserved TYPE, not an identifier — reverses the earlier "keep it identifier".
- The parser rejects `let i32 …` by position; the reserved list lives only in the lexer.
- M1 type position is `TYPE` only; `| IDENT` arrives with user-defined types (additive).
- PUNCT kinds name the character, never a role ("block open" is the parser's call).
- No lexer hack needed: keyword-led declarations mean the parser never asks what a name denotes.

### Layout (DR-OWED-25-07)

- No structural move: `docs/` stays the record; `story/` is dropped (supersedes `aside-notes-04` §7).
- PROJECT.md and CLAUDE.md stay at the root (reverses `aside-notes-04` §8's move).
- `learn/`, `docs/review/`, `docs/quick-ref/`, `tools/hooks/` stay where they are.
- The arc lives in a separate repository, `krama-book` — the arc is not the tool.
- Only `krama` reaches the project context; `krama-book` is opened in its own chat for blog review.
- `learn/` holds packets and summaries; `krama-book` is the programmer's informal record, not Claude's.
- `krama-docs` (possible): if it carries a spec copy, record which copy is normative — when it exists.

### Publishing (DR-OWED-25-08)

- Supersedes D-042's *Publishing* consequence: `learn/` summaries stay in `learn/`.
- A summary may loosely feed `krama-book`; no tie is recorded.
- No repository-visibility requirement follows from the arc.

### Owed decisions that lapse

- An owed decision that stops being relevant is struck in its source note — not superseded, not
  clobbered. Landed (`Decided`) entries still need a supersede.

## 2. Open items

1. ~~Principle 4: loosening must not reinterpret.~~ **Settled** — in DR-OWED-25-01.
2. ~~Spec v1 frozen, not deleted.~~ **Settled** — `[obsolete]` tag.
3. ~~Which `aside-notes-05` leanings break "the parser never asks what a name denotes".~~ **Settled** —
   parked (§3), the programmer's question to answer.
4. ~~Re-grade `aside-notes-05`'s permissive leanings.~~ **Settled** — recorded as drift (§4).
5. Sweep `DECISIONS.md` for clobbers of v1's lexical and grammar rules, beyond D-008/009/013–017.
6. Arena clobbers (D-003, D-024–029): the programmer's review.
7. ~~Layout.~~ **Settled** — DR-OWED-25-07.
8. Spec v1 references change with spec v2: CLAUDE.md §1 and §6 (D-018 bullet), STYLE.md's header,
   DECISIONS.md's opening line.
9. `aside-notes-02`, `-04`, `-05` and the handover still sit under `claude/` in the context; their
   home is `docs/discussion-notes/aside/`.
10. Branch order for the descope after `tool/commit-hook`; the layout-move branch drops out.
11. ~~The arc's venue in a landed entry.~~ **Settled** — DR-OWED-25-08.
12. ~~Review CLAUDE.md / STYLE.md against the layout.~~ **Settled** — edits queued (§5).
13. ~~Context paths with two repositories.~~ **Settled** — `krama-book` never reaches the context.
14. ~~`learn/` vs `krama-book`.~~ **Settled** — §1 *Layout*.
15. ~~`krama-docs` spec copy.~~ **Settled** — parked until the repository exists.
16. ~~Lapsed owed decisions.~~ **Settled** — §1; the *Notes on use* line is queued (§5).
17. Decide `DECISIONS.md`'s layout before it grows further (PROJECT.md **Next** 3) — with the commit plan.

## 3. Parked

| Item | Trigger |
|---|---|
| Which `aside-notes-05` constructs put a type outside a keyword-announced slot | The first construct that puts a type outside a `let` |
| `krama-docs` spec copy and normativity | When `krama-docs` is created |
| Handover §8's parked list | Unchanged |

## 4. Drift — `aside-notes-05` against principle 4

Re-graded to dogmatic when each construct arrives.

| `aside-notes-05` | Leaning | Grade |
|---|---|---|
| §3.2.3 | Labelled closers (`;for`), never required | Permissive — two spellings |
| §3.2.2 | Single-statement bodies need no `:` / `;` | Permissive — two spellings; brings back dangling else |
| §3.3 | Indentation disagreement is a warning | Pragmatic — accepted anyway. Fork: an error makes whitespace significant, against §2 |
| §4.1 | Stray top-level `,` is merely pedantic | Already overruled by DR-OWED-25-03 |

## 5. Queued for the commit plan

No action until the new branch is open.

- STYLE.md §3.1 `docs/` row: add `review/` and `quick-ref/`; "session notes" → "discussion notes".
- PROJECT.md *Deliberately incomplete*, `kramat.py` repository root: the `story/` trigger no longer fires.
- DECISIONS.md *Notes on use*: the lapsed-owed-decision line (§1).
- Spec v1: the `[obsolete]` header tag — with spec v2.
- Item 8's edits — with spec v2.

## 6. Owed decisions

| Owed | Decision |
|---|---|
| DR-OWED-25-01 | Four design principles, the dogmatic → pragmatic → permissive scale, no reinterpreting loosenings |
| DR-OWED-25-02 | M1 syntax: `:` / `;` blocks, `fn main() i32:`, `let x i32 = …` |
| DR-OWED-25-03 | `,` required before non-keyword statements, error before keywords; absent from M1 |
| DR-OWED-25-04 | `()` required even with no parameters |
| DR-OWED-25-05 | No comments in M1; `#` reserved |
| DR-OWED-25-06 | Token classes; `i32` a reserved TYPE; M1 type position is TYPE only |
| DR-OWED-25-07 | Layout stands as is; `story/` dropped; arc in `krama-book` |
| DR-OWED-25-08 | Supersedes D-042's *Publishing* consequence |

## 7. Assessment record (CLAUDE.md §8.1)

| Concept | Score | Evidence |
|---|---|---|
| Compatibility asymmetry (loosen vs tighten) | 8 | Applied it to type widening, then to omitting `()`; reached the fixture-flip direction unprompted |
| Parser design: keyword-led statements | 7 (held) | Placed the `i32` check by a single owner; explained why keyword-led declarations avoid the lexer hack. Deferred: where the guarantee stops holding |

No `/ground-up` requests.

## 8. Prior art named

Postel's law and RFC 9413 · Go's unused-import error · Zig "name shadows primitive" · C's lexer hack ·
chibicc's single punct kind · Go's universe scope · Rust RFC 1105 (inference breakage) · Go and Zig
keeping the spec in the main repository.
