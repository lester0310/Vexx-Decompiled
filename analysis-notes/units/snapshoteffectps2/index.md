# SnapshotEffectPS2

- **Source:** `src/game/SnapshotEffectPS2.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x801F43F8-0x801F47A8, 11 functions; `.rodata` 0x80287FB8-0x8028805C
- **Status:** Matching, 11/11

## Attempts

- 2026-12-25: joined from `snapshot_filter` and `snapshot_effect_base`. No exception.
  - The second piece uses the types of `minigame_effects.hpp` now, instead of generated ones.
- 2026-12-26: on the real class `CSnapshotEffectPS2`, from the base classes in `fullscreen_effect_classes.hpp`. 11/11, `.rodata` identical, and the file makes its method table.
