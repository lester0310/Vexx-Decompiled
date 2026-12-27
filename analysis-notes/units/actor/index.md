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
- 2026-12-26 (join, step 3, `MoveWithStepping`): the source went from 82 to 69 of 869 with ordinary C++. An **exact form (869/869) is known, but it needs two statements that do nothing**; not in the source, see the request below.
  - `again = 0;` is the first statement **inside** the loop: retail's jump back at 0x800C3E20 goes to the `li r27,0` at 0x800C37D8. The older notes called this "seven instructions later than ours".
  - `CCollisionResponse()` assigns its members in its body, in the order of the class (1, 0, 4, 0). With initializers the 0 of the response in the loop gets a register of its own. 24 orders of assignment measured: this one 2, the next best 6 (with the test form of that time), initializers 11.
    All other functions of the file stay as they were. This replaces the older explanation (more instructions in the loop).
  - The stepper (`info`) needed two more uses for r19. **One** test of its height in the loop is enough, because a use in a loop counts twice; the two dead tests of the older test form are not needed. The same test gives the order of
    `lfs f31` and `lfs f0,16(r19)`: without it the second scheduler sees two users of the height and one of the 0.0.
- 2026-12-26, **request for an exception, approved by the project owner on the same day** (`MoveWithStepping`, two inferred values that nothing reads):
  `CGroundStepper* stepper = DirectStepper(*this); if (stepper) stepper = 0;` as the first statement, and in `StrideOf` `float stride = stepper.m_height; if (stride == 0.0f) stride = usual;` before the real test.
  1. Levers, instructions different (of 869): none 69, start only 41, `StrideOf` only 29, both **0**.
     Start (with the value in `StrideOf`): test of the stepper, of `m_level`, of `m_settings`, `for (int k = 0; k < 0; ++k) { }` or `if (0) { loop }` 0; a pointer of `space` 2; the mesh 10; `do { } while (0)`, a `float` loop, the motion or the specialties 29.
     Start, ordinary forms: 16 of `DirectStepper` and the condition (29 to 83) and 13 of `ActiveStepper`, among them the four early returns that the PS2 code shows (29 to 98; early returns alone 74 to 108 before).
     `StrideOf`, ordinary forms (with the start): about 40 (ternary, one or two returns, named values, `Has...` helpers, nested calls, 0.0 in a variable): 41 or more. `if (h != 0.0f) h = 0.0f;` in place of the value also gives 0.
  2. Earlier approvals of the same kind: `first` and `nudge` in `MoveWithoutStepping`, the loops of `Scale` and `Move` (all in this file, 2026-12-26). Alike: retail shows a trace, not the statement. Unlike: none known.
  3. The function moves an actor that can climb steps: up, ahead, down. The two values change nothing. That something stood there is shown; what it was is a guess. A port can drop both.
  - Checked with the exact form built as `Matching` (then undone): `main.dol` OK, 10,709 functions, `complete_data` 735,612.
  - `verify_unit.py game/Actor --all` still reports `MoveWithoutStepping` 437/439 then: the retail object that dtk makes has `lis r19,0x8026` at 0x800C40C8 without a relocation. The linked game is the same.
- 2026-12-26 (coordinating session): with the approved values `MoveWithStepping` is 869/869 and `Actor.cpp` is `Matching`: 370/370, `main.dol` OK, 10,709 functions, 1,184 more bytes of data. dtk missed two `lis r19` relocations to 0x80267790
  (0x800C40C8, 0x800C4280); they are in `config.yml` like those of `Level.cpp`, and `verify_unit.py` passes for all functions.
