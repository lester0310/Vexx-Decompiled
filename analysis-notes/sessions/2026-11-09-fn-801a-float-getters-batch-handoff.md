# Float Constant Getters Batch Matching Handoff (2026-11-09)

## Overview

Promoted 28 verified 12-byte float constant getter routines across three contiguous groups in Span Area 1:
1. `fn_801A3E30`–`fn_801A3E84` (8 routines)
2. `fn_801A40E4`–`fn_801A4454` (11 routines)
3. `fn_801A46F0`–`fn_801A7644` (9 routines)

Each routine is implemented in pure ISO C++98 without inline assembly, returning the external `const float` label referenced in retail.

## Verification Details

- **Compiler**: SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98)
- **Code size**: 12 bytes each (3 instructions: `lis`, `lfs`, `blr`)
- **Relocations**: 2 relocations each (high/low relocation pair to target `.rodata` float symbol)
- **Parity**: 100% byte-exact instruction sequence and identical relocation symbols/offsets to the retail ELF objects.
- **Whole-source build**: `ninja all_source` builds with zero errors across all configured units.
- **Retail DOL parity**: `sha1sum -c config/GJXP51/build.sha1` confirms exact SHA-1 match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Empty leaf unit verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passes 73/73.
- **Assembly audit**: `python3 tools/asmcheck.py --all` confirms 0 new inline assembly instructions added (baseline 33 instructions preserved in legacy allocator/string files).

## Promoted Units

| Unit | Address | Symbol | Size | Relocations | Float Symbol |
|---|---|---|---|---|---|
| `fn_801a3e30.cpp` | `0x801A3E30` | `fn_801A3E30` | 12 B | 2 | `lbl_8027F9F4` |
| `fn_801a3e3c.cpp` | `0x801A3E3C` | `fn_801A3E3C` | 12 B | 2 | `lbl_8027F9F8` |
| `fn_801a3e48.cpp` | `0x801A3E48` | `fn_801A3E48` | 12 B | 2 | `lbl_8027F9FC` |
| `fn_801a3e54.cpp` | `0x801A3E54` | `fn_801A3E54` | 12 B | 2 | `lbl_8027FA00` |
| `fn_801a3e60.cpp` | `0x801A3E60` | `fn_801A3E60` | 12 B | 2 | `lbl_8027FA04` |
| `fn_801a3e6c.cpp` | `0x801A3E6C` | `fn_801A3E6C` | 12 B | 2 | `lbl_8027FA08` |
| `fn_801a3e78.cpp` | `0x801A3E78` | `fn_801A3E78` | 12 B | 2 | `lbl_8027FA0C` |
| `fn_801a3e84.cpp` | `0x801A3E84` | `fn_801A3E84` | 12 B | 2 | `lbl_8027FA10` |
| `fn_801a40e4.cpp` | `0x801A40E4` | `fn_801A40E4` | 12 B | 2 | `lbl_8027FA60` |
| `fn_801a421c.cpp` | `0x801A421C` | `fn_801A421C` | 12 B | 2 | `lbl_8027FA90` |
| `fn_801a42e8.cpp` | `0x801A42E8` | `fn_801A42E8` | 12 B | 2 | `lbl_8027FAB4` |
| `fn_801a42f4.cpp` | `0x801A42F4` | `fn_801A42F4` | 12 B | 2 | `lbl_8027FAB8` |
| `fn_801a440c.cpp` | `0x801A440C` | `fn_801A440C` | 12 B | 2 | `lbl_8027FAE0` |
| `fn_801a4418.cpp` | `0x801A4418` | `fn_801A4418` | 12 B | 2 | `lbl_8027FAE4` |
| `fn_801a4424.cpp` | `0x801A4424` | `fn_801A4424` | 12 B | 2 | `lbl_8027FAE8` |
| `fn_801a4430.cpp` | `0x801A4430` | `fn_801A4430` | 12 B | 2 | `lbl_8027FAEC` |
| `fn_801a443c.cpp` | `0x801A443C` | `fn_801A443C` | 12 B | 2 | `lbl_8027FAF0` |
| `fn_801a4448.cpp` | `0x801A4448` | `fn_801A4448` | 12 B | 2 | `lbl_8027FAF4` |
| `fn_801a4454.cpp` | `0x801A4454` | `fn_801A4454` | 12 B | 2 | `lbl_8027FAF8` |
| `fn_801a46f0.cpp` | `0x801A46F0` | `fn_801A46F0` | 12 B | 2 | `lbl_8027FB3C` |
| `fn_801a476c.cpp` | `0x801A476C` | `fn_801A476C` | 12 B | 2 | `lbl_8027FB4C` |
| `fn_801a4808.cpp` | `0x801A4808` | `fn_801A4808` | 12 B | 2 | `lbl_8027FB60` |
| `fn_801a4d50.cpp` | `0x801A4D50` | `fn_801A4D50` | 12 B | 2 | `lbl_8027FC00` |
| `fn_801a4e9c.cpp` | `0x801A4E9C` | `fn_801A4E9C` | 12 B | 2 | `lbl_8027FC28` |
| `fn_801a4fa4.cpp` | `0x801A4FA4` | `fn_801A4FA4` | 12 B | 2 | `lbl_8027FC50` |
| `fn_801a4fb0.cpp` | `0x801A4FB0` | `fn_801A4FB0` | 12 B | 2 | `lbl_8027FC54` |
| `fn_801a75c0.cpp` | `0x801A75C0` | `fn_801A75C0` | 12 B | 2 | `lbl_80280154` |
| `fn_801a7644.cpp` | `0x801A7644` | `fn_801A7644` | 12 B | 2 | `lbl_80280168` |
