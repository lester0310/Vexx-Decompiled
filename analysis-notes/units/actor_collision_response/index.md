---
unit: game/actor_collision_response
symbol: CActor (42 functions, 0x800BA00C-0x800C23E4)
status: matched
score: 40/40
updated: 2026-12-25
levers: [mps-float, constant-from-inline-function, inline-clear, cross-jump]
---

# actor_collision_response

## Summary

The core of `CActor`: construction, setup, the update of one frame, movement and the response to collisions. All 40 functions are exact, and the unit owns its constants. Promoted on 2026-12-25.
The unit needs `-mps-float`. The types are in `src/game/actor_collision_response.hpp`; most member names are inferred from their use.

## Attempts

- 2026-12-24: all functions written, 1 to 40 of 42 exact (`check.py`). The addresses and the 205 constants of the exact functions other than
  `fn_800C13C0` agree with retail (compared with a script; `verify_unit.py` shows `FAIL` for functions with constants while the unit does not own its `.rodata`).
- 2026-12-24: the ramp in `UpdateBasicPhysics` divides by `0.3f - 0.1f` (0x3E4CCCCE), not by `0.2f`.
- 2026-12-24 (match/navigation): no change, 40/42. Measured with stack offsets ignored, `Update__6CActorFf` has 25 different instructions.
  - `fn_800C13C0`: about 30 more forms. Allocator dump: the loaded friction (pseudo 93, short) is allocated first and takes f1, because it is copied straight into `friction`, which prefers f1 (argument of the calls).
    Retail has it in f0. With a second variable for the product (`float product = friction * self.Friction()`) it does get f0, but then so does `friction`, and the friction of `self` gets f1 (6 different).
    Needed: one more copy between the loaded value and `friction` that is still there at allocation, while `friction *= ...` stays. Accessors of the material that return int or bool: 6 to 13 different.
  - `Update__6CActorFf`, passenger loop (instructions 767, 819, 822): `const vector3& center = m_sphere.m_center;` and `arm(position.x - center.x, ...)`, as in `fn_800C1AE8`, gives retail's pointer `this + 72`.
    It is not in the source, because the count rises (25 to 34): the compiler then also moves the address of `yTurn` out of the loop and needs one more saved register. Retail moves only `center` and `xTurn`.
    Best idea: the loop had more instructions when loop.c ran (its limit depends on their number). Tried: gravity as reference or copy, force by constructor, torque as member, reference or vector, an inline function for the turns (frame 8 smaller, 52).
  - Clear of the angles: constructors `vector3(float)` (list, assignment, `SetAll`), a static `Zero()`, `vector3().Clear()`: 25 to 33, none better.
  - Slot of 16 bytes: `push` in a chain or at function level, named temporaries for the products, the angles by constructor: the frame stays 4536 (or 4552).
- 2026-12-24: .rodata prepared, not promoted. Order and values equal retail over 0x80267524-0x80267734, except in `Update` (open: 1e30 and 0.5 swapped). **Two original files**: Trajectory.cpp is
  0x800BA00C-0x800BA1C4 with .rodata 0x80267524-0x80267598, both functions exact. It is the unit `trajectory` now, so 38 of 40 are left here. Actor.cpp starts at 0x800BA1C4 / 0x80267598 and goes on in `actor_hierarchy_behavior_suite`
  (0x80267734) and later units. In `fn_800C1AE8`, 1.0 comes first with `const float one = 1.0f;` at the start.
- 2026-12-24 (PS2-first pass): `fn_800C13C0` still 3 of 458. PS2 tests `material && !(friction < 0)` and then loads the friction again. 26 forms gave 3 to 49. With the product in a second variable (`friction = chosen * self.Friction()`)
  the first load goes to f0 as in retail, but then the whole choice is in f0 (5 or 6 differ). Next idea: a form between the two, where only the tested value has its own register.
- 2026-12-24 (PS2-first pass): `Update__6CActorFf` still 213 of 1599 (25 with frame offsets hidden). PS2 uses one accessor (`IsNull() ? 0 : ...`) for all tests of the turn times and of the platform. An unfinished search over the accessors of these
  11 places: 23 at best (`Get() ? ... : 0` in the platform test, but 1597 instructions), not used. Reading of retail (not confirmed with dumps): `mr r11,r9` at 493 and the loads into r11 at 517 and 620 look like one value that gcse shares
  (copy, insertion, insertion), so the load at the platform test was removed there. Next idea: compare the `-dG` dump and find why gcse does not share ours.
- 2026-12-24 (match/update): `Update__6CActorFf` 213 to 24 of 1599. This replaces the older ideas in "Blockers" for this function. `fn_800C13C0` was not touched (3 of 458).
  - Frame (213 to 27): the unread `push` record has 16 bytes, not 12 (`PushRecord`; the last member is INFERRED, nothing reads or writes it). `combine_temp_slots` adds the sizes 12 + 12, splits off 16, and the rest of 8 is too small for the next vector.
  - Clear of the angles (27 to 24): a local vector with `if`/`else`, an inline function that copies `m_angles` into it, and `Set(0, 0, 0)` on it. About 50 forms; `SetAll`, returned vectors and out parameters do not give the `r27` stores.
  - `m_specialties` (24 to 11, NOT in the source, needs a decision): `isTurned = 1;` (or `= 0`, or `isFree = 0`) after `SetCollides(1)` at the end of the turn block. Nothing reads the value. It keeps a label apart until gcse has run,
    so all three places (493, 517, 620) become exact. The same statement before `Turn` does nothing.
  - Passenger loop (the other differences): `vector3 arm = passenger->Position() - Position();` gives the pointer `this + 72` but `loop.c` then also moves the address of `yTurn`. Measured in the `-dL` dump: the second loop pass has 337 instructions (339 with `IsNull()` in
    `NextPassenger`, which is in the source now and changes no code); at 341 or more only `xTurn` moves, as in retail. Next idea: two more instructions in the loop that combine removes, or a life of 5 for the pointer, so that the first pass does not move it.
- 2026-12-24 (Fable pass): 38 to 39 of 40. `fn_800C13C0` is exact (3 to 0 of 458), `Update__6CActorFf` is unchanged (24 of 1599).
  - `fn_800C13C0`: the `-dg` dump shows why the load went to f1: `expand_preferences` gives the loaded value (pseudo 93) the f1 preference of `friction` at the copy where it dies. Retail's f0 means the two
    conflict, so one variable held the friction of the material and later that of `self`. In the source now: `float factor;`, `(factor = material->m_friction) >= 0.0f` in the test, then
    `factor = self.m_physics ? self.m_physics->m_friction : 0.0f; friction *= factor;`. Every statement runs; that it was one variable is inferred from the registers. `factor = self.Friction()` gives 3 again (gcse forwards the copy).
    Measured before that, 35 forms: inline functions for the choice (`if`/`return`, ternary, local): 3 or 6; `bool` or `int` test as local or inline function: 6 (the test is not threaded); a second variable `chosen` with a copy: 6;
    the body as an inline function with the choice as argument: 62.
  - `PushRecord`: `sphere` (vector and radius, 16 bytes, already in the header) and `quaternion` give the same bytes as `PushRecord` (24); a plain `vector3`, also with a constructor or a separate `float`, gives 210.
    So any record of 16 bytes fits and retail does not say which. The PS2 code keeps no trace of the local. Not changed: `sphere` would be one guess for another.
  - `Update__6CActorFf`: no new form measured for the `m_specialties` tests and the passenger loop (time). The lever above may explain 493/517/620 the same way: look in the `-dg` dump at which pseudo holds `m_specialties`
    and whether retail's r11 at 517 and 620 is one variable with two values.
- 2026-12-24 (Fable pass 2): `Update__6CActorFf` 24 to 13 of 1599; 39 of 40 exact as before. The passenger loop is exact. The 13 left are the three `m_specialties` places, and their cause is known.
  - Passenger loop (11 to 0), in the source: `vector3 arm = passenger->Position() - Position();` and `NextPassenger()` through `OwnedPtr::IsValid()` (`return !IsNull();`).
    Measured in the `-dL` dump: `loop.c` moves an address when `threshold * life >= count`; the threshold is 71 and falls by 3 with each move. The pointer `this + 72` moves in pass 1. In pass 2
    the address of `xTurn` (life 5) moves when `355 >= count` and that of `yTurn` when `340 >= count`. Retail moves only `xTurn`, so the loop had 341 to 355 instructions: ours had 339. The nested
    negation leaves two more (scc, then a test of it) that combine removes later. Count 341: `Get() ? :` 337, `IsNull() ? 0 :` 339, `IsSet()` with `? 1 : 0` 341 but 5 more instructions in the code.
    Not the cause: `bool` for `HasMass`, the spelling of `Mass`, `Weight`, the loop test, `FirstPassenger` (count unchanged, 12 forms). Notes count in a life (`NOTE_INSN_DELETED`, block notes), so a pointer of life 5 was not found (9 forms, 6 at least).
  - `m_specialties` (493, 517, 620), cause found with the `-dG` dump, NOT in the source. gcse (PRE) removes the load of `m_specialties` at the platform test in retail and puts a load at the end of each block before it:
    after the first test (`mr r11,r9`), after the `IsUpdated` test (`lwz r11` before `beq`) and in a block of its own after `SetCollides(1)`. That last block exists only when the end label of `if (isFree)` and the end label of the
    outer `if` stay two labels. `mark_jump_label` (jump.c) joins labels that follow each other unless an instruction or a `NOTE_INSN_LOOP_BEG` stands between them. In ours they are one label, the join block has five entries and PRE leaves the load there.
    So retail had, at the end of the turn block, a loop or a statement that left no instructions. Each of these gives 0 of 1599 with the rest of the source as it is now:
    `do { } while (0);`, `while (0) { }`, `for (int i = 0; i < 0; i++) { }`, `isTurned = 1;` after `if (isFree) SetCollides(1);`. Most likely a debug macro that is `do { } while (0)` in the release build.
    The PS2 code has nothing there (it loads `m_specialties` again at the platform test and shows no trace). This needs a decision (same kind as the `do { } while (0)` blocks of `GC_VRAM`); the three parts of the request are in the report of this pass.
- 2026-12-24 (Fable pass 3): `Update__6CActorFf` unchanged, 13 of 1599; 39 of 40 exact. 31 forms measured for the end of the turn block, source not changed. No real form found.
  - PS2 (`ps2_disasm.py`, 0x1e1d2c to 0x1e1d70): test, `SetCollides(0)`, `Turn`, test, `SetCollides(1)`, then at once the `m_specialties` load of the platform test. No call, store or second test after the restore.
    PS2 keeps `isTurned` and `isFree` in one register (`s1`) and masks `isFree` with 255 (a `bool`).
  - Still 13: `bool isFree`; `isTurned` reused for `isFree` (`isTurned = IsSolid() && isTurned`); the restore as `isFree ? SetCollides(1) : (void)0`, `isFree && (SetCollides(1), 1)`, `if (!isFree) ; else SetCollides(1)`,
    with `if (0) SetCollides(0);` after it; the restore as an inline function (`void`, `int` with the result dropped, early `return`); a one-word local class that only holds the flag; `angles` as a class `radian3` (the PS2 type name of `Turn`)
    with an empty inline destructor, with a constructor only, or filled through a reference.
  - Worse: the turn block as an inline function, `void`, `int` or with an early `return`: 14. A scope guard class (constructor turns collision off, destructor on): 187 with two members, 202 with one (the object goes to the stack, frame 4528).
    `SetCollides(isFree)`: 41. Two `Turn` calls in `if`/`else`: 24. Other spellings of the reused `isTurned`: 25 to 45. The whole `if` as an inline function: 44.
  - So the end of an inline function, a destructor at the scope end and a folded `else` do NOT keep the two end labels apart. Only an instruction that is dead later does: besides the four forms of pass 2,
    `isTurned = TurnFreely(*this, angles, isTurned);` (an inline function that returns `isFree`; the dead store of the result stands after its last label) gives 1 of 1599 (`addi r5,r1,4128` for `mr r5,r27`, from the reference parameter).
    That is the same guess as `isTurned = 1;` and is not in the source. The decision asked for in pass 2 is still open.
- 2026-12-25 (check after the naming phase): `Update__6CActorFf` 13 to 0 of 1599, 40 of 40 exact, same order; the 10 "different" constants are other names for the same addresses. Approved by the project owner on 2026-12-25 and merged.
  - `Turn` returns `int` (its definition in `actor_hierarchy_behavior_suite`, and PS2), but this unit declared it `void`. With the right type: `int turned = Turn(...); if (isFree) SetCollides(1); isTurned = turned;` gives 0.
  - It is still a guess: nothing reads `isTurned` after that, and PS2 does not keep the result of `Turn`. But the value is real, not an invented constant, and a port can keep or drop the line.
  - Measured with the `int` type: result unused, `isTurned = Turn(...)` or `|=` directly: 13. `if (turned) isTurned = 1;` after the restore: 2. An inline function that returns the result: 14, or 1 with `isTurned = ` in front.
  - Without effect in other open functions: `insert` (`fn_80225FB4`) returning its iterator in `UpdateRegularActors` (1; `it = insert(...)` 34 to 37), `AddSimpleEffect` returning `int` in `SpawnParticle` (4).
- 2026-12-25: promoted. `.rodata` is 0x80267598-0x80267734 (412 bytes). Only 0.5 and 1e30 of `Update` were in the wrong order. Retail has 0.5 (half the angle of the rotor) before 1e30 (the mass test in the passenger loop), so the source
  now names `const float half = 0.5f;` before the loop, and the axis constructor of `quaternion` takes half the angle. The code does not change. `verify_unit.py` 40/40, `main.dol` identical.
- 2026-12-26: the file owns more of its data: .bss 0x80309DE4-0x80309E20. `verify_unit.py` -> 40/40 functions, `main.dol` identical.
- 2026-12-26 (join of `Actor.cpp`, step 1): on the shared classes of `CActor` (`actor.hpp`, `actor_components.hpp`), still 40/40. The functions are methods of `CActor`. The private header went from the whole class to
  the parts that other files own. Small functions that the three pieces of `Actor.cpp` share are in `actor_accessors.hpp`, the math in `actor_movement_math.hpp`.
  - Private accessors of the old classes can be free inline functions that take the actor; the code stays the same if their nesting stays the same. `actor.m_geometry ? MeshIn(*actor.m_geometry) : 0` and the direct
    `actor.m_geometry->m_mesh` give a different order of `cmpwi` and `li r0,0`.
  - Corrected: the names of the two tips of a platform were swapped (the tip around x uses the offset 228, the one around z the offset 172 with a minus); `IsMoving`, `Leave` and `Stop` of a path follower are `ResetSoon`, `Start` and `SetResetSoon`.

## Blockers

None. Older text:

- `Update__6CActorFf`: exact since 2026-12-25 (see Attempts). Older text: 34 instructions of real difference; `check.py` shows 213 because our frame is 16 bytes larger. What differs:
  - Frame 4536, retail 4520. A slot of 12 bytes too many: the temporary of the first `Angles()` in the platform block is at r1+4160, retail 4144.
    Everything after it moves. The slot is free with both `operator*` statements of the push block removed, or with the local `push` removed.
    Best idea: find what the unused local `push` is in the original (retail stores 0, then `m_vector296`, and never reads it).
  - Clear of the angles at instruction 478: retail stores y and z through r27 (the address), ours directly. Tried: return of a named vector, `SetAll`,
    `Set`, a ternary, an output parameter, a clear function (14 forms). A local in `Update` with `if`/`else` gives the right stores for the zeros, but the copy of `m_angles` then also goes through r27.
  - `m_specialties` in the tests of `m_turnTimes` and of the platform (instructions 493, 517, 620): retail loads it directly into r11, ours into r0
    and copies. Tried: a search over six spellings of the accessor at each of the 14 places (several hundred combinations, best 2 instructions less). Best idea: the
    copy at 493 (`mr r11,r9`, never used) shows that the first test differs in structure.
- `fn_800C13C0`: exact since the Fable pass of 2026-12-24.

## Sources

- `analysis-notes/sessions/2026-12-24-agent-guide.md` (method)
- 2026-12-26: joined into `Actor.cpp`. New notes are in `analysis-notes/units/actor/index.md`.
