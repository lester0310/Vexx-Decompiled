# Milestone 380 Promotion Evidence & Handoff (2026-11-09)

## Executive Summary
This batch successfully verified and promoted **10 routines** from `NonMatching` to `Matching` in `configure.py`, increasing total matched routines from **370 / 1,936** to **380 / 1,936** (+10 units, +572 bytes).

All 10 units were reconstructed in pure ISO C++98, matched 100% byte-for-byte and relocation-for-relocation against retail GameCube `GJXP51`, and verified with `sha1sum -c config/GJXP51/build.sha1` (`build/GJXP51/main.dol: OK`).

---

## Matched Functions Breakdown

| Function | File | Size | Match % | Description |
|---|---|---|---|---|
| `fn_80195150` | `game/fn_80195150.cpp` | 136 B | 100% | 2D/3D speed magnitude formula (`sum_xy = x*x + y*y; speed = sqrt(z*z + sum_xy)`) |
| `fn_80193748` | `game/fn_80193748.cpp` | 144 B | 100% | Resource loader & float parameter updater with register pinning |
| `fn_801b4b18` | `game/fn_801b4b18.cpp` | 32 B | 100% | Integer enum predicate with default `res = 0` control flow |
| `fn_8019cda0` | `game/fn_8019cda0.cpp` | 44 B | 100% | Reset wrapper passing `0xFFFF` to `fn_8019C774` |
| `fn_8019ee44` | `game/fn_8019ee44.cpp` | 60 B | 100% | Null-checked pointer dereference and value range mapper (`0x39..0x3B` -> 1, `0x3D` -> 2) |
| `fn_801a043c` | `game/fn_801a043c.cpp` | 48 B | 100% | Indexed safe pointer access calling `__opP6CActor__Ct8safe_ptr1Z6CActor` |
| `fn_801a049c` | `game/fn_801a049c.cpp` | 40 B | 100% | Factory routine returning `fn_801F0E60(__nw__FUi(0x2E8))` |
| `fn_801a32c8` | `game/fn_801a32c8.cpp` | 24 B | 100% | 1-based array clear (`arr[index - 1] = 0`) via Foo struct |
| `fn_801a32e0` | `game/fn_801a32e0.cpp` | 24 B | 100% | 1-based array set (`arr[index - 1] = 1`) via Foo struct |
| `fn_801a32f8` | `game/fn_801a32f8.cpp` | 20 B | 100% | 1-based array getter (`return arr[index - 1]`) via Foo struct |

---

## Verification Results
- `ninja -j 1`: Clean build
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: `73/73`
- `python3 tools/asmcheck.py <all new units>`: 0 asm instructions
- Total Matching: **380 / 1,936** (19.63%)
