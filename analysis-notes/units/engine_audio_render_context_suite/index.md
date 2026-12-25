---
unit: engine_audio_render_context_suite
status: near-match
updated: 2026-12-24
---

# engine_audio_render_context_suite

0x80246370-0x8024F6EC.

## Attempts

- 2026-12-24: 22 to about 230 of 294 (instructions compared one by one). Most of the unit is separate copies of the members of `x_std::vector` and `x_std::list`
  for elements of different sizes, and accessors of drawing objects. `src/game/x_vector.hpp` gives the vector members directly. Element types and the
  objects behind the accessors are only known by size, offset and kind. Open: `fn_8024CB50` (registers), the copies with reallocation, and the longer functions.
- 2026-12-24: 245 to 271 of 294. The empty bodies of the vector functions were twins of functions that already match in other units: `reserve`, `insert` and `erase` of `x_vector.hpp`.
  Other finds: `CopiedItem12` (a copy constructor makes the copies of 12-byte items go field by field), `eraseLink` for the list copies that keep the position in one variable.
  Still open and close: `fn_80248020` (28 differ), `fn_8024CB50` and `fn_8024E92C` (11, register order in `erase` of 12-byte items). The rest has no body yet.

- 2026-12-24: 286 of 294 exact (271 before). New: collision octree nodes, actor chain (`fn_80248AE8`, `fn_80248C18`), containers, bitmap setup, `Load3DParmsFromBuffer`, `fn_8024EE1C`.
  Open: `fn_80249334` (744), `fn_80249F18` (363) and `fn_8024A4C4` (526): start, update and drawing of one simple particle, called by `emit_simple.cpp`, no body yet; best done by whoever
  works on `load_particle`. `fn_80247F00` (3, place of `mr r3,r4`), `fn_80248020` (28), `fn_8024CB50` and `fn_8024E92C` (11, registers), `fn_8024F5F8` (11, a copy of the empty member at 8).
- 2026-12-24: `fn_80249334`, `fn_80249F18` and `fn_8024A4C4` are exact in `src/game/simple_particle.cpp`, with `KillSimpleParticle`. This unit keeps its empty bodies until 0x80249334-0x8024ACFC is split off. They need `-mps-float`. See [simple_particle](../simple_particle/index.md).
- 2026-12-24: 88 of 88 exact (86 before). `fn_80247F00` and `fn_80248020` (`reserve` and `insert` of `vector<char>`) are written out: the new size has its own variable, and the
  backward copies and the copy of the rest are small inline functions that take the target first. Other orders of the same sums left 2 to 28 instructions different.
- 2026-12-24: **complete**, `verify_unit.py --all` 88/88, main.dol SHA-1 OK. The one constant (0x8026E140) belongs to an earlier file: `extern const float`. `fn_80248AC8` calls `Remove` and `fn_80248BD8` calls `fn_8012F5F0`, not `Find`: `check.py` does not compare call targets.
