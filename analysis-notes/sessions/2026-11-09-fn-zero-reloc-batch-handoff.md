# Zero-Relocation Routines Batch Matching Handoff (2026-11-09)

## Overview

Promoted 23 verified zero-relocation routines across Span Area 1:
- **8 Bytes (7 routines)**: `fn_80164050`, `fn_801968cc`, `fn_80196a78`, `fn_8019b950`, `fn_8019bbc0`, `fn_8019eb9c`, `fn_8019ef50`
- **12 Bytes (8 routines)**: `cplayerobject_battlecamon`, `cplayerobject_firstpersonoff`, `fn_8015ce28`, `fn_80195070`, `fn_80198198`, `fn_80198edc`, `fn_801a2eec`, `fn_801a3278`
- **16 Bytes (3 routines)**: `fn_80197770`, `fn_801b0a98`, `fn_801b0aa8`
- **20 Bytes (1 routine)**: `fn_8019ecf0`
- **24 Bytes (3 routines)**: `fn_8015fb5c`, `fn_801a046c`, `fn_801a0484`
- **28 Bytes (1 routine)**: `fn_8019ed04`

Total: 23 routines, 328 bytes.

All 23 routines are self-contained leaf functions with 0 relocations, written in pure ISO C++98 without inline assembly.

## Verification Details

- **Compiler**: SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98)
- **Relocations**: Exactly 0 relocations across all 23 compiled objects.
- **Byte Parity**: 100% byte-exact instruction sequence match against the retail GameCube binary for every unit.
- **Whole-source build**: `ninja all_source` builds 206 targets with zero errors.
- **Retail DOL parity**: `sha1sum -c config/GJXP51/build.sha1` confirms exact SHA-1 match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Empty leaf unit verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passes 73/73.
- **Assembly audit**: `python3 tools/asmcheck.py --all` confirms 0 new inline assembly instructions added (33 baseline instructions in legacy allocator/string files).

## Promoted Units Table

| Unit | Address | Symbol | Size | Relocations | Behavior Summary |
|---|---|---|---|---|---|
| `fn_80164050.cpp` | `0x80164050` | `fn_80164050` | 8 B | 0 | Return constant `1` |
| `fn_801968cc.cpp` | `0x801968CC` | `fn_801968CC` | 8 B | 0 | Store incoming float `f1` to `self + 0x228` |
| `fn_80196a78.cpp` | `0x80196A78` | `fn_80196A78` | 8 B | 0 | Return first argument unchanged |
| `fn_8019b950.cpp` | `0x8019B950` | `fn_8019B950` | 8 B | 0 | Return constant `1` |
| `fn_8019bbc0.cpp` | `0x8019BBC0` | `fn_8019BBC0` | 8 B | 0 | Return constant `1` |
| `fn_8019eb9c.cpp` | `0x8019EB9C` | `fn_8019EB9C` | 8 B | 0 | Return constant `0` |
| `fn_8019ef50.cpp` | `0x8019EF50` | `fn_8019EF50` | 8 B | 0 | Return constant `0` |
| `cplayerobject_battlecamon.cpp` | `0x80196A0C` | `BattleCamOn__13CPlayerObjectFv` | 12 B | 0 | Set field at `self + 0xAE8` to `1` |
| `cplayerobject_firstpersonoff.cpp` | `0x801969DC` | `FirstPersonOff__13CPlayerObjectFv` | 12 B | 0 | Set field at `self + 0xAC0` to `0` |
| `fn_8015ce28.cpp` | `0x8015CE28` | `fn_8015CE28` | 12 B | 0 | Set field at `self + 0x88` to `1` |
| `fn_80195070.cpp` | `0x80195070` | `fn_80195070` | 12 B | 0 | Store second argument to `self + 0xF44` |
| `fn_80198198.cpp` | `0x80198198` | `fn_80198198` | 12 B | 0 | Store constant `0` to `self + 0x280` |
| `fn_80198edc.cpp` | `0x80198EDC` | `fn_80198EDC` | 12 B | 0 | Store constant `1` to `self + 0x280` |
| `fn_801a2eec.cpp` | `0x801A2EEC` | `fn_801A2EEC` | 12 B | 0 | Store incoming floats `f1` and `f2` to `self + 0x30` and `self + 0x34` |
| `fn_801a3278.cpp` | `0x801A3278` | `fn_801A3278` | 12 B | 0 | Store incoming floats `f1` and `f2` to `self + 0x38` and `self + 0x3C` |
| `fn_80197770.cpp` | `0x80197770` | `fn_80197770` | 16 B | 0 | Add `f1` to float at `self + 0x48`, return result |
| `fn_801b0a98.cpp` | `0x801B0A98` | `fn_801B0A98` | 16 B | 0 | Bitwise OR word at `self + 0x34` with `0x08` |
| `fn_801b0aa8.cpp` | `0x801B0AA8` | `fn_801B0AA8` | 16 B | 0 | Bitwise AND word at `self + 0x34` with `~0x08` |
| `fn_8019ecf0.cpp` | `0x8019ECF0` | `fn_8019ECF0` | 20 B | 0 | Compute index `r4 * 20` and return pointer |
| `fn_8015fb5c.cpp` | `0x8015FB5C` | `fn_8015FB5C` | 24 B | 0 | Compare word at `r3 + 0x14` with `*r6`, return boolean |
| `fn_801a046c.cpp` | `0x801A046C` | `fn_801A046C` | 24 B | 0 | Compute index `r4 * 44` and return pointer |
| `fn_801a0484.cpp` | `0x801A0484` | `fn_801A0484` | 24 B | 0 | Compute index `r4 * 44` and return pointer |
| `fn_8019ed04.cpp` | `0x8019ED04` | `fn_8019ED04` | 28 B | 0 | Indexed entry table lookup and state update |
