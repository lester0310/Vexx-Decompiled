---
unit: game/render_grids
symbol: fn_800EBD7C
status: matched
score: 6/6
updated: 2026-12-23
levers: [bounds-first-locals, owning-pointer-class]
---

# Square render grids (props) and the render optimizer's setup

PS2 names: CSquareRenderGrid (RenderProps, constructor, destructor), CSquareRenderGrids, CRenderOptimizer (destructor, Setup, AddProp).

- 2026-12-23: First version, written from the retail code and the PS2 shapes: 1/6. Final: 6/6 in verify_unit, `.rodata` byte-identical (0x108).
- 2026-12-23: What moved each function:
  - `position()` must return `Vector3(x, y, z)` through a constructor. Setting the members of a local and returning it copies the vector through integer registers.
  - `locate` takes the point by `const Vector3&`. With two floats, AddProp was 356 bytes against 360.
  - RenderProps: reading both grid bounds into locals first (`float lowX = x.low, lowZ = z.low;`) gives retail's load order, 128 -> 132 of 132. Row first, a local for the cell size, axis helpers and pointer parameters did not.
  - RenderProps: the references to the camera's position and direction are declared just before `span` (126 -> 128).
  - Destructor and Setup: the grids pointer is a small owning class with `reset`. That gives retail's `addi r26,r29,4` before the test and the deferred store.
  - Loop ends come from accessors that return `const&` (`it != grids.end()`), which gives the extra `mr r7,r0`.
  - Constructor: a separate loop variable for the cell size, and `++number` as its own statement after `push_back` (852 -> 840 bytes, exact).
  - Constructors and destructors with an `__asm__` label, and a member function defined outside its class with one, made the compiler fail (once with no message and no object). Use `tools/sym_fixups.json` for their names.
- INFERRED: field names `viewLimit` and `propGridRadius`, the meaning of `lbl_802A6320` (bytes used by the grids), the owning pointer class, and the functions behind the unused constants.
