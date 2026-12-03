# D-020 — Emitted C standard

**Status:** Superseded by D-065 · **Session:** 07 · **Spec:** §13 item 3

**Deferred.** No decision until a genuine fork appears in generated code.

**The question.** What standard must a *user's* compiler accept to build funC output? This is a
portability promise made to users and is unrelated to D-019.

**Expected forks.** `_Bool` / `<stdbool.h>`, anonymous structs and unions, `_Static_assert`.
`_Generic` is explicitly *not* a fork — spec §9.4 rules it out on other grounds.

**Why deferred.** Milestone 1 emits only `<stdint.h>`, `<stdio.h>`, `int32_t`, `float`, `uint8_t`,
`printf`, and the trap helpers. All of that is valid C99. Nothing forces the choice yet.

**Revisit when.** The first emitted construct that requires C11 or later. Likely trigger: `bool`
arriving in funC (phase 2), which raises `_Bool` versus an `int`-based encoding.
