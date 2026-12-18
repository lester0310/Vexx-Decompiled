# Structural pilot batch — 2026-11-12

Three parallel worktrees, one unit each, `deepseek/deepseek-v4-pro`.
This is a dedicated pilot, not a wave: no 2-experiment cap.

## Budget

- Up to **30 shell calls** per agent.
- Build/verify iteratively and keep the score trail.
- Stop and report if the unit lands on a genuine frame-size or constant-pool
  wall after 5 builds; do not burn the budget on it.

## Worktree bootstrap (do this first)

A fresh worktree has only a 121-line skeleton `build.ninja` and no
`build/GJXP51/`. `configure.py` alone will not expand it; the `configure`
rule needs `build/GJXP51/config.json` first:

```sh
ninja build/GJXP51/config.json     # dtk split -> config.json
# configure rule then regenerates the full ~40k-line build.ninja
ninja build/GJXP51/src/game/<unit>.o
```

`build/` is symlinked to the main repo's `build/`, so `build/tools/wibo` is
shared across worktrees. A parallel worktree running wibo can make ninja's
re-download fail with `Text file busy`; retry after that job finishes. Never
replace or delete `build/tools/wibo` (the tracked wrapper is `tools/wibo`).

## Tools allowed

- `tools/decomp-permuter` / `tools/search/permute.py` if the unit is 1–2 register
  swaps from 100%.
- Local type/helper declarations inside the unit's own `.cpp`.
- Class-5 renames via `tools/sym_fixups.json`.
- Never touch `build/tools/wibo` (the tracked wrapper is `tools/wibo`).

## Promotion gates (all three required for MATCHED)

1. `python3 tools/verify_unit.py game/<unit> --all` → all OK.
2. `python3 tools/asmcheck.py game/<unit> | tail -1` → `TOTAL asm instructions: 0`.
3. Worktree link: `ninja build/GJXP51/main.dol`, then
   `sha1sum -c config/GJXP51/build.sha1` → `OK`.

## Partial progress

If the unit improves substantially but cannot reach 100% (genuine frame or
constant-pool wall):

- keep the improved source in `src/game/`,
- add/replace the `// NONMATCHING:` / `// BLOCKER:` / `// NOTES:` header,
- report it as **BANKED** with matched/total and the remaining blocker,
- record the registry fields in `RESULTS.md` so the main tree can update
  `blocked-registry.json`.

## Report

```
RESULT
unit | matched/total | gates (1/2/3) | status (MATCHED/BANKED/BLOCKED)
BANK
matched | total | class | notes
BLOCKER
one line, if any
```
