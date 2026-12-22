---
unit: game/enemies_cwhisper_snicker
symbol: enemies_cwhisper_snicker
status: matched
score: 27/27
updated: 2026-12-21
levers: []
---

# enemies_cwhisper_snicker

## Summary

Whisper/snicker update, glow pass and range test, plus shared mode entry points.

## Attempts

- 2026-12-21: Wrote all 27 functions with `-mps-float`; owns .rodata 0x802841D0-0x802841EC. A callee declared to return int puts `fmr f1` before `mr r3`; the 3D distance needs a position reference bound after the target call and scalar differences. Hash OK. Result: matched, 27/27.
