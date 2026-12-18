# `HandleExitFromRegion` Exact Linked-Byte Match

- **Target:** Vexx GameCube PAL GJXP51, `CPlayerObject::HandleExitFromRegion(CRegion&)`
- **Address and size:** `0x80168A24`, 248 bytes (62 PowerPC instruction words)
- **Source:** `src/game/player_region_exit.cpp`
- **Production object:** `build/GJXP51/src/game/player_region_exit.o`
- **Status:** `Matching`

## Result

The source-built function matches retail exactly. An isolated ProDG/`ngcld`
link placed the production object at the target address and produced a DOL
whose 248-byte function range matched all 62 retail words. The retail DOL
address `0x80168A24` maps to file offset `0x165A24`. The isolated candidate DOL
was also byte-for-byte identical to the retail DOL: both were 2,954,752 bytes,
had SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`, and had zero differing
bytes. The candidate ELF had no unresolved symbols.

The isolated link used the normal full-project link inputs from `build.ninja`,
replacing only `build/GJXP51/obj/game/player_region_exit.o` with
`build/GJXP51/src/game/player_region_exit.o`. It used the production ProDG
object and the project's `ngcld.exe` linker; the resulting candidate was
converted with `build/tools/dtk elf2dol` before comparison. The normal project
build after promotion also retained the retail DOL hash.

The source now follows the target's null-region default, null-velocity reset
path, unguarded post-`AddPhysics` component stores, and store schedule. It binds
`AddPhysics__6CActorFv` and `lbl_80279EF4` to their actual C ABI symbols. No
inline assembly was added.

## Verification

- `ninja build/GJXP51/src/game/player_region_exit.o` — passed with ProDG.
- Isolated `ngcld` link and DOL comparison — 62/62 words equal; zero DOL byte
  differences; zero unresolved ELF symbols.
- `ninja build/GJXP51/main.dol` — passed.
- `sha1sum -c config/GJXP51/build.sha1` — `build/GJXP51/main.dol: OK`.
- `python3 tools/asmcheck.py game/player_region_exit` — zero assembly
  instructions.
- `g++ -std=c++17 -fsyntax-only -Isrc src/game/player_region_exit.cpp` —
  passed.
- `ninja build/GJXP51/report.json` and `python3 tools/generate_dashboard.py`
  — passed; the dashboard now reports 88/1,936 game units matched, 61,388
  matched game-code bytes, and 709 matched functions. This adds the verified
  248-byte, one-function unit; other in-progress units remain unchanged.

Native sanitizer suites were not rerun; no native test specifically covers
this target routine.
