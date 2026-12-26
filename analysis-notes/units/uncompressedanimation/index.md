# UncompressedAnimation

- **Source:** `src/game/UncompressedAnimation.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x800FD594-0x800FDF70, 11 functions; `.rodata` 0x8026B174-0x8026B1BC
- **Status:** Matching, 11/11

## Attempts

- 2026-12-25: joined from `animation_cache_lookup` and `uncompressed_animation_cache`. No exception.
  - No function has constants. Between `TimeEvents` and `ActorDrawInfo` are three unused blocks of header strings for three files: this one, `CActorAssociates` and `ActorChannelConnections`.
- 2026-12-26: the file owns more of its data: .data 0x802A6348-0x802A6350. `verify_unit.py` -> 11/11 functions, `main.dol` identical.
