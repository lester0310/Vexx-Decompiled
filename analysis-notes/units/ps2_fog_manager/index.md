---
unit: game/ps2_fog_manager
symbol: ps2_fog_manager
status: near-match (code and .rodata exact, vtable blocks the link)
score: 10/10
updated: 2026-12-24
levers: []
---

# ps2_fog_manager

## Summary

The fog manager, 0x80204170-0x802046AC. Owns .rodata 0x802891E0-0x80289250.

## Attempts

- 2026-12-24: 10/10, code and .rodata exact. Split from `enemies_world_combat_tail`. Evidence for a file of its own: the constants begin with the strings of `x_debug.hpp`, and the next file begins with the same strings. File name INFERRED.

## Blockers

- None.

- 2026-12-24: NOT promoted. With our object the image differs: undefined `unused10__11CFogManager`, pulled in by our copy of the vtable (`.gnu.linkonce.d._vt.14CPS2FogManager`, 96 bytes). Next step: make the unit own its vtable data range, or declare the class so that this file does not write the vtable, then promote.
