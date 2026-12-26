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

**Next: `DynamicMesh` (table 0x802D2178).** It must derive from the real `CDynamicMeshBase`. Measured on 2026-12-26: `enemies_world_combat_tail_types.hpp` has its own `vector3`, `CSkeleton`, `CSkinnedMeshResource`,
`CMorphTargetsBase` and `x_std::allocator` (through `materials_textures_types.hpp`), and eight other files include it. Way:

1. Move what only `DynamicMesh.cpp` and `MorphTargets.cpp` use (skin types, `MorphChannel`, `MorphWeightList`, `CDynamicMesh`, the resource) out of that header into one on `dynamic_mesh_base.hpp`. `MorphChannel` is
   `Anim::CStreamData`, `MorphWeightList` is `Morph::CMorphTable`.
2. Then `CDynamicMesh : public CDynamicMeshBase` with `m_lights` (720), `m_clients` (984) and `m_offset` (988). `self->flags` is `m_options`, bit 4: the vertices are moved.
3. Four functions contain approved assembly (`fn_80203208`, `fn_80203244`, `fn_802034D8`, `fn_802038C4`): they only take `self->matrices`. Do not touch the assembly; `docs/asm-exceptions.md` has the exact counts.

After it: `GC_MaterialManager` (4 tables) and `ps2_alpha_manager` (0x802D23C0), which stand on the same header; `x_memory` (4 units), `x_bitmap` with `x_init` (free again), `SampleManager`.
