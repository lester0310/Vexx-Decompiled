# Round 18B — worktree r18b-1 results

Date: 2026-11-11. Shell calls used: 13/14.

## Finding that drives all four outcomes

The four assigned sources are **not** partial reconstructions. They are 10–38
instruction stubs, while each retail unit is a single 641–1111 instruction
function:

| unit | retail | stub object | stub insns |
|---|---|---|---|
| player_interact_switch (fn_80184CA8) | 4444 B / 1111 insns | 40 B | 10 |
| player_damage_hazard (fn_801867B0) | 2768 B / 692 insns | 128 B | 32 |
| player_ledge_grab (fn_801690A8) | 2760 B / 690 insns | 152 B | 38 |
| player_portal_teleport (fn_80182988) | 2564 B / 641 insns | 124 B | 31 |

`verify_unit --all` therefore returns a body-size FAIL for every unit, not an
instruction diff; there is no "largest contiguous block" to fix. Reaching >90%
structural match would require reconstructing 600–1100 instructions of
struct/state code (member offsets up to +0x6C4), including paired-single SIMD
(`psq_l`, `lq`, `vextd*`) and compiler-generated zero-fill loops. That is not
reachable in the 2-experiment-per-unit budget, so no unit was banked.

First (and only) experiment per unit: rebuild existing source, `verify_unit
--all`, `asmcheck`. All: `asmcheck 0`, verify FAIL on size.

## Retail body character (from objdump of retail splits)

- `player_interact_switch`: mode/state switch; x_atan2/x_sqrt/x_sin/
  x_ModAngle2 calls, ~30 conditional branches, many lfsx/stfsx indexed accesses.
- `player_damage_hazard`: 648 B frame, paired-single vector physics
  (33 psq*, 30 vextduwvlx, 24 vextddvlx, 18 vextdubvlx), 36 fmuls.
- `player_ledge_grab`: 160 B frame, 46 `bl` calls, multi-branch ledge/grip
  state evaluation.
- `player_portal_teleport`: 0xa04 B constructor-like state reset; 193 stfs +
  102 stw, four `mtctr`/`bdnz` zero-fill loops over ~2.5 KB of player state,
  `safe_ptr<CActor>::link` calls.

## Status

All four: BLOCKED (no gate-eligible source). No `tools/sym_fixups.json` changes
were needed; no shared headers touched; `build/tools/wibo` untouched.
