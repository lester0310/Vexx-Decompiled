# Emit

- **Source:** `src/game/Emit.cpp`, with `emit.hpp` (`CEmit`), `emit_shape.hpp` (`CEmitDef`, `CEmitShapeData`), `particle_types.hpp` and `particle_matrix.hpp`. INFERRED: the file name, from the class.
- **Range:** 0x800870E8-0x8008E0C0, 48 functions; `.rodata` 0x802630D0-0x802633B8
- **Status:** Matching, 48/48

## Attempts

- 2026-12-25: joined from 8 units (`emit_spawn_update`, `emit_emit_step`, `emit_spawn_particle`, `emit_shape_*`) as real methods of `CEmit` on the shared `CParticle`. No exception. The method table is compared with retail.
  - The short functions come late as `inline` members with `#pragma implementation "emit.hpp"`. The order in the class and in the source gives retail's order, 48 of 48.
  - The destructor calls `ShapeData()` instead of expanding it, because the function stands after it in the class.
  - The static record of `EmitOne` (0x803081FC) stays explicit. As a `static` local the compiler writes its cleanup (0x8008DC94) before `EmitOne`; retail has it among the short functions.
    So `.bss` 0x803081FC-0x80308220 is read by label.
  - `Abs` with two `return`s against `x < 0 ? -x : x`: only the second is exact in the shapes (80 of 350 in `ShapeCircle`).
  - **Compiler crash without a message:** when `class CLevel` is defined behind `particle_types.hpp`, the object has no code and no error is printed. A view with another name works.
  - **Internal compiler error 42:** an `extern "C"` function with the mangled name of a constructor that is also declared (`__t8safe_ptr1Z6CActor`).
  - The slot of the method table behind `DePro_GetTypeOfParticle` is `Validate` (order of the PS2 build). `CSpawnParticle` holds a `CSpawnParticleVars` at 108.
- Older history of the last part: [`emit_shape_tri`](../emit_shape_tri/index.md).
