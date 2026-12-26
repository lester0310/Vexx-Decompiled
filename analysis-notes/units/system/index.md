---
unit: game/ps2_system_install
symbol: ps2_system_install
status: matched
score: 7/7
updated: 2026-12-24
levers: []
---

# ps2_system_install

## Summary

Creates the managers of the GameCube, 0x80201EE8-0x802020CC. Owns .rodata 0x80288F54-0x80288FF0.

## Attempts

- 2026-12-24: 7/7, complete. Split from `enemies_world_combat_tail`. Evidence for a file of its own: the constants begin with the strings of `x_debug.hpp`, and the next file begins with the same strings. File name INFERRED. No function here reads the constants; the end of the code follows from the class of the next functions (`CDynamicMeshResource`).

## Blockers

- None.

- 2026-12-24: promoted. Checked by a relink of the existing objects (SHA-1 equal), not yet by a normal `ninja` image build. Next step: that build.

The source file was `ps2_system_install.cpp` until 2026-12-26; it is `System.cpp` now.
