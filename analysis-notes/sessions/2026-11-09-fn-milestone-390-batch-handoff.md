# Milestone 390 Promotion Evidence & Handoff (2026-11-09)

## Executive Summary
This batch successfully verified and promoted **10 routines** from `NonMatching` to `Matching` in `configure.py`, increasing total matched routines from **380 / 1,936** to **390 / 1,936** (+10 units, +356 bytes).

All 10 units were reconstructed in pure ISO C++98 without inline assembly, matched 100% byte-for-byte and relocation-for-relocation against retail GameCube `GJXP51`, and verified with `sha1sum -c config/GJXP51/build.sha1` (`build/GJXP51/main.dol: OK`).

---

## Matched Functions Breakdown

| Function | File | Size | Match % | Description |
|---|---|---|---|---|
| `fn_8015c384` | `game/fn_8015c384.cpp` | 40 B | 100% | Conditional global clear of `lbl_8031D070` when `arg1 == 0xFFFF && arg0 != 0` |
| `fn_8015c4d8` | `game/fn_8015c4d8.cpp` | 28 B | 100% | State/mode initializer clearing `+0x84`, loading float `lbl_802753B4` to `+0x7C`, and clearing `+0x80` |
| `fn_8015c54c` | `game/fn_8015c54c.cpp` | 44 B | 100% | Callback forwarder passing `(1, 0xFFFF)` to `fn_8015C384` |
| `fn_8015cd9c` | `game/fn_8015cd9c.cpp` | 40 B | 100% | Conditional global clear of `lbl_8031D078` when `selector == 0xFFFF && active != 0` |
| `fn_8015cee4` | `game/fn_8015cee4.cpp` | 40 B | 100% | Component accessor calling `fn_8015676C(_g_JinxedGame)` |
| `fn_8015cfdc` | `game/fn_8015cfdc.cpp` | 40 B | 100% | Component accessor calling `fn_8015678C(_g_JinxedGame)` |
| `fn_8015d49c` | `game/fn_8015d49c.cpp` | 40 B | 100% | Conditional global clear of `lbl_8031D080` when `selector == 0xFFFF && active != 0` |
| `fn_8015f238` | `game/fn_8015f238.cpp` | 28 B | 100% | Vector reset writing `lbl_80275A7C` to `+0x2DC`, `+0x2E0`, `+0x2D8` |
| `fn_8015fc90` | `game/fn_8015fc90.cpp` | 44 B | 100% | Callback forwarder passing `(1, 0xFFFF)` to `fn_8015F858` |
| `fn_80167504` | `game/fn_80167504.cpp` | 12 B | 100% | Two-field setter storing value to `+0x5C` then `+0x3C` via volatile writes |

---

## Verification Results
- `ninja -j 1`: Clean build
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: `73/73`
- `python3 tools/asmcheck.py <all new units>`: 0 asm instructions
- Total Matching: **390 / 1,936** (20.14%)
