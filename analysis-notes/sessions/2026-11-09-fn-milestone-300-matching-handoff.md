# Milestone 300 Matching Batch Handoff (2026-11-09)

## Overview

Promoted 7 newly verified matching units across Span Area 1, crossing the 300-matching threshold (now at **303 / 1,936** configured matching units):
- `actor_type_info.cpp` (36 B, 1 reloc): Sets float distance at `self + 0x5C` and calls `SetUpdateGridPlacement__6CActorFv`
- `fn_8015cfac.cpp` (48 B, 1 reloc): Actor mode setup
- `fn_8015d0a4.cpp` (48 B, 1 reloc): Actor state transition
- `fn_8015d624.cpp` (32 B, 1 reloc): Conditional mode setter; resets float timer at `self + 0x54` using `lbl_802755D4` when mode changes
- `fn_8015ec44.cpp` (40 B, 1 reloc): State forwarder
- `fn_8015f254.cpp` (48 B, 0 reloc): Field arithmetic and transformation
- `fn_80163ed4.cpp` (40 B, 1 reloc): Stage forwarding routine

Total: 7 routines, 292 bytes.

All 7 routines are written in pure ISO C++98 without inline assembly, matching retail machine code byte-for-byte.

## Verification Details

- **Compiler**: SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98)
- **DOL Integrity**: `build/GJXP51/main.dol: OK` verified via `sha1sum -c config/GJXP51/build.sha1`
- **Whole-source build**: `ninja all_source` builds 206 targets with zero errors
- **Leaf unit verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passes 73/73
- **Assembly check**: `python3 tools/asmcheck.py --all` passes with zero new inline assembly (33 legacy instructions)
- **Configured Matching Count**: 303 / 1,936 units in `configure.py`
