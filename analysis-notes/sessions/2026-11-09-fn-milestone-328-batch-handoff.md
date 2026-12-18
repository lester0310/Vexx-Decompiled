# Milestone 328 Promotion Evidence & Handoff (2026-11-09)

## Executive Summary
This batch successfully verified and promoted **25 routines** from `NonMatching` to `Matching` in `configure.py`, increasing total matched routines from **303 / 1,936** to **328 / 1,936** (+25 units, +1,112 bytes).

All 25 units compiled with pure ISO C++98, matched 100% byte-for-byte and relocation-for-relocation against retail GameCube `GJXP51`, and verified with `sha1sum -c config/GJXP51/build.sha1` (`build/GJXP51/main.dol: OK`).

---

## Matched Functions Breakdown

| Function | File | Size | Match % | Description |
|---|---|---|---|---|
| `fn_80164058` | `game/fn_80164058.cpp` | 28 B | 100% | Struct array indexed member lookup (`struct Data { uint a; uint b; }; return tbl[idx].b;`) |
| `fn_8019319C` | `game/fn_8019319c.cpp` | 72 B | 100% | Object allocation & factory forwarder (`operator new(0x3890)`) |
| `fn_80193270` | `game/fn_80193270.cpp` | 52 B | 100% | Dual lifecycle cleanup dispatch |
| `fn_801936B4` | `game/fn_801936b4.cpp` | 64 B | 100% | Subobject initialization and parent pointer assignment |
| `fn_801937D8` | `game/fn_801937d8.cpp` | 44 B | 100% | Subobject reset dispatcher |
| `fn_8019381C` | `game/fn_8019381c.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_8019384C` | `game/fn_8019384c.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_8019387C` | `game/fn_8019387c.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_801938AC` | `game/fn_801938ac.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_801938DC` | `game/fn_801938dc.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_8019390C` | `game/fn_8019390c.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_8019393C` | `game/fn_8019393c.cpp` | 148 B | 100% | Multi-slot array table validator |
| `fn_801939D0` | `game/fn_801939d0.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_80193A00` | `game/fn_80193a00.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_80193A30` | `game/fn_80193a30.cpp` | 48 B | 100% | Array index clamp and lookup |
| `fn_80193A60` | `game/fn_80193a60.cpp` | 276 B | 100% | Multi-slot lookup table validator |
| `fn_80193B74` | `game/fn_80193b74.cpp` | 56 B | 100% | Bitfield test and conditionally execute callback |
| `fn_80193BAC` | `game/fn_80193bac.cpp` | 56 B | 100% | Bitfield test and conditionally execute callback |
| `fn_80193BE4` | `game/fn_80193be4.cpp` | 48 B | 100% | Object sub-struct field accessor |
| `fn_80193C14` | `game/fn_80193c14.cpp` | 100 B | 100% | Multi-subsystem reset sequence |
| `fn_80193C78` | `game/fn_80193c78.cpp` | 28 B | 100% | Pointer accessor |
| `fn_80195254` | `game/fn_80195254.cpp` | 144 B | 100% | Matrix transform coordinate projector |
| `fn_801952E4` | `game/fn_801952e4.cpp` | 56 B | 100% | State flag setter and dispatch |
| `fn_8019531C` | `game/fn_8019531c.cpp` | 48 B | 100% | Vector field setter |
| `fn_801962F4` | `game/fn_801962f4.cpp` | 56 B | 100% | Entity orientation matrix forwarder |

---

## Verification Results
- `ninja -j 1`: Clean build
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `python3 tools/asmcheck.py --all`: 33 legacy asm instructions remaining
- Total Matching: **328 / 1,936** (16.94%)
