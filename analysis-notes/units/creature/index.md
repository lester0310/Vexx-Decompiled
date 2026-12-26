# Creature

- **Source:** `src/game/Creature.cpp`: `CCreature`, `CSimpleCreature` and `CBossCreature`. The class is in `creature_class.hpp`. The file name is from the PS2 build.
- **Range:** 0x801C3410-0x801CFA48, 256 functions; `.rodata` 0x80283108-0x80284428; `.bss` 0x8031EBA4-0x8031EBB4
- **Status:** Matching, 256/256

## Attempts

- 2026-12-26: joined from 13 units, plus three functions of `enemies_projectile_throw`: 0x801CFA1C is the static initializer of this file. The rest of that unit is `CreatureAnimationOverlays`.
  - Real methods of the real class; the six view headers of the old units are not used here. The property tables and the mode table are in the file now.
  - `CCreature` and `CBossCreature` have a pure virtual destructor (slot 91 of their method tables), so both are abstract.
  - `CGeneralAi` is no base class on the GameCube: with it as a base, the destructor sets a method table that retail does not set (280 of 268 bytes). `CCreature` has its functions.
  - The property tables prove the nested classes `CCreatureLeash` and `CTimings`.
  - `m_savedElasticity` was called friction before: the field is 24 of `CBasicPhysics`.
  - 0x801CC9C4 is called through its C name in `IsOutsideLeashRange`: retail does not expand it there, but writes it before that function.

## Request for an exception, 2026-12-26 (kind: separate copies of inline functions that the original linker removed)

**What:** `DensityOf` and `LeaveStun` get `__attribute__((section(".stripped")))` behind `MATCHING_BUILD`, and one stand-in, `UnreadProperties`, exists only with `MATCHING_BUILD`.
The list `ReturnTasks` has its last 0 only without `MATCHING_BUILD`.

1. **Levers tested.** All 256 functions are exact in every form below; only `.rodata` is not.
   - Without the exception: 28 bytes are missing (0.0 at 0x80284308; 1.0 and 0.0 at 0x80284334; 16 bytes of 0 at 0x802843A8), so all later constants move and `main.dol` differs.
   - Named constants (the usual lever): the compiler writes them before the constants of all late functions, so at the wrong place.
   - Late functions as ordinary functions: then named constants could stand between them, but the static initializer 0x801CC948 is written last and not in the middle, as in retail.
   - `static const` data that nothing uses: the compiler leaves it out. A `volatile` one goes to `.data`.
   - With the exception: `.rodata` is identical, `main.dol` is identical.
   - `ReturnTasks` with its 0: the file has a `double`, so its section is padded to 8 bytes and ends at 0x80284430, but the next file starts at 0x80284428 or 0x8028442C. `main.dol` differs.
2. **Earlier approvals.** `Particle` (2026-12-23): the same kind, `RenderParticle` and `DiffersFromOne`. `GC_Engine` (2026-12-22): stand-ins for stripped functions, like `UnreadProperties`. No earlier case has the 0 of a list.
3. **What it does.** `DensityOf` gives the density of an actor, `LeaveStun` ends the stun of a creature. The game runs the expanded copies of both; only the unused separate copies are removed, as in the original.
   Their names are guesses, their code is not. `UnreadProperties` never runs and is a guess. A port leaves `MATCHING_BUILD` undefined: it keeps both functions, drops the stand-in, and has the 0 at the end of the list.
