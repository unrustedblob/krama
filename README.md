# Krama — a small, explicitly typed language that transpiles to C

## Setup

The git hooks under `tools/hooks/` check commit messages and refuse pushes that carry local-only
commits. Git does not clone its own configuration, so wire them once in every new clone:

```
git config core.hooksPath tools/hooks
```

Check with `git config --get core.hooksPath`, which should print `tools/hooks`. The rules the hooks
enforce are in `docs/COMMITS.md` (*Format* and *Pushing*).
