---
unit: game/morph_stream
symbol: fn_800FC198
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# Morph stream loader

Reads uncompressed keys or compressed data and block offsets, then computes the duration. The uncompressed stream serializes key offsets in units of floats. The names of the format fields are inferred.

## Attempts

- 2026-12-22: Stock ProDG matched 304/304 instructions and the conversion bias at 0x8026AFD0. Reverified morph_decode, morph_evaluate and animation_frame_blocks after sharing the layout. No assembly. DOL SHA-1 OK. Dashboard, report and pending list refreshed.
