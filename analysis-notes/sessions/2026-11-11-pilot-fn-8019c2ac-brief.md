# Pilot — fn_8019c2ac with a strong model — 2026-11-11

Single unit, real working budget. This is not a wave: there is no
2-experiment cap. Spend up to **30 shell calls** and as many builds as needed,
but stop and report if the unit lands on a closed class after 5 builds.

## Unit

`fn_8019c2ac` — 71 retail instructions, 284 B, single function.
Current state: compiled 276 B, size mismatch.

Known retail shape:

- integer divide-by-6 via `mullw 0xAAAAAAAB` + `srawi 3` (+ sign correction),
- `self+0x384` re-read on every loop iteration (retail does not hoist the
  container/vector),
- loop induction and reload scheduling follow from that.

## Tools allowed

- `tools/decomp-permuter` / `tools/search/permute.py` if the divide shape lands close.
- Any source restructuring, local types, and safe helper declarations inside
  the unit's own `.cpp`.
- Class-5 symbol renames via `tools/sym_fixups.json`.

## Optimization-flag sanity check (do this first, quickly)

On the same worktree, compare compiled output for `fn_8019c2ac` (and, if time,
one frame-class unit such as `fn_8016f20c` and one constant-pool unit such as
`fn_8015d128`) under `-O1`, `-O2`, `-O3`, `-Os`. Change the unit's `cflags`
in the worktree `configure.py` (or build the object directly with
`ngccc.exe`), rebuild the object, and report matched/total per level.
Purpose: confirm whether retail Vexx used a different optimization level.

Do not change the production configuration.

## Gates for MATCHED

1. `python3 tools/verify_unit.py game/fn_8019c2ac --all` → all functions OK.
2. `python3 tools/asmcheck.py game/fn_8019c2ac | tail -1` →
   `TOTAL asm instructions: 0`.
3. Worktree link: `ninja build/GJXP51/main.dol` then
   `sha1sum -c config/GJXP51/build.sha1` → `OK`.

## Report

```
RESULT
unit | matched/total | gates (1/2/3) | model
OPT FLAGS
unit | -O1 | -O2 | -O3 | -Os
BLOCKER
one line, if any
```
