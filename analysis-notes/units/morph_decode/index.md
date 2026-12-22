---
unit: game/morph_decode
symbol: fn_800FC658
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# morph_decode

Block decoding uses a bit reader and up to 64 samples per channel. A local offset table pointer reproduces the retail loads. Stock ProDG owns the conversion bias at 0x8026AFD8. The following bytes at 0x8026AFE0 are a separate diagnostic string.

## Attempts

- 2026-12-22: verify_unit.py --all 1/1. Reverified animation_frame_blocks 5/5 with the shared header. Zero assembly and lint findings, DOL SHA-1 OK. Generated report, dashboard and pending list.
