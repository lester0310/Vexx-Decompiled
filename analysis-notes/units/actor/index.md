# Actor

- **Source:** `src/game/Actor.cpp`, the original file name from the PS2 build. Classes in `src/game/actor.hpp` and `src/game/actor_components.hpp`.
- **Range:** 0x800CAB80-0x800D6FF0, 305 functions; `.rodata` 0x80267A70-0x80267C6C, `.bss` 0x80309F78-0x8030A048. The constants from 0x80267C6C to 0x80267CC8 are in `actor_constants.cpp` (data only)
- **Status:** Matching, 305/305, without an exception
- **The rest of the original file:** `actor_collision_response` (0x800BA1C4) and `actor_hierarchy_behavior_suite` (0x800C2300) come before it. The second has four unfinished functions (`MoveWithStepping`, `MoveWithoutStepping`, `Move`,
  `Scale`), so both stay units of their own until those match
- **Older notes:** the folders of the old units, such as [`actor_grid_and_links`](../actor_grid_and_links/index.md)

## Attempts

- 2026-12-26: joined from 38 units (`actor_grid_and_links` to `actor_creation_lookup`) on the shared classes. All functions, constants and variables are exact.
  - **Border:** `FindCreationInfo` (0x800D6FF0) stands behind the startup function, so it belongs to another file: `ActorCreation.cpp` (1/1).
  - **Order of the source:** the small functions come after the static initializer in retail. They are `inline`, after `#pragma implementation` and `#pragma interface`. The texts of `ChooseActorTypeName` and `ChooseParticleName` stand
    among the constants of the grid functions, so all small functions up to there come before `SetUpdateGridPlacement` in the source, and the rest at the end.
  - **Constants that nothing reads** (0x80267BA4-0x80267C60) are in the table `s_constants`. The first two (0x80267B9C, 0x80267BA0) are read by the copy of the constructor of `quaternion` in `engine_quaternion_spline_trees`.
    The zeros of `UpdateHealth`, `UpdateBouncer` and `UpdateDamager` are literals: about 5,500 forms with a label gave other registers in the last two.
  - The five constants of the initializer have two C++ names for each symbol. With one name, the compiler puts the value into a second place.
  - `CMachinePartFormula::Update` returns the time that is left. `ConstrainByFormulaConnection` passes the result on without a new load.
  - `Color` gets its value from the helper `Black` (INFERRED), which holds the `static` object. With the object in `Color` itself, the compiler writes `Color` before the initializer.
  - 0x8030A014 is one structure of 44 bytes (`UpdateState`): the start, the step of gravity (0x8030A020 before) and the push of the actor that is updated. The names are INFERRED.
  - Names: 43 from the order of the PS2 file, 9 INFERRED. 0x800D54F8 had a wrong name; it is `IsFacing2D`. 0x800D3AE0 (the end of a static object of the movement) has no name yet.
  - `rename.py --correct` refused a name when only its arguments were new; fixed.
- 2026-12-26: writes the method table of `CActor` (0x802AB070, 792 bytes): `#pragma interface "actor_class"` around the class in `actor.hpp`. No copies of small functions. The symbol is `__vt__6CActor` now (was `_6CActor_virtual_table`).
- 2026-12-26 (join, step 2): `Actor.cpp` is one file from 0x800BA1C4 to 0x800D6FF0 (370 functions, 369 exact). It holds `actor_collision_response` and `actor_hierarchy_behavior_suite` now; their notes stay in their own folders.
  `NonMatching` until `MoveWithStepping` is exact: `main.dol` links the retail object. The unit owns all of its data: `.rodata` 0x80267598-0x80267C6C, `.data` 0x802A62D0-0x802A62F0, `.bss` 0x80309DE4-0x8030A048.
  Our sections have the same bytes as retail (compared with a script). `complete_data` falls by 1,208 while the unit is open and rises by 2,392 when it matches (1,184 more than before the join).
  - The usual parts (`NoMotion` twice, `Default` twice, `NoAngularPhysics`) and the depth counters of `Move` and `Turn` are ordinary static variables of their functions. They give retail's order of `.bss` and `.data`.
  - `NoAutoSpin` is the exception, because it has a destructor: the compiler writes the cleanup `__tcf_0` before the function, retail has it at 0x800D3AE0 among the small functions. So `ParseProperty` holds only its memory, as in `Emit.cpp`,
    but inside the function: a file variable comes too late in `.bss`. `-finline-functions` does not explain the place: 4 more functions differ and the order of the functions changes.
  - `NetRotation` needs a product of quaternions of its own (`Combined`); with `operator*` of the other parts 145 against 136 instructions.
  - `actor_constants.cpp` stays apart. At the end of `Actor.cpp` its constants come before the three `0.0` of `UpdateHealth`, `UpdateBouncer` and `UpdateDamager` (0x80267C60-0x80267C68), which the compiler writes last. With labels for these three
    the order is right, but `UpdateBouncer` and `UpdateDamager` swap f12 and f13 (18 forms tried, best 12 lines of difference).
  - The row of this file in `tools/names/source_files.tsv` had no start address and one column too many; corrected.
