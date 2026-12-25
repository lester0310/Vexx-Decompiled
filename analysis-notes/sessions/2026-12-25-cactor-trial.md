# Step 5a, trial: one shared `CActor` (2026-12-25)

Approved by the owner on 2026-12-25 as a trial with this one class. Result: **20 files converted, 20 exact, 171 functions, none lost.** The rest of 5a needs a new go-ahead.

## Before

| What | Count |
|---|---|
| Source files that mention `CActor` | 951 |
| Units with a class or structure of their own for an actor (several names) | 237 |
| Definitions named `CActor` or `Actor` | 139, of these 21 in headers |
| Files that define functions of `CActor` | 46, with 325 functions |
| `__asm__` names with `CActor` in them | 251 of 1,706 |

Raw offsets cannot be counted exactly with a text search. My first count (111 for all actors) missed forms such as `(char*)self + 0x1E4`; `link_event_parameters` alone has about 120 of all kinds.

## What there is now

- `src/game/actor.hpp`: the class, with its 97 virtual functions in the order of the retail method table, 166 other functions, and all fields. The compiler checks the size and twelve offsets.
- `src/game/actor_components.hpp`: the parts of an actor (`CActorMode`, `CActorTimers`, `CActorSpecialties`, `CBasicPhysics`, ...), `CCollision` and the start of `CMesh` and `CGeometry`. `src/game/actor_math.hpp`: `vector3`, `radian3`, `quaternion`, `matrix4`, `CSchizoRotation`.
- `tools/names/pair_methods.py UNIT...`: compiles a unit and pairs each C++ name with its retail symbol in `tools/sym_fixups.json`. Run it after each change of the names that a converted unit uses.
- Fields without evidence are called `unknownN` (N is the byte offset): 14 in `CActor`. Functions without a name keep their address (`fn_800D2B60`).

## How the fields were proved

The compiler writes the exact layout of every structure with `-gstabs -S`. This gave 238 earlier versions of the class to compare, offset by offset, without reading by eye. The other sources: the functions of the class, the
constructor names of the parts, and the property table of `ParseProperty` (`QRot`, `Scale`, `Id`, `Name`, `RelRot`, `a_ndd`, `a_mdd`, `au_d`).

Matching then corrected the header. A wrong field gives other code, so these errors of mine or of the earlier versions were found:

- **`CActor` has 616 bytes, not 612.** `Make` allocates 616, and its matrices need an alignment of 8. A class that adds fields starts at 616. Of the earlier versions, 150 had 612.
- "Can be picked up" is a kind (offset 52), not a setting (offset 64).
- `SetActive` sets the hide time, not the general timer. `DetermineCollisionStatus` is not static. `CCollisionGeometry` has 24 bytes. The skeleton is in the mesh at 92.

## The files

| Files | Functions | Largest | Compile rounds until exact |
|---|---|---|---|
| `actor_transforms`, `_modes`, `_channels`, `_carriers`, `_lifecycle`, `_health_events` | 59 | 284 bytes | 1 |
| `actor_component_access`, `_interactions`, `_collision_placement`, `_draw_dist` | 47 | 200 | 1 to 3 |
| `actor_world_motion`, `_activation_collision`, `_geometry_resources`, `_children`, `_update_callbacks` | 54 | 252 | 2 |
| `actor_set_alpha` | 1 | 132 | 2; keeps its unused `short pad`, which the file had before |
| `fn_80164168` (player attack), `fn_801766c0` (player hits an actor), `fn_80165884` (bounce) | 3 | 4,372 | 2 to 4 |
| `water_actor`: a derived class with a real constructor, destructor and overrides | 7 | 416 | 2 |

No file had to go back. The files with large functions used actors through their own small structures; the ones that share a large header of their own were not tried:
`actor_collision_response`, `actor_hierarchy_behavior_suite`, `actor_grid_and_links`, `region`, `portal`, `machine_connection`. They are the real test for the next round.

## Source forms that keep the match

In the playbook (first rows): own `static inline` tests where retail has another form, `IsNull()` against `Get()`, the method table of a derived class, and the silent stop of the assembler.
Also: a method that is called on `*this` through a function table becomes a normal virtual call without any change (`HandleCause(16, 0, 0)`), and `if (!part) part.Set(new T)` gives the code of the hand-written allocation.

## Found on the way

`ngccc` reports success when the assembler stops without a message, and the old object stayed in the build. A check then passed with old code. `tools/wibo` now removes the object first and stops when there is no new one.

## Open points

- `rename.py` changes identifiers, not C++ methods. Before step 7 gives a name to a function such as `fn_800D2B60` in a converted file, it must learn to rename the method and to run `pair_methods.py`.
- Slot 1 of the method table (`fn_800D221C`) stays a plain function until step 5b places the method tables.
- The header follows the style of most files (`m_position`). The few member names that the PS2 build kept are written `m_ZeroVector`, `m_TotalCount`; the original members were probably written that way.

## Estimate

- **Rest of `CActor`: 218 units** still see an actor through another version. 135 define it in the file itself, like the 20 of the trial. The other 83 take it from about 25 shared headers (`shared_inlines.hpp` 16 units, `actor_internal.hpp` 13, `actor_parts.hpp` 13, `countdown_display.hpp` 9): all files of such a header must change together.
- **The other shared classes**, by the number of units that hold a structure with that name: `vector3` 277, `quaternion` 115, `matrix4` 111, the creature structures about 105, `CLevel` 98, `CPlayerObject` 76, camera about 75, `CCollision` 65, physics 62. Many are in the same files as `CActor`, so the work overlaps.
- Suggested order: `CPlayerObject` together with the player files that use `CActor` (about 76 units, nearly all with one function), then creatures (one header, about 105 units), then the units with large headers, then camera and level.
