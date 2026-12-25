---
unit: game/actor_collision_response
symbol: CActor (42 functions, 0x800BA00C-0x800C23E4)
status: near-match
score: 38/40
updated: 2026-12-24
levers: [mps-float, constant-from-inline-function, inline-clear, cross-jump]
---

# actor_collision_response

## Summary

The core of `CActor`: construction, setup, the update of one frame, movement and the response to collisions. 40 of 42 functions are exact.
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

## Blockers

- `Update__6CActorFf` (1599 instructions): 34 instructions of real difference; `check.py` shows 213 because our frame is 16 bytes larger. What differs:
  - Frame 4536, retail 4520. A slot of 12 bytes too many: the temporary of the first `Angles()` in the platform block is at r1+4160, retail 4144.
    Everything after it moves. The slot is free with both `operator*` statements of the push block removed, or with the local `push` removed.
    Best idea: find what the unused local `push` is in the original (retail stores 0, then `m_vector296`, and never reads it).
  - Clear of the angles at instruction 478: retail stores y and z through r27 (the address), ours directly. Tried: return of a named vector, `SetAll`,
    `Set`, a ternary, an output parameter, a clear function (14 forms). A local in `Update` with `if`/`else` gives the right stores for the zeros, but the copy of `m_angles` then also goes through r27.
  - `m_specialties` in the tests of `m_turnTimes` and of the platform (instructions 493, 517, 620): retail loads it directly into r11, ours into r0
    and copies. Tried: a search over six spellings of the accessor at each of the 14 places (several hundred combinations, best 2 instructions less). Best idea: the
    copy at 493 (`mr r11,r9`, never used) shows that the first test differs in structure.
- `fn_800C13C0` (458 instructions): 3 instructions. Retail loads the friction of the material into f0, compares it and copies it to f1; ours loads
  f1 directly. Tried: about 40 spellings of the choice (ternary, `if`/`else`, early return in an inline function, a named local, the product in both arms). Best idea: the value
  is used by something else after the choice, so that it needs its own register.
- Promotion: the unit must own its constants (`.rodata`, about 0x8026756C to 0x80267738) in `splits.txt`.

## Sources

- `analysis-notes/sessions/2026-12-24-agent-guide.md` (method)
