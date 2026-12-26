---
unit: game/ps2_material_and_shadow_managers
symbol: ps2_material_and_shadow_managers
status: near-match
score: 35/36
updated: 2026-12-24
levers: []
---

# ps2_material_and_shadow_managers

## Summary

Materials, lights and shadows on the GameCube, 0x801FEF00-0x80201EE8.

## Attempts

- 2026-12-24: 34/36, split from `enemies_world_combat_tail`; the history of the open functions is in that note.
- 2026-12-24 (Fable pass): 34 → 35 of 36. `fn_801FFBF0` exact, 496/496 (0 branch targets, 0 of 79 constants differ, lint 0 blocking). Two changes: (1) declaration order `lastTime, lastTimer,
  lastThrough, lastForce, lastShadowed` (5 of the 120 orders of these five give the retail start; the earlier passes only moved `lastForce` and `lastThrough`). `lastForce` stays the one on the
  stack and reload takes its -1 from the register of `lastThrough`. (2) `ActivateMaterial(material, 0, lastTime = client->time, lastTimer = client->timer)`: the timer is loaded after the
  `this` adjustment, as in retail. With only `lastTimer = ...` as argument it is exact too; only `lastTime = ...` gives 4. About 175 forms measured with `variants.py`.
  `verify_unit.py --all` still reports `FAIL` for 14 functions of this unit, also for ones that did not change; `check.py` and `constants.py` are the measure here, the coordinator should look at it.
- 2026-12-26: lbl_802A7F58 was the tenth element of lbl_802A7F34 (GX_TEXMTX9), not a variable. The four tables moved to a table unit. `verify_unit.py --all`: 23 of 23 functions exact.

## Blockers

- `fn_80200D58`: 13 of 170 differ (not part of this pass).
- 2026-12-24 (Fable pass, linked): the unit is `Object(Matching, ...)`, 36 of 36, DOL SHA-1 OK, `verify_unit.py --all` 0 FAIL, 0 asm. Steps:
  - `.rodata` 0x80288CE0-0x80288F50 in `splits.txt`. The last constant (0.5 at 0x80288F50) is `extern const`: our section is aligned to 8 and its padding would push `ps2_system_install`.
  - The three `x_debug.hpp` strings (0x80288E30) are named arrays in front of the shadow manager's constructor, where retail has them.
  - `fn_80200D58`: `depth` is declared before `GXBegin`, so its constant comes after 0, 4, 1. The 13 "different" instructions of `check.py` are only the pipe address: retail's split object has the number, ours the symbol `GXWGFifo`; the linked bytes are equal. A cast of 0xCC008000 gives `lis; ori` and is wrong (23).
  - `config.yml`: one `add_relocations` entry (`ha` at 0x801FF5E0 to `lbl_80288D90`), which the splitter did not find.
- 2026-12-25: `CPS2Material` cannot make its own method table (0x802D2068) for now. Tried once: the class in a header of its own without `#pragma interface`. The table comes out, but also separate copies of the inline constructor and of `ApplyAlphaTest`
  (38 functions against 36). By decision of the coordinating session there is no exception request for it; try again when the header of the class is shared.
- 2026-12-26: `ps2_material_and_shadow_managers` was split into its original files: `GC_MaterialManager` and `GC_ShadowManager`. The string block of each file gives the borders. All functions stay exact.
- 2026-12-26: the four classes are in `gc_material_manager.hpp` without `#pragma interface`, 23/23, own method tables (0x802D1FC0, 0x802D2068, 0x802D20A8, 0x802D20E0). This solves the blocker of 2026-12-25 without an exception:
  - inline members are free functions in the source file, so no copies are written out;
  - `CPS2RenderStage` has no constructor of its own (an implicit one leaves no copy), and its field is set after `new`;
  - the texture and the material are built by `operator new` and an inline `Construct`. For a store into a list, `list[i] = (Construct(object, i), object)` gives the order of retail. About 25 forms measured: a maker that returns the object
    gives 27 of 46 (`CreateNewMaterial`) and 18 of 55 (`NewMaterialFromBitmap`) different, a reference to the place in the list matches only the first one.
