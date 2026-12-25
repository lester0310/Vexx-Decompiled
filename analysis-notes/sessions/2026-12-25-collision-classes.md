# Shared collision classes (2026-12-25)

First group of the second round of step 5a (camera, level and collision classes). Approved by the project owner.

## What is shared now

| Header | Class | Before |
|---|---|---|
| `collision_record.hpp` | `CCollision` (104 bytes) with `CFace`, and `Intersection::CContact` | 23 declarations in 19 forms |
| `collision_part.hpp` | `CCollisionPart` (56 bytes) with `CPartInfo` and its 9 virtual functions | 12 forms; `shared_inlines.hpp` still has one of its own |
| `collision_part_kinds.hpp` | the sphere, box, cylinder and octree parts | 2 to 3 forms each |
| `collision_geometry_class.hpp` | `CCollisionGeometry` | its two own files share it; five others still have a short form |
| `x_string_field.hpp` | `x_std::string` for files that only read one | |

About 420 files compile against these headers. `actor_components.hpp` alone reaches 387.

## What the fields mean (found by laying the forms side by side)

- `CCollision` 84 is the material types. The wall climber called it "part".
- `CCollision::CFace` 25 is the flags and 26 the number of the material, from 1.
- `CCollisionPart` 28 is the bone and 30 the hot point: its only use is `GetCollisionHotPoint`. 36 is the material types, 48 active, 49 solid.

## Files that are ordinary C++ now

`collision_part_ctor`, `collision_part_test`, `collision_part_info_new`, `cylinder_collision_part`, `box_collision_part`. The method table of `CCollisionPart` comes from the class and is compared with retail
(owned is not possible: link order). The tables of the four kinds are not made yet: the compiler would also emit their destructors there, but retail has those with the inline copies at 0x802479C4.

## Names

Six functions got their PS2 name from the slot of the method table: 0x801230C8, 0x801310D0, 0x801312A4, 0x80131448, 0x801314F4, 0x8013156C.
Not renamed, because the PS2 build has no such function: `SetRadius(float)` of the part and of the cylinder (0x80122640, 0x801229DC) and three destructors (0x802479C4, 0x80247A08, 0x8024B7D4).

## Levers

- A function that is **defined** with an `__asm__` name gets the label `.L_f*name_s`, which the assembler refuses without a message ("reported success but wrote no object"). Use pairs in `sym_fixups.json` for
  classes whose functions are in the source.
- A read through an accessor (`hit.MaterialTypes()`) uses the address of the object as its base; a direct read of the field uses the stack pointer. `TestThisPosition` needs the accessor.
- `CContact::m_touchPoint = p` in an inline function with a `const vector3&` argument is not the same as the direct assignment: `FindCollision` of the box is 240/287 without it, exact with it.
- `int` for a result that the function returns as `bool` costs 12 bytes.
- `vector3& origin = center; origin.Set(...)` keeps the address in a register (`Render` of the cylinder).

## Open functions

The four of `actor_hierarchy_behavior_suite` that use `CCollision` (`Move`, `Scale`, `MoveWithStepping`, `MoveWithoutStepping`) compile against the shared record. Their scores did not change.
