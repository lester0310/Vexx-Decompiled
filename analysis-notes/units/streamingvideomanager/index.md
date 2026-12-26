# StreamingVideoManager

- **Source:** `src/game/StreamingVideoManager.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800842C8-0x8008459C; `.rodata` 0x802629C0-0x80262A0C
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`streaming_video_manager.hpp`); the method table (0x802AA408, 104 bytes, five pure virtual functions) comes from our source. All functions exact, no exception. `Update`, `Pause` and `Resume` are INFERRED names in the source; the symbols stay `fn_80084444`, `fn_80084508` and `fn_80084544`.
- 2026-12-26: the file owns more of its data: .data 0x802A4B48-0x802A4B50. `verify_unit.py` -> 12/12 functions, `main.dol` identical.
