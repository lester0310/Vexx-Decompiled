# fn_8018D5EC progress — 2026-12-18 (paused)

`src/game/fn_8018d5ec.cpp` was left untouched at commit `0ce7671` (6320/6324 B, 96/96 PS matched).

## Key finding (tested in temp dir, not applied yet)

Baseline (`0ce7671`) had large structural diffs inside `matrix4::Invert()`:
- `lwzx`: retail 4 vs ours 41 (+37)
- `slwi`: retail 33 vs ours 51 (+18)
- `stfs`: retail 181 vs ours 157 (-24)
- `lfsx`/`stfsx`: -5 each, `mfctr`: -3, `mflr`/`mtlr`: +1 each

Replacing `Invert()` with the engine math version already used in `src/game/player_interact_switch.cpp` (lines 75-171) eliminates **all** of those diffs (`lwzx`, `slwi`, `lfsx`, `stfsx`, `mfctr`, `mtctr`, `mflr`, `mtlr`, `fmuls`, `fneg`, `fsubs`, `cmpw`, `cmpwi`, `add`, `addic.`, `b`, `beq-`, `li` all drop to 0 diff):
- `cand1` (engine `Invert()` only): 6256/6324 B (1564/1581 insns), `stfs` 162 vs 181 (-19).
  12/18 call-delimited chunks match exactly in instruction count and `stfs` count.
- `cand3` (engine `Invert()` + `invBasis.Identity()` before `basis.SetupEulerRotate`):
  6320/6324 B (1580/1581 insns), `stfs` 178 vs 181 (-3).
- `cand4` (engine `Invert()` + `vector3 angles(0.0f, 0.0f, 0.0f)` + `basis.Identity()` + `invBasis.Identity()` + `vector3 rad(angles.X * 0.017453292f, ...)`):
  6340/6324 B (1585/1581 insns), **`stfs` 181 vs 181 (exact 0 diff)**, 14/18 chunks exact!
  Remaining chunk diffs in `cand4`:
  - chunk 0 (before 1st `x_sincos`): 235 vs 241 (+6) | `stfs` 53 vs 53
  - chunk 1 (between 1st & 2nd `x_sincos`): 8 vs 6 (-2)
  - chunk 3 (`SetupEulerRotate` + `Invert` + `BuildAngles`): 466 vs 465 (-1)
  - chunk 13: 199 vs 200 (+1)

## Next lead on resume

1. Apply `cand4` (`player_interact_switch.cpp` `Invert()` + `angles(0,0,0)` + `invBasis.Identity()` + `rad` temp) to `src/game/fn_8018d5ec.cpp`.
2. Investigate why `cand4` chunk 0 has +6 insns (`lwz` +3, `stw` +3, `addi` +2, `lis` -1, `lfs` -1) and why frame size is still 1240 vs retail 944 (likely extra `matrix4` temporaries / `operator*` RVO or variable scoping).
3. Close chunks 0, 1, 3, and 13 to reach 1581/1581 insns (6324/6324 B) and exact match.
