# 2026-12-21: `-mps-float` on every pending unit

## Summary

All 89 `NonMatching` units were compiled with and without `-mps-float` and compared per function: exact score,
and frame size against retail. The flag only matters for functions that save a floating-point register.

- 68 units: the object is identical either way, so the flag cannot help them.
- 21 units: the object changes. Two gained from it and were switched in `configure.py`:
  - `enemies_cghost_cyabuguard_combat`: `fn_801E2718` 16/24 → 24/24, nothing lost.
  - `scene_effects_swoosh_runtime_suite`: `fn_8008DB54` stays 27/27 without its fake `volatile float stack_pad[2]`;
    `fn_8008DC20` gets the retail frame; the temporary in `fn_800A981C` shrinks from 16 to 4 bytes.
- `fog_debug_fonts_spatial_trees_suite` and `fn_8019c594` already have the flag and need it.

## Do not switch

- `platform_game_main_loop_suite` mixes original files. `fn_80042150` needs the flag (it replaces the fake
  `frameSpace[2]`), and `fn_8003CA6C` and `x_vsprintf` get the retail frame with it. But `fn_8003A850` saves five
  FPRs in an 88-byte frame with 8 bytes of locals, so it was built without it. Split the suite first.

## Frame still wrong with the flag (retail / off / on)

| Function | Retail | Off | On |
|---|---|---|---|
| `HandleFootSphereCollision` | 224 | 208 | 232 |
| `fn_8016859C` (`player_cliff_detection`) | 216 | 200 | 208 |
| `fn_80164168` | 1584 | 1576 | 1592 |
| `fn_8015B634` | 304 | 200 | 296 |
| `fn_801B8430` | 424 | 368 | 408 |
| `fn_8017383C` | 368 | 560 | 584 |
| `fn_801B8FD4` | 624 | 824 | 856 |
| `fn_801BB990` | 152 | 128 | 144 |
| `fn_801A1028` | 184 | 96 | 136 |

`fn_80166940` has the retail frame (4232) with the flag, but its source is still incomplete. For three
other units (`player_ground_pound`, `player_claw_spin`, `player_ledge_grab`) the source is not
the full function yet, so frames mean nothing there.

## Follow-up: the main loop suite was split

Alternatives ruled out first, each by a compile:

- Flag off for the whole file: `fn_80042150` and `fn_800417F8` match only with never-read stack pads
  (`frameSpace[2]`, `frameSpace[4]`: 8 bytes per saved FPR). Without them, 91/99 and 225/238.
- Flag on for the whole file: `fn_8003A850` gets a 128-byte frame against 88. Retail has 8 bytes below the saved
  registers, and the flag needs 40 for its five FPRs, so no source can give the retail frame.
- Switching inside the file: this compiler ignores `#pragma ps-float`, `target("ps-float")` and `ps_float`.

The suite is now `platform_game_main_loop_suite` (0x80030B14-0x8003FAC8, flag off, 41/233) and
`game_main_loop` (0x8003FAC8-0x8004448C, from `QuagMain`, flag on, 126/126, both pads removed).

`game_main_loop` was then cleaned of fake code and promoted: see [its notes](../units/game_main_loop/index.md).
