# Shared camera classes (2026-12-25)

Third and last group of the second round of step 5a, after [collision](2026-12-25-collision-classes.md) and [level](2026-12-25-level-class.md). Approved by the project owner.

## Result

`camera.hpp` has the whole family on top of the shared `CActor` of `actor.hpp`, with all virtual functions in the order of the method tables:
`CCamera` → `CBlendedCamera` → `CThirdPersonCamera` → `CJinxedCamera`, and `CCameraBehavior`. `camera_math.hpp` has the small vector functions that these files share.

These eight files are ordinary C++ classes now, with constructors, destructors and methods, and every function is exact:

| File | Functions | Method table |
|---|---:|---|
| `camera` | 14 | not made (header with `#pragma interface`) |
| `blended_camera` | 36 | not made |
| `third_person_camera` | 22 | not made |
| `camera_behavior` | 29 | not made |
| `camera_behavior_circle` | 17 | made by the compiler, compared with retail: all slots equal |
| `camera_behavior_path` | 13 | the same |
| `camera_behavior_point_attract` | 9 | the same |
| `camera_behavior_vector` | 10 | the same |

The four tables cannot be owned: their files come before other files with `.data` (cyclic link order). `player.hpp` (330 files) and `portal` use the shared classes too.
The classes in `camera.hpp` do not make their tables, because the derived files expand the inline destructor of `CCameraBehavior`, which has to stand in the header.

## Names

- 39 functions from the slots of the method tables. All slots of the 11 camera classes that had a name agree with the PS2 tables; the GameCube has one slot more, 45 (`LoadGeometry`).
  Four of them belong to `CActor`: `dynamic_cast_info` (slot 1), `HandleSpawnedParticle` (42), `ShouldPlaySound` (82) and `CameraTrackingPosition` (92).
- 12 more by reading and `verify_names.py`, for example `GetNextPosition`, `ToggleLockedState` and `SetIgnoreInfluencers` of the blended camera.
- 10 type records `m_dynamic_cast_info` of these classes.

## Not done

- `water_mesh_simulation` and `camera_behavior_follow` (the free follow camera) have their own `CActor` with many more fields. They keep their forms of the camera classes.
- The 45 files of `JinxedCamera.cpp` and the 18 of `MiniGameCameraBehavior.cpp` mostly work with raw offsets on `void*`. They are the next candidates, best together with step 6, which joins them.
- `hud_ui_overlay_suite`, `jinxed_level`, `level_tail_types`, `swoosh_particles_types` and `scene_particles_link_events_suite` keep a short form of a camera, because they have their own `CActor`.

## Levers

- A class that makes its own method table also emits a copy of every inline method in it. Write such helpers as `static inline` functions.
- `inline const vector3& Position(const CActor* actor)` is not the same as the field: `offset -= Position(this)` loads and stores in turn, `offset -= m_position` loads first. Four functions of the circle behavior need it.
- `v /= 4.0f` through an inline function with a `float` parameter keeps 4.0 as a constant and divides at run time. `v *= 1.0f / 4.0f` folds it, and that moves the whole `.rodata`.
- An `__asm__` name on a destructor works only when it begins with `_._`. For others use a pair.
- A derived class whose destructor stores the table of its base has nothing special: the base has an inline destructor.

## Open functions

`Render__7CPortalFR7CCamera` (99.9%) uses the shared camera now. Its score did not change.
