---
unit: game/ambient_volume_manager
symbol: ambient_volume_manager
status: matched
score: 11/11
updated: 2026-12-24
levers: []
---

# ambient_volume_manager

## Summary

The ambient light volume. 0x800708D8-0x80070C98, owns `.rodata` 0x802607C0-0x802607D0. Built with `-mps-float`.

## Attempts

- 2026-12-24: split out of `scene_materials_navigation_suite`, because each original file has its own run of constants. `verify_unit.py --all` 11/11, main.dol SHA-1 OK. The constant 0.1 (0x80260830) comes after constants and strings of removed functions, so it is an `extern const float`.
- 2026-12-26: the file owns more of its data: .rodata 0x80260750-0x802608D8 (was 0x802607C0-0x802608D8). `verify_unit.py` -> 11/11 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method table of CAmbientVolumeManager; the table unit owns the bytes and symfix compares them with retail. The class was called CLightManager here; the name of the table corrects it. `verify_unit.py --all`: 11 of 11 functions exact.

## Sources

- [History of the suite](../scene_materials_navigation_suite/index.md)

The source file was `ambient_volume_manager.cpp` until 2026-12-26; it is `AmbientVolumeManager.cpp` now.
