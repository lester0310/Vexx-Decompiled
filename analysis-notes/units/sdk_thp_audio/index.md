---
unit: game/sdk_thp_audio
symbol: fn_80220930
status: matched
score: 3/3
updated: 2026-12-22
levers: []
---

# sdk_thp_audio

## Summary

Dolphin SDK THP audio decoder, 0x80220930-0x80220E60: 4-bit ADPCM frames to 16-bit stereo samples. CodeWarrior code
(`stw r0,4(r1)` before `stwu`), split from `particle_effects_simulation` on 2026-12-22.

| Function | What it does |
|---|---|
| `fn_80220930` | decodes one frame, interleaved or as two blocks |
| `fn_80220D94` | next 4-bit sample; reads a new predictor and scale every 16 nibbles |
| `fn_80220E24` | starts reading a channel |

The frame header is 80 bytes: channel size, sample count, 8 pairs of coefficients per channel, last two samples per channel.
The channel size is 0 for mono.

## Attempts

- 2026-12-22: first version 2/3, the same with GC/1.2.5n and GC/1.2.5. `fn_80220D94` 31/36 -> 36/36 by advancing the data
  pointer in its own statement instead of `*data++`. Matched, 3/3, with both compilers; the unit uses the approved 1.2.5n.
- `__shl2i` and `__shr2i` have other labels in retail: entry in `tools/sym_fixups.json`.
