# D-037 — Test driver is Python, standard library only

**Status:** Decided · **Session:** 14 · **Spec:** §11.1 (amended by this entry)

**Decided.** The test driver is written in Python, invoked explicitly as `python3`, using **only the
standard library** — no third-party packages, no `pip install`. The floor is **Python 3.11**
(`tomllib`, needed by D-036). Spec §11.1's "a shell driver" is amended accordingly, and its "zero
dependencies" is restated as *standard library only*. **Building `kramac` never requires Python:**
the interpreter is a test-side requirement only, and the version check lives in the driver or the
`test` target, never in the default build path.

**Rejected.**

- *A shell driver, as spec §11.1 originally required.* Its merit is real and was the reason for the
  original wording: no interpreter, no version floor, nothing to install anywhere the toolchain
  already runs. Rejected on maintainability for this author — a driver that cannot be comfortably
  read or extended is worse than a dependency, and the driver is about to become a development tool
  rather than only a gate.
- *Python without a version floor* (hand-rolling a TOML subset, or using JSON, to stay 3.8-compatible).
  Rejected: hand-rolled parsers of real formats are a source of silent misreads, and JSON has no
  comments and no trailing-comma tolerance.
- *Treating the interpreter as a "dependency" in the sense §11.1 forbade.* Rejected on reading the
  intent: what that clause protects against is a package-manager step between checkout and testing,
  not the presence of an interpreter that ships with every current distribution.

**Why.** The constraint worth keeping is *nothing to install*; the constraint not worth keeping is
*shell specifically*. Python 3.11 shipped in October 2022 and is present in current distributions,
which makes it a far shallower floor than the one the project already accepts for builds: D-019 pins
`-std=c23` with a toolchain floor of GCC 14+ or Clang 18+. Having deliberately left backward
portability behind on the build side, refusing a 2022 interpreter on the test side would be
inconsistent.

**Consequences.**

- `tomllib` is standard library **only from 3.11**; distributions shipping 3.10 (Ubuntu 22.04) have
  none. The driver must **check the version at start** and fail with a clear message rather than a
  traceback on `import tomllib`.
- Invoking `python3` explicitly, never bare `python`, avoids the version-alias trap.
- `make all` must remain usable with no interpreter present. Only `make check` / `make test` may
  require it.
- D-019's floor is GCC 14 **or Clang 18** — the project is not GCC-only. If the driver ever
  hardcodes a compiler name for the end-to-end tests (spec §11.1's "compile the generated C with
  `cc`"), that assumption would collide with this and belongs in a decision of its own.
- The first amendment to `krama-spec-v1.md`.

**Revisit if.** The driver acquires a need that the standard library genuinely cannot meet, or the
project gains a second maintainer for whom the shell/Python trade-off resolves differently.

**Reference.** `krama-notes-14-corpus-layout` §4; `krama-notes-13-argv-exit-codes` §4; D-019; spec
§11.1.
