---
unit: game/water_mesh_simulation
symbol: water_mesh_simulation
status: matched
score: 59/59
updated: 2026-12-22
levers: [by-reference-address, call-return-type, dead-initializer-pool-order, bound-reference, named-constant-pool-order]
---

# water_mesh_simulation

## Summary

Three source files in one unit, 0x8020D7F0-0x80213BB0, 59/59 functions exact. It holds the water
surface mesh (`CWaterMeshBase`, `CWaterMeshBaseResource`), the interest manager (`CInterestManager`)
and the camera that follows freely (`CFreeFollowCameraBehavior`). The unit owns `.rodata`
0x8028A518-0x8028A8F8 and `.bss` 0x8031F494-0x8031F4A4 (the static vector of `CreateWaterSurfaces`
and its guard). It is built with `-mps-float`.

Method names in the comments come from the PS2 build. They were checked against the code of each function.

## Attempts

- 2026-12-22: first 42 functions. `verify_unit.py` -> `22/59`; functions that use constants stay FAIL
  until the whole `.rodata` section is right. Commit `0bff0a5e`.
- 2026-12-22: all 59 functions written, `.rodata` byte-identical. `verify_unit.py` -> `55/59`. Commit `fbe6f940`.
- 2026-12-22: rebased on `911fbb4b` and checked again: 59/59, fresh link SHA-1 OK, all other matched units unchanged.
- 2026-12-22: the last four, by the levers below. `verify_unit.py` -> `59/59`. DOL SHA-1 OK after a
  fresh link, `asmcheck.py` 0, `lint_fakes.py` 0 blocking and 0 review, unit tests OK.

## What solved the hard functions

- `IsRealVertex` and `fn_8020D980` (were 93/100 and 124/135): the predicate takes the vertex **by
  reference** (`real.MoveTo(*(center + w))`). The address of an lvalue is expanded by `force_operand`,
  which builds `2w` and the sum in one pseudo, so cse cannot fold it into the load. Ruled out:
  `center + w`, `&center[w]`, `w + center`, `+=`, a shared local pointer, a row helper by value.
  An integer cast also matched, but it is a fake.
- `fn_8020EB00` (was 118/120): `safe_ptr::link` returns the pointer object. The PS2 build calls it as
  `operator=`. When it was declared `void`, `li r4,0` and `mr r3,r30` changed places.
- `fn_8020F628` (was 65/72): name the range before the excess, then divide.
- `fn_802126EC`: `float speed = 0.0f;` at the declaration. The store is dead, but it puts 0 in the
  constant pool before 8.7266 and fixes the schedule.
- `fn_802111F4`: `const float push = 0.1f;` before the speed test gives the pool order; `total` and
  `place` are bound references; `CCollisionSubspace` has no constructor (its fields are set on the local).
- `fn_80212A38`: `const float near = 4.0f;` before the call; the two extents start with the desired value.

## Intentional quirks

- `fn_802111F4` copies the position to `before` and never reads it. The retail code has the copy.
- `fn_802111F4` and `fn_8020FB00` format a text and drop it, and `fn_80212A38` drops the result of
  `fn_8013A098`. The PS2 build passes the text of `fn_802111F4` to `DisplaySW__5CGame`, so the
  output calls were probably removed for GameCube.
- `fn_80213590` builds the end point and two colours in its debug branch and never uses them. The retail code has these stores. They are plain
  locals. A first version passed them to empty `DrawLine`/`DrawPoint` functions; that stand-in was not needed and was removed on 2026-12-22.
  Tested: colour as a local, as a temporary, or as a copy, and all arguments bound to locals: exact. No values at all: 380 of 392 instructions.
  Every vector copied: 412.
- Constants that no code reads (0x8028A6C0, 0x8028A760, 0x8028A85C, 0x8028A8F4 and the `x_debug.hpp` strings)
  are named `extern const`, in retail order.

## Blockers

- None. `tools/sym_fixups.json` names the two `.bss` symbols by compiler number (`down.N`,
  `_.tmp_0.N`). N changes when declarations are added before `CreateWaterSurfaces`; read the new
  numbers with `objdump -t` and update the entry.

## Sources

- Retail disassembly and the PS2 build (`tools/names/ps2_disasm.py`). No code comes from `tools/ref/`.
- 2026-12-26: `water_mesh_simulation` was split into its original files: `WaterMeshBaseResource`, `InterestManager` and `FreeFollowCameraBehavior`. Each function's constants lie behind the string block of its own file, which gives the borders. All functions stay exact.
- 2026-12-26: `CWaterMeshBase` and `CWaterMeshBaseResource` are real classes (`water_mesh.hpp`, on the shared `CMesh`), 23/23, own method tables (0x802D2D90, 0x802D2F48).
