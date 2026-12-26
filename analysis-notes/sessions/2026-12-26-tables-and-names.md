# Method tables and names (from 2026-12-26 10:50)

The project owner is out and told this session to follow the coordinating session. Its split: this session takes the method tables, then names, then `SampleManager`, `x_memory`, `x_bitmap` with `x_init`
(the last two only after the coordinating session has landed there). It works on `.data` in front of the table block, the SDK texts, and `.bss`. No push. New kinds of exception wait for the owner. Stop at 80% of the weekly limit.

## Done

| Commit | What |
|---|---|
| 04d5e30f | 12 names of `CFreeFollowCameraBehavior` and `CSounds` |
| adca3c11, e564a254 | Tables of the three blur effects, the water warp, the snapshot effect and `RingsGameAI` (3). The names of `CRingsGameAI`, `CRumbleGameAI` and the three copies of `CTakeAwayUserControlAI` were mixed up; corrected. `rename.py --retract` |
| 803b8b3b | `Backdrop` and `HUD` on the shared `CActor`, own tables |
| f718d680 | 115 names from the slots of the method tables |
| b3e5e82a | `portal_renderer`: two tables, names one slot off corrected |
| 24a50c55 | `static_mesh_resource`: two tables, eight names |

## Open tables, with what each needs

- `WaterMeshResource` (0x802D1D80, 0x802D1F38), `WaterMeshBaseResource` (0x802D2D90, 0x802D2F48): on the real `CMesh` of `mesh.hpp`, as `DynamicMeshBase` and `static_mesh.hpp`. Their shared types are in `world_effects_front.hpp`.
- `DynamicMesh` (0x802D2178): derive it from `CDynamicMeshBase` (`dynamic_mesh_base.hpp`).
- `GC_MaterialManager` (4 tables), `ps2_alpha_manager` (0x802D23C0), `shimmer_effect` (left alone by agreement).
- `FreeFollowCameraBehavior` (0x802D2FD0): the inline members of the class would be written out. Not without an exception.

## Names

About 65 slots of method tables are left without a name, mostly copies of `TResourceManager`, `CPortal`, `CNavLink` and `CGame`. The way: compare each table with the one of the base class; the slot gives the method, the PS2 list the spelling.

## State

`static_mesh_resource`, `WaterMeshBaseResource` and `WaterMeshResource` are done (two tables each).

`DynamicMesh` is done too (tables 0x802D2178 and 0x802D2300). Its types are out of `enemies_world_combat_tail_types.hpp`; that header now serves the material, shadow, fog and alpha managers, `System` and the movies only.
Wrong names corrected with it: 0x800B3A78 is `Iff::readMisc` (it had `readS32`), 0x800B4008 `readS32`, 0x800B3F80 `readS8` (INFERRED), 0x800B3FA0 `readU8`. Open: 0x800B3F04 and 0x8023D9D0 could both be `Iff::exitForm`.

`GC_MaterialManager` (four tables) and `ps2_alpha_manager` (one) are done.

`x_files` library, from the string blocks (one for each original file) and the order of the PS2 build:

- `x_memory_heap` has all five operators now; `allocator_debug_dispatch` is gone. `small_block` and `small_block_init` are one file.
- `x_init` stays a file of its own. `x_init`, `x_math` and `x_plus` own their strings, and `x_math` owns the table of bit masks (0x8027106E).
- Name corrected: `__nwa__FUiPCci` was at 0x801388B4, which only takes a size (`__nwa__FUi`); it belongs to 0x8013890C.
- `SampleManager` is a file of its own since the earlier split (`audio_sample_manager`).

Next: more function names (table slots that are left, and the order of functions between two known neighbours).
