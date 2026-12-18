# Milestone 370 Promotion Evidence & Handoff (2026-11-09)

## Executive Summary
This batch successfully verified and promoted **4 routines** from `NonMatching` to `Matching` in `configure.py`, increasing total matched routines from **366 / 1,936** to **370 / 1,936** (+4 units, +220 bytes).

All 4 units were reconstructed in pure ISO C++98, matched 100% byte-for-byte and relocation-for-relocation against retail GameCube `GJXP51`, and verified with `sha1sum -c config/GJXP51/build.sha1` (`build/GJXP51/main.dol: OK`).

---

## Matched Functions Breakdown

| Function | File | Size | Match % | Description |
|---|---|---|---|---|
| `fn_8015ee2c` | `game/fn_8015ee2c.cpp` | 40 B | 100% | Float threshold check (`value < lbl_8027589C`) and clamp assignment |
| `fn_8019cc80` | `game/fn_8019cc80.cpp` | 60 B | 100% | Passenger embark check with operand order alignment (`passenger == actor->passenger`) |
| `fn_80197078` | `game/fn_80197078.cpp` | 48 B | 100% | Absolute-value float threshold predicate extracting `cr7_lt` (`extrwi r3, r3, 1, 28`) |
| `fn_80195d54` | `game/fn_80195d54.cpp` | 72 B | 100% | Dual-float assignment and safe-ptr linkage |

---

## Verification Results
- `ninja -j 1`: Clean build
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: `73/73`
- `python3 tools/asmcheck.py --all`: 33 legacy asm instructions remaining (0 in new units)
- Total Matching: **370 / 1,936** (19.11%)
