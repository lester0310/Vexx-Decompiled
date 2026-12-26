---
unit: game/engine_actors_animations
symbol: fn_8020C050
status: matched
score: 40/40
updated: 2026-12-22
levers: [literal-constants, real-constructors]
---

# engine_actors_animations

## Summary

Animated, simple and static meshes, and the water surface (0x8020C050-0x8020D7F0). All 40 functions match. Built with `-mps-float`. The unit owns
`.rodata` 0x80289EF0-0x8028A518 (1,576 bytes).

The unit joins four original source files. Each repeats the `x_debug.hpp` strings in `.rodata`:

| Class (PS2 name) | Code | Constants |
|---|---|---|
| `CDynamicMeshBase` (its end) | 0x8020C050-0x8020C94C | 0x80289EF0-0x80289F38 |
| `CSimpleAnimation`, `CSimpleAnimations` | 0x8020C94C-0x8020D2E4 | 0x80289F38-0x80289FF4 |
| `CStaticMeshBase` | 0x8020D2E4-0x8020D48C | 0x80289FF4-0x8028A090 |
| `CWaterMeshBaseResource` (its start) | 0x8020D48C-0x8020D7F0 | 0x8028A090-0x8028A518 |

The water file goes on in `water_mesh_simulation`, which owns the constants from 0x8028A518.

## Attempts

- 2026-12-22: written from the disassembly, with class names from the PS2 list. `verify_unit.py` -> 40/40 with
  the choices below; `.rodata` is identical, `main.dol` SHA-1 OK.
  - `fn_8020C3A4` (`f0`/`f13` swapped) and the `CSimpleAnimation` constructor (order of the constant loads) match only with literals, so the unit owns its `.rodata`.
  - `fn_8020D034` matches only as a real constructor with members that have constructors. The same stores in a free function move one `addi`.
  - `fn_8020D0B0`: an inline `IsEmpty(list)` on the member itself gives the second load of `last`. A local reference to the list removes it.
  - `fn_8020D2E4`: `SetFlags`/`ClearFlags` methods of the material manager.
- `lbl_80289F2C` (two zeros) has no reader in the game. It is probably left from an inline function that the linker removed; that is not proven.

## Sources

- `analysis-notes/runs/ps2-gc-function-matches.tsv` (names), `tools/names/ps2_disasm.py UpdateWaterPosition__22CWaterMeshBaseResourceFf`.
- 2026-12-26: `engine_actors_animations` was split into its original files: `DynamicMeshBase`, `SimpleAnimations`, `StaticMeshBase` and `WaterMeshBaseResource`. Each function's constants lie behind the string block of its own file, which gives the borders. All functions stay exact.
