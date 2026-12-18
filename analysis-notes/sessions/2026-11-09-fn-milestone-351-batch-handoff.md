# Milestone 351 Promotion Evidence & Handoff (2026-11-09)

## Executive Summary
This batch successfully verified and promoted **23 routines** from `NonMatching` to `Matching` in `configure.py`, increasing total matched routines from **328 / 1,936** to **351 / 1,936** (+23 units).

All 23 units were reconstructed in pure ISO C++98, matched 100% byte-for-byte and relocation-for-relocation against retail GameCube `GJXP51`, and verified with `sha1sum -c config/GJXP51/build.sha1` (`build/GJXP51/main.dol: OK`).

---

## Matched Functions Breakdown

| Function | File | Size | Match % | Description |
|---|---|---|---|---|
| `fn_80167440` | `game/fn_80167440.cpp` | 40 B | 100% | Conditional destructor helper (`if (flags & 1) __builtin_delete(self)`) |
| `fn_8019b648` | `game/fn_8019b648.cpp` | 44 B | 100% | Actor subobject reset forwarder |
| `fn_8019c79c` | `game/fn_8019c79c.cpp` | 40 B | 100% | Object allocation wrapper (`operator new(0x280)`) |
| `fn_8019c7c4` | `game/fn_8019c7c4.cpp` | 72 B | 100% | Dual-call actor initialization routine |
| `fn_8019c80c` | `game/fn_8019c80c.cpp` | 60 B | 100% | Sub-entity transform update dispatcher |
| `fn_8019c9a0` | `game/fn_8019c9a0.cpp` | 88 B | 100% | Entity property configuration and flags setup |
| `fn_8019c9f8` | `game/fn_8019c9f8.cpp` | 36 B | 100% | Float threshold comparison predicate |
| `fn_8019ca1c` | `game/fn_8019ca1c.cpp` | 40 B | 100% | Object allocation wrapper (`operator new(0x190)`) |
| `fn_8019e710` | `game/fn_8019e710.cpp` | 48 B | 100% | Entity state clear dispatcher |
| `fn_8019e950` | `game/fn_8019e950.cpp` | 36 B | 100% | Float threshold comparison predicate |
| `fn_8019eee0` | `game/fn_8019eee0.cpp` | 56 B | 100% | Vtable initialization & base class bind |
| `fn_8019ef18` | `game/fn_8019ef18.cpp` | 56 B | 100% | Vtable initialization & base class bind |
| `fn_801a43e8` | `game/fn_801a43e8.cpp` | 64 B | 100% | Particle linear interpolation formula |
| `fn_801a5260` | `game/fn_801a5260.cpp` | 64 B | 100% | Particle kinematic decay formula |
| `fn_801a86ac` | `game/fn_801a86ac.cpp` | 32 B | 100% | Particle mirror coordinate computation |
| `fn_801a86cc` | `game/fn_801a86cc.cpp` | 52 B | 100% | Particle coordinate difference computation |
| `fn_801aa380` | `game/fn_801aa380.cpp` | 44 B | 100% | Particle lifespan halving formula |
| `fn_801aa9a8` | `game/fn_801aa9a8.cpp` | 72 B | 100% | Dynamic object factory with vtable setup |
| `fn_801aa9f0` | `game/fn_801aa9f0.cpp` | 72 B | 100% | Sub-entity constructor with base setup |
| `fn_801aaa58` | `game/fn_801aaa58.cpp` | 72 B | 100% | Dynamic object factory with vtable setup |
| `fn_801aaaa0` | `game/fn_801aaaa0.cpp` | 68 B | 100% | Sub-entity constructor with base setup |
| `fn_801aaae4` | `game/fn_801aaae4.cpp` | 72 B | 100% | Sub-entity destructor cleanup routine |
| `fn_801b06c4` | `game/fn_801b06c4.cpp` | 80 B | 100% | Multi-field state initializer routine |

---

## Verification Results
- `ninja -j 1`: Clean build
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `python3 tools/asmcheck.py --all`: 33 legacy asm instructions remaining
- Total Matching: **351 / 1,936** (18.13%)
