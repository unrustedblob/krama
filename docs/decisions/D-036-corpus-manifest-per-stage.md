# D-036 — Test corpus is one manifest per stage, invocation explicit

**Status:** Decided · **Session:** 14 · **Spec:** §11.1

**Decided.** Test cases are declared in a TOML manifest, **one per stage**, living in that stage's
directory under `tests/`. Each case states its own invocation explicitly; nothing is inferred from a
directory or file name. Expected outputs that are multi-line — token dumps and the like — stay as
sibling files on disk, named by the manifest. Manifests hold **inputs only**: no actual output, no
pass/fail. Expected exit statuses are written as **symbolic class names** (D-035), not numbers. The
driver validates cases: required keys present, unknown keys rejected. Exact key names, file names
and any defaults or group table are implementation detail, settled when the driver is written.

**Rejected.**

- *A CSV table with `Step, Desc, Expected, Actual, Pass/Fail`.* The original sketch. Rejected on two
  grounds: `Actual` and `Pass/Fail` are results, and a committed file the driver rewrites dirties
  the working tree on every run; and `Step` implies an ordering the cases do not have, with
  numbered identity that rots as cases are inserted or deleted. Real CSV also brings quoting rules
  no shell can parse.
- *Pairs on disk with the invocation inferred from the directory* (Sandler's `valid/`,
  `invalid_lex/`). Real merit: adding a case is adding files, so there is no central file to edit
  and no merge conflict, and fifty content cases cost fifty rows of near-identical boilerplate under
  a manifest. Rejected because renaming a directory would then change what the tests *do*, and
  because it has nowhere to put a case with no input file — which is exactly the argument-handling
  cases that prompted this.
- *Tab-separated manifest.* Kept as the fallback and rejected only on ergonomics: `args` as one
  field is word-split, so no fixture path may contain a space. TOML gives arrays of strings.
- *Expected dumps inline in the manifest as multi-line strings.* Rejected: a wrong token becomes a
  diff in the manifest rather than a one-line diff in a small file, the manifest grows to thousands
  of lines, and it contradicts spec §11.1's `.krm` / `.expected` pairing.
- *One manifest for the whole suite.* Rejected because a targeted run would load everything, and
  because a per-stage file is discovered by walking `tests/` — adding a stage is adding a directory,
  with no central registry to update.

**Why.** Two kinds of case have to coexist: cases defined by their invocation, where every row
genuinely differs, and content cases, where rows are boilerplate. A manifest is the only shape that
holds the first kind at all. Making the invocation explicit — rather than inferred — is what keeps a
rename from changing behaviour, and keeps the coupling between a folder name and an option name from
existing in the first place.

**Consequences.**

- A full run is a **sorted** walk of `tests/`; `os.walk` order is not guaranteed across filesystems,
  and unsorted output makes diffs jump around between runs.
- Paths inside a manifest resolve **relative to the manifest**, so moving or renaming a stage
  directory is a rename with no edits inside.
- Failures report as `stage/case`; names need only be unique within their manifest.
- The driver must reject unknown keys, or a typo (`stdderr`) silently makes a case assert nothing —
  the failure mode a fixed-column format made obvious for free.
- The driver takes optional filters (a stage, a case name) for development runs. **A filter never
  changes the verdict**, the report states what was selected, and a filter matching nothing is an
  error, not a vacuous pass.
- Spec §11.1's `.krm` / `.expected` pairs survive as the content-case shape; the manifest names
  them rather than replacing them.

**Revisit if.** Content cases come to dominate the corpus and the boilerplate argument for
convention-based discovery outweighs the explicitness gained here — at which point the manifest
could gain a group or defaults table rather than inference, which is still explicit.

**Reference.** `krama-notes-14-corpus-layout`; `krama-notes-12-test-harness` (Sandler's suite);
spec §11.1.
