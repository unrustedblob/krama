# D-053 — `let` declares an immutable binding, with a mandatory type and initializer

**Status:** Decided · **Session:** A-02 · **Spec:** v2 (M1)

**Decided.** `let NAME TYPE = INITIALIZER` declares an immutable runtime binding. The type and the
initializer are both mandatory. M1 has no mutable form.

**Rejected.**

- *`var` / `const`* (Zig). A familiar pair from the language family Krama aims at. Rejected because
  it spends `const` on runtime immutability, leaving nothing clean for true compile-time constants
  later — C's `const` cannot size an array, and a Krama `const` emitting C `const` would inherit
  that confusion.
- *An optional type.* Rejected until type inference arrives; without it there is nothing to infer
  from.
- *An optional initializer.* Rejected: with no mutable form, a binding declared without a value
  could never get one.

**Why.** `let` reads as "let x be", and makes the immutable form the short default.

**Consequences.**

- A binding is emitted with `const` (D-065), giving the C compiler a second line of defence.
- The mutable form, its keyword, and whether mutability lives on the binding or the type are all
  deferred until a program needs reassignment. `aside-notes-05`'s `var` / `mut` split is a leaning,
  not a decision.

**Revisit if.** The first program that needs reassignment.

**Reference.** `aside-notes-02` §5 — Rust `let` / `let mut`, Swift `let` / `var`, Hare, Nim's
three tiers.
