# Three classes in two halves (approved by the project owner on 2026-12-26, through the coordinating session)

Only this step is approved: `DynamicMeshBase` (A, B), `FreeFollowCameraBehavior` (A, B), `Sounds` (`SoundsA`, `sounds_tail`). No push. If one resists, note it and go on. Report to the coordinating session at the end.

**Way** (as for `PredefinedLinkEvents`): one header with the real class, checked with offsets; then half by half; then `joinmany.py`. All in the work tree `joins`, tools in `analysis-notes/runs/joins-tools`
(`u.sh`, `autopair.py`, `rocmp.py`, `qd.py`, `vtown.py`, `night.sh`, `nland.sh`, `cfgfix.sh`). After every batch: `main.dol` identical, 10,699 exact, tests, lint and asmcheck clean, then land.

| Class | Halves | Real base | Own types now |
|---|---|---|---|
| `CDynamicMeshBase` | A 0x80209018-0x8020C050 (729 lines), B 0x8020C050-0x8020C94C (302) | `CMesh` in `mesh.hpp` | A: `blend_backdrop_hud_types.hpp`; B: `mesh_base_types.hpp` |
| `CFreeFollowCameraBehavior` | A 0x8020F0EC-0x80213BB0 (954), B 0x80213BB0-0x80215604 (518) | `CCameraBehavior` in `camera_behaviors.hpp` | A: `water_mesh_follow_types.hpp`; B: `follow_cone_probe_types.hpp` |
| `CSounds` | A 0x8007F0F4-0x80080610 (474), tail 0x80080610-0x80082434 (1164) | `CGameClassAllocator`; methods are declared in `actor_components.hpp` | A: `post_effect_and_sound_types.hpp`; tail: its own |

The halves of a class stand next to each other in code, so each pair is one original file.

## Attempts

- 2026-12-26: started; `DynamicMeshBase` first.
- 2026-12-26: **`DynamicMeshBase` done**: one file, 47/47, real class on the real `CMesh`, own method table. Data in the build 44.98% -> 45.03%.
- 2026-12-26: **`FreeFollowCameraBehavior` done**: one file, 63/63, on the real camera classes. Its method table stays external.
- 2026-12-26: **`Sounds` done**: one file, 65/65, on the real `CSounds`; 144 bytes of `.rodata` that no file had now belong to it.
