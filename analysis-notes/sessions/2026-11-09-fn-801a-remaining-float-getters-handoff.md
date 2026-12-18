# Remaining Float Getters Batch Matching Handoff (2026-11-09)

## Overview

Promoted 14 verified 12-byte float constant getter routines across Span Area 1:
- `fn_801A519C` (`lbl_8027FD0C`)
- `fn_801A51A8` (`lbl_8027FD10`)
- `fn_801A51B4` (`lbl_8027FD14`)
- `fn_801A51C0` (`lbl_8027FD18`)
- `fn_801A51CC` (`lbl_8027FD1C`)
- `fn_801A5254` (`lbl_8027FD40`)
- `fn_801A527C` (`lbl_8027FD44`)
- `fn_801A5288` (`lbl_8027FD48`)
- `fn_801A5D80` (`lbl_8027FE24`)
- `fn_801A6074` (`lbl_8027FE88`)
- `fn_801A6924` (`lbl_8027FFB4`)
- `fn_801A7D04` (`lbl_80280208`)
- `fn_801A852C` (`lbl_802802EC`)
- `fn_801A8538` (`lbl_802802F0`)

Total: 14 routines, 168 bytes.

## Verification Details

- **Compiler**: SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98)
- **Code size**: 12 bytes each (3 instructions: `lis`, `lfs`, `blr`)
- **Relocations**: 2 relocations each (high/low relocation pair to target `.rodata` float symbol)
- **Parity**: 100% byte-exact instruction sequence and identical relocation symbols/offsets to the retail ELF objects.
- **Whole-source build**: `ninja all_source` builds with zero errors across all configured units.
- **Retail DOL parity**: `sha1sum -c config/GJXP51/build.sha1` confirms exact SHA-1 match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Empty leaf unit verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passes 73/73.
- **Assembly audit**: `python3 tools/asmcheck.py --all` confirms 0 new inline assembly instructions added.

## Promoted Units Table

| Unit | Address | Symbol | Size | Relocations | Float Symbol |
|---|---|---|---|---|---|
| `fn_801a519c.cpp` | `0x801A519C` | `fn_801A519C` | 12 B | 2 | `lbl_8027FD0C` |
| `fn_801a51a8.cpp` | `0x801A51A8` | `fn_801A51A8` | 12 B | 2 | `lbl_8027FD10` |
| `fn_801a51b4.cpp` | `0x801A51B4` | `fn_801A51B4` | 12 B | 2 | `lbl_8027FD14` |
| `fn_801a51c0.cpp` | `0x801A51C0` | `fn_801A51C0` | 12 B | 2 | `lbl_8027FD18` |
| `fn_801a51cc.cpp` | `0x801A51CC` | `fn_801A51CC` | 12 B | 2 | `lbl_8027FD1C` |
| `fn_801a5254.cpp` | `0x801A5254` | `fn_801A5254` | 12 B | 2 | `lbl_8027FD40` |
| `fn_801a527c.cpp` | `0x801A527C` | `fn_801A527C` | 12 B | 2 | `lbl_8027FD44` |
| `fn_801a5288.cpp` | `0x801A5288` | `fn_801A5288` | 12 B | 2 | `lbl_8027FD48` |
| `fn_801a5d80.cpp` | `0x801A5D80` | `fn_801A5D80` | 12 B | 2 | `lbl_8027FE24` |
| `fn_801a6074.cpp` | `0x801A6074` | `fn_801A6074` | 12 B | 2 | `lbl_8027FE88` |
| `fn_801a6924.cpp` | `0x801A6924` | `fn_801A6924` | 12 B | 2 | `lbl_8027FFB4` |
| `fn_801a7d04.cpp` | `0x801A7D04` | `fn_801A7D04` | 12 B | 2 | `lbl_80280208` |
| `fn_801a852c.cpp` | `0x801A852C` | `fn_801A852C` | 12 B | 2 | `lbl_802802EC` |
| `fn_801a8538.cpp` | `0x801A8538` | `fn_801A8538` | 12 B | 2 | `lbl_802802F0` |
