---
unit: game/simple_particle
symbol: simple_particle
status: exact, waiting for the split
score: 4/4
updated: 2026-12-24
levers: []
---

# simple_particle

## Summary

The particles of `CEmitSimple`: start (`fn_80249334`), end (`KillSimpleParticle`), update (`fn_80249F18`) and drawing (`fn_8024A4C4`) of one particle. 0x80249334-0x8024ACFC, now in
`engine_audio_render_context_suite`. Needs `-mps-float`. Their constants follow those of `emit_simple` in retail, so they are probably inline functions of that file.

## Attempts

- 2026-12-24: all four functions exact, instructions and branch targets. The unit's `.rodata` is byte-equal to retail 0x8026FA20-0x8026FA78 (88 bytes). The two warning strings (0x8026F958, 0x8026F99C) stand in
  front of a string of another function, so they are `extern`. Not in `configure.py` or `splits.txt` yet; `verify_unit.py` and the link are not run.
  - A constant loaded after a store, although nothing orders them: the code was an inline function (`TakeWholeFrames`, `FromEnd`).
  - The value is loaded before the factors of its sum: inline function `AddProduct(value, speed, time)`.
  - `cmpwi 4; bne` in front of a switch tree that starts with `bgt`: `if (type == 4) ... else switch (type)`, where the switch also has a `case 4`.
  - Spill slots in another order: they follow the hash table of the PRE pass, and its size depends on the number of instructions. Two equal case bodies instead of one (cross-jumping joins them later) gave retail's order.
  - `tools/match/show.py` printed doubles as floats; 0.00001 looked like 0.44721. `check.py` does not compare constants. Fixed in `show.py`.
- 2026-12-24: **complete**, `verify_unit.py --all` 4/4, main.dol SHA-1 OK. The code is a shared inline copy, so its constants stay in the retail data: `"rodata"` entry 0x8026FA20 in `tools/sym_fixups.json` (size of `lbl_8026FA74` cut to 4).
