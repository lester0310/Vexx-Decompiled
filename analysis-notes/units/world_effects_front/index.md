---
unit: game/world_effects_front
symbol: 0x801F4698-0x801FEF00
status: code exact, constants open
score: 120/120
updated: 2026-12-24
levers: [shared loop variable, empty search loop, setter by reference, index sum in steps]
---

# world_effects_front

## Summary

World effects of the platform layer: portals, meshes, sorting, particles, render textures and the material stages (`fn_801FD0C8`).
The code of all 120 functions is exact. The unit is still `NonMatching`: it owns no `.rodata` in `splits.txt` yet.

## Attempts

- 2026-12-24: 55 to 120 of 120 functions exact. Compared instruction by instruction with relocations: the targets of all 1045 local branches,
  and the values of all 114 constants, equal the retail image. `verify_unit.py --all` gives 85 `OK`; the others fail only at constants
  (retail has `lbl_80288xxx`, ours has `.rodata+N`) and at the write pipe (retail has the number, ours the symbol `GXWGFifo`).
  `lint_fakes.py`: 0 blocking. `asmcheck.py`: 0.
- `tools/match/check.py` shows 116: it counts `GXWGFifo` in `fn_801F8138`, `fn_801F8364`, `fn_801FAE14` and `fn_801FB750` as a difference.
- `fn_801FD0C8` (1934 instructions) hid two swapped constants (0.05 and 0.5) behind equal instructions. Compare constant values, not only code.

## Blockers

- The order of the constants. The retail range starts near 0x80288058. These places are not in rising order in our object:
  the first 32 bytes (used by `fn_801F9264`, retail 0x80288870), the constants of `fn_801F4860` (0x802881A0) before that of `fn_801F5804`
  (0x80288168), and 0x80288B38 after 0x80288B3C in `fn_801FB080`.

## Sources

- Levers: "Shared variables and loops that vanish" in `analysis-notes/evidence/compiler-lever-playbook.md`.

## Split (2026-12-24)

The unit held about ten original files. It is now twelve units, all complete (120 of 120 functions, `main.dol` equal): snapshot_effect_base, suck_hole_effect,
water_warp, frame_store, portal_renderer, mesh_iff_loader, quad_renderer, static_mesh_resource, ribbon_batch, water_resource, platform_messages, render_stage.
The order problems above had these causes: the "SIZE" strings came from an inline function in the shared header (moved to static_mesh_resource.cpp); the water warp strings come
from inline functions in the original; 0.0625 in `fn_801FB080` is a `const float` before the loops.
