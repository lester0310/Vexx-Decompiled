# Wrapper hardening — 2026-11-11

## Problem

`build.ninja` has a `download_tool` rule whose output is `build/tools/wibo`.
The class-5 fixup wrapper had been installed at that path, so any build that
re-ran the download rule silently replaced it with the upstream binary and
disabled every `tools/sym_fixups.json` rename. The DOL still linked for
`Matching` units without fixups, so the regression only appeared later as
`L0039` on a promoted unit.

## Changes

- **`tools/wibo`** (tracked): the wrapper now lives outside the generated
  tree. It execs `build/tools/wibo`, keeps the v1.79 routing, and applies
  per-object fixups. It refuses to run if `build/tools/wibo` is the wrapper
  itself.
- **`configure.py`**: selects `tools/wibo` when it exists, overriding the
  `--wrapper` argument. `build/tools/wibo` remains the downloaded binary.
- **`tools/project.py`**:
  - the `download_tool` target is still emitted when the tracked wrapper is
    selected, so a fresh build fetches the upstream binary;
  - `tools/sym_fixups.json` is now an implicit dependency of every ProDG
    object;
  - `tools/wibo` itself is an implicit dependency, so wrapper edits also
    trigger recompilation.

## Verification

- Regenerated `build.ninja`: `prodg` command uses `tools/wibo`; objects list
  `build/tools/wibo`, `tools/wibo`, `tools/transform_dep.py` and
  `tools/sym_fixups.json` as implicit inputs.
- `touch tools/sym_fixups.json` and `touch tools/wibo` both schedule a rebuild
  of `accum_timer.o` (`ninja -n`), without deleting the object.
- Full rebuild through the new wrapper: 0 objects retain ` U safe_` symbols.
- Full DOL rebuild: SHA-1 `OK`.
