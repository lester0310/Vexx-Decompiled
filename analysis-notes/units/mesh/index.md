# Mesh

- **Source:** `src/game/Mesh.cpp`, with `src/game/mesh.hpp` (`CMesh`) and `src/game/mesh_resource.hpp` (`CMeshResource`). INFERRED: the file name, from the class.
- **Range:** 0x800FADE0-0x800FBDA0, 66 functions; `.rodata` 0x8026AC24-0x8026AD14
- **Status:** Matching, 66/66

## Attempts

- 2026-12-25: joined from `mesh`, `mesh_animation_defaults` and `mesh_resource_time_events` on real classes. No exception.
  - All 47 virtual functions of `CMesh` are methods now. The class came from `actor_components.hpp`, which includes `mesh.hpp` now. Corrected there:
    `GetMorphSampleRate` returns an integer (30), and `fn_800FB8A0`, `fn_800FB8A8` and `fn_800FB8E4` return values.
  - The build compares both method tables with retail. The unit cannot own them: dtk reports a cyclic link order.
  - Forms that gave the last five functions: `PushBack(0)` for a material without a timer; the method table of the timer belongs to a base class;
    inline functions that clear a vector and set the unit rotation (five other forms of the rotation gave 4 or 5 of 9).
  - `ClearAnimations` is a plain inline function. As a member, GCC keeps a copy next to the method table (playbook), and retail has none.
  - Retail bug, kept: `GetAnimationDuration` reads through a null pointer for a wrong number. A port should check it.
- 2026-12-26: the file owns more of its data: .rodata 0x8026AC24-0x8026AD88 (was 0x8026AC24-0x8026AD14). `verify_unit.py` -> 66/66 functions, `main.dol` identical.
