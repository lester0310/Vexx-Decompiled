# Creature

- **Source:** `src/game/Creature.cpp`: `CCreature`, `CSimpleCreature` and `CBossCreature`. The class is in `creature_class.hpp`. The file name is from the PS2 build.
- **Range:** 0x801C3410-0x801CFA48, 256 functions; `.rodata` 0x80283108-0x80284430; `.bss` 0x8031EBA4-0x8031EBB4
- **Status:** Matching, 256/256

## Attempts

- 2026-12-26: joined from 13 units, plus three functions of `enemies_projectile_throw`: 0x801CFA1C is the static initializer of this file. The rest of that unit is `CreatureAnimationOverlays`.
  - Real methods of the real class; the six view headers of the old units are not used here. The property tables and the mode table are in the file now.
  - `CCreature` and `CBossCreature` have a pure virtual destructor (slot 91 of their method tables), so both are abstract.
  - `CGeneralAi` is no base class on the GameCube: with it as a base, the destructor sets a method table that retail does not set (280 of 268 bytes). `CCreature` has its functions.
  - The property tables prove the nested classes `CCreatureLeash` and `CTimings`.
  - `m_savedElasticity` was called friction before: the field is 24 of `CBasicPhysics`.
  - 0x801CC9C4 is called through its C name in `IsOutsideLeashRange`: retail does not expand it there, but writes it before that function.
- 2026-12-26: `-finline-functions` tried, not used: many functions change their group; not looked into further.
- 2026-12-26: The compiler writes the method table of CCreature (0x802C2830, 1704 bytes, unit Creature_table). Only pragmas changed. The pragma for the class stands before it, and #pragma interface after its opening brace: without the second one the compiler also writes 15 separate copies of the small functions in the class.

## Request for an exception, 2026-12-26 (kind: separate copies of inline functions that the original linker removed)

**What:** `DensityOf` and `LeaveStun` get `__attribute__((section(".stripped")))` behind `MATCHING_BUILD`, and one stand-in, `UnreadProperties`, exists only with `MATCHING_BUILD`.

1. **Levers tested.** Each form was compiled; the numbers come from the compiled object.
   - With the exception: 256/256, `.rodata` and `main.dol` identical.
   - Both helpers as plain inline functions before the late ones, no stand-in: 256/256, but 28 bytes of `.rodata` are missing (0.0 at 0x80284308; 1.0 and 0.0 at
     0x80284334; 16 bytes of 0 at 0x802843A8). All later constants move, so `main.dol` differs.
   - Both helpers at their places without the attribute: the 12 bytes are there, but two functions too many are in `.text`; the 16 bytes are still missing.
   - Named constants (the usual lever): written at offsets 0x11E8 and 0x11EC, before the constants of all late functions. Retail has them at 0x1200 and 0x122C.
   - Late functions as ordinary functions: the static initializer 0x801CC948 is written at the end (0xC564) and not in the middle (0x9538), and 249 of 256 are exact.
   - `static const` data that nothing uses, also with `volatile`: the compiler leaves it out.
2. **Earlier approvals.** `Particle` (2026-12-23): the same kind, `RenderParticle` and `DiffersFromOne`. `GC_Engine` (2026-12-22): stand-ins for stripped functions, like `UnreadProperties`.
3. **What it does.** `DensityOf` gives the density of an actor, `LeaveStun` ends the stun of a creature. The game runs the expanded copies of both; only the unused separate copies are removed, as in the original.
   Their names are guesses, their code is not. `UnreadProperties` never runs and is a guess. A port leaves `MATCHING_BUILD` undefined: it keeps both functions and drops the stand-in.

**Decision, 2026-12-26:** the coordinating session approved `DensityOf`, `LeaveStun` and `UnreadProperties`, by delegation. **To be reviewed by the project owner.**
A fourth request (the list `ReturnTasks` without its last 0) was refused as not needed: it came from a wrong count. The file ends at 0x80284430, so the list has its 0.
