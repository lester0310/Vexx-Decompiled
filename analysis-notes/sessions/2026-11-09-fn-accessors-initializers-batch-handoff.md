# Accessors and State Initializers Batch Matching Handoff (2026-11-09)

## Overview

Promoted 24 verified accessors, field setters, and state initializers across Span Area 1:
- **12 Bytes, 2 Relocations (15 routines)**: `fn_80193190`, `fn_801931e4`, `fn_801931f0`, `fn_8019ec54`, `fn_801ac0ec`, `fn_801b0060`, `fn_801b006c`, `fn_801b0918`, `fn_801b0924`, `fn_801b38a0`, `fn_801b38ac`, `fn_801b492c`, `fn_801b4938`, `fn_801b5708`, `fn_801b5714`
- **16 Bytes, 2 Relocations (3 routines)**: `fn_801b3cf8`, `fn_801b4008`, `fn_801b4f4c`
- **24 Bytes, 2 Relocations (5 routines)**: `fn_8015c534`, `fn_80196d00`, `fn_801986d8`, `fn_801a2ef8`, `fn_801a2f10`
- **28 Bytes, 2 Relocations (1 routine)**: `fn_80196d18`

Total: 24 routines, 376 bytes.

All 24 routines are written in pure ISO C++98 without inline assembly, matching retail text instructions and relocation targets byte-for-byte.

## Verification Details

- **Compiler**: SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98)
- **Relocations**: Exactly 2 relocations across each compiled object, matching retail symbol names and offsets.
- **Byte Parity**: 100% byte-exact instruction sequence match against the retail GameCube binary for every unit.
- **Whole-source build**: `ninja all_source` builds 206 targets with zero errors.
- **Retail DOL parity**: `sha1sum -c config/GJXP51/build.sha1` confirms exact SHA-1 match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Empty leaf unit verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passes 73/73.
- **Assembly audit**: `python3 tools/asmcheck.py --all` confirms 0 new inline assembly instructions added.

## Promoted Units Table

| Unit | Address | Symbol | Size | Relocations | Behavior Summary |
|---|---|---|---|---|---|
| `fn_8015c534.cpp` | `0x8015C534` | `fn_8015C534` | 24 B | 2 | Store mode `1` and float constant `lbl_802753B4` |
| `fn_80193190.cpp` | `0x80193190` | `fn_80193190` | 12 B | 2 | Return address of `lbl_802A7A0C` |
| `fn_801931e4.cpp` | `0x801931E4` | `fn_801931E4` | 12 B | 2 | Return address of `.rodata` symbol `lbl_80277FAC` |
| `fn_801931f0.cpp` | `0x801931F0` | `fn_801931F0` | 12 B | 2 | Return address of `.rodata` symbol `lbl_80277FAC` |
| `fn_80196d00.cpp` | `0x80196D00` | `fn_80196D00` | 24 B | 2 | Multiply float at `self + 0xB04` by `lbl_8027DC4C` |
| `fn_80196d18.cpp` | `0x80196D18` | `fn_80196D18` | 28 B | 2 | Multiply float at `self + 0xB08` by `lbl_8027DC50` |
| `fn_801986d8.cpp` | `0x801986D8` | `fn_801986D8` | 24 B | 2 | Load float constant `lbl_8027E298`, store to `self + 0x2A8` |
| `fn_8019ec54.cpp` | `0x8019EC54` | `fn_8019EC54` | 12 B | 2 | Return pointer to `.data` symbol `lbl_802A7AA8` |
| `fn_801a2ef8.cpp` | `0x801A2EF8` | `fn_801A2EF8` | 24 B | 2 | Store float constant `lbl_8027F994` to `self + 0x30` |
| `fn_801a2f10.cpp` | `0x801A2F10` | `fn_801A2F10` | 24 B | 2 | Store float constant `lbl_8027F998` to `self + 0x38` |
| `fn_801ac0ec.cpp` | `0x801AC0EC` | `fn_801AC0EC` | 12 B | 2 | Return pointer to `lbl_802A7B64` |
| `fn_801b0060.cpp` | `0x801B0060` | `fn_801B0060` | 12 B | 2 | Return address of `lbl_802A7B8C` |
| `fn_801b006c.cpp` | `0x801B006C` | `fn_801B006C` | 12 B | 2 | Return address of `lbl_802A7B98` |
| `fn_801b0918.cpp` | `0x801B0918` | `fn_801B0918` | 12 B | 2 | Return address of `lbl_802A7B9C` |
| `fn_801b0924.cpp` | `0x801B0924` | `fn_801B0924` | 12 B | 2 | Return address of `lbl_802A7BA0` |
| `fn_801b38a0.cpp` | `0x801B38A0` | `fn_801B38A0` | 12 B | 2 | Return address of `lbl_802A7BA4` |
| `fn_801b38ac.cpp` | `0x801B38AC` | `fn_801B38AC` | 12 B | 2 | Return address of `lbl_802A7BA8` |
| `fn_801b3cf8.cpp` | `0x801B3CF8` | `fn_801B3CF8` | 16 B | 2 | Load float constant `lbl_80282C98`, store to `self + 0x228` |
| `fn_801b4008.cpp` | `0x801B4008` | `fn_801B4008` | 16 B | 2 | Load float constant `lbl_80282CC8`, store to `self + 0x228` |
| `fn_801b492c.cpp` | `0x801B492C` | `fn_801B492C` | 12 B | 2 | Return pointer to `lbl_802A7BC8` |
| `fn_801b4938.cpp` | `0x801B4938` | `fn_801B4938` | 12 B | 2 | Return pointer to `lbl_802A7BCC` |
| `fn_801b4f4c.cpp` | `0x801B4F4C` | `fn_801B4F4C` | 16 B | 2 | Load float constant `lbl_80283084`, store to `self + 0x368` |
| `fn_801b5708.cpp` | `0x801B5708` | `fn_801B5708` | 12 B | 2 | Return pointer to `lbl_802A7BD4` |
| `fn_801b5714.cpp` | `0x801B5714` | `fn_801B5714` | 12 B | 2 | Return pointer to `lbl_802A7BD8` |
