# Milestone 366 Promotion Evidence & Handoff (2026-11-09)

## Executive Summary
This batch successfully verified and promoted **15 routines** from `NonMatching` to `Matching` in `configure.py`, advancing total matched routines from **351 / 1,936** to **366 / 1,936** (+15 units, +1,108 bytes).

All 15 units were reconstructed in pure ISO C++98 (zero inline assembly), matched 100% byte-for-byte and relocation-for-relocation against retail GameCube `GJXP51`, and verified with `sha1sum -c config/GJXP51/build.sha1` (`build/GJXP51/main.dol: OK`).

---

## Matched Functions Breakdown

| Function | File | Size | Match % | Description |
|---|---|---|---|---|
| `fn_8019bc60` | `game/fn_8019bc60.cpp` | 132 B | 100% | Actor allocation, safe-ptr linking, level spawn & public setting bitmask (`0x40000`) |
| `fn_8019b77c` | `game/fn_8019b77c.cpp` | 88 B | 100% | Actor subobject reset sequence and conditional branch |
| `fn_8019b91c` | `game/fn_8019b91c.cpp` | 52 B | 100% | Actor state flag validator and conditional dispatch |
| `fn_8019ca94` | `game/fn_8019ca94.cpp` | 76 B | 100% | `CActor` sub-entity constructor with secondary vtable binding at offset `0x260` |
| `fn_8019cae0` | `game/fn_8019cae0.cpp` | 48 B | 100% | `CActor` sub-entity destructor with secondary vtable unbinding at offset `0x260` |
| `fn_8019ccbc` | `game/fn_8019ccbc.cpp` | 60 B | 100% | `CActor` sub-entity constructor with secondary vtable binding at offset `0x260` |
| `fn_8019ccf8` | `game/fn_8019ccf8.cpp` | 48 B | 100% | `CActor` sub-entity destructor with secondary vtable unbinding at offset `0x260` |
| `fn_80195e70` | `game/fn_80195e70.cpp` | 72 B | 100% | Entity target lock & conditional branch sequence |
| `fn_80195b60` | `game/fn_80195b60.cpp` | 76 B | 100% | Actor physics component initialization and parameter copy |
| `fn_801968d4` | `game/fn_801968d4.cpp` | 116 B | 100% | Multi-branch actor state transition evaluator |
| `fn_801b5760` | `game/fn_801b5760.cpp` | 28 B | 100% | Enum field equality predicate with conditional branch |
| `fn_801935f4` | `game/fn_801935f4.cpp` | 48 B | 100% | Array bounds check and conditional notification |
| `fn_80195428` | `game/fn_80195428.cpp` | 112 B | 100% | State machine mode update with dual-branch loop exits |
| `fn_80197860` | `game/fn_80197860.cpp` | 28 B | 100% | Pointer null-check and conditional branch |
| `fn_8019be10` | `game/fn_8019be10.cpp` | 168 B | 100% | Actor spawn, public setting (`0x40000`), and squared 2D distance calculation (`dz*dz + dx*dx`) |

---

## Verification Results
- `ninja -j 1`: Clean build
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: `73/73`
- `python3 tools/asmcheck.py --all`: 33 legacy asm instructions remaining (0 in new units)
- Total Matching: **366 / 1,936** (18.90%)
