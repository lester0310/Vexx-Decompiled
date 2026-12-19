---
unit: game/fn_8015d670
symbol: fn_8015D670
status: near-match (rodata ownership only)
score: 118/134
updated: 2026-12-18
levers: [mps-float, float-literals-own-rodata, separate-locals-per-reload]
---

# fn_8015d670

## Summary

Constructor for the loading screen (PS2 suggestion, high confidence:
`CLoadingScreen::CLoadingScreen()`). Calls the CHUD base ctor, sets the vtable,
constructs the `view` member at +680, creates 8 "dot" sprites (+644..) and
one logo sprite (+640), then sets the view's Z limits and viewport from
`ENG_GetResolution`. Every instruction matches with `-mps-float`; the
only remaining differences are the 7 `.rodata` relocations (ours `.rodata+N`,
retail `lbl_80275648..lbl_8027566C`).

## Attempts

- 2026-12-18: rewrite with struct layout (`LoadingScreen`, `Sprite`, vtable
  entries as `{short adj; short pad; void* fn;}`), loop re-reads
  `self->dots[i]` after each call, separate locals `s2`/`s3` for each logo
  reload (one reused `s` merged them into one pseudo → r8 instead of r11/r10),
  and all floats as literals (`1.3f`, `1.0f/9.0f`, `0.4f`, `0.45f`, `1.0f`,
  `0.5f`, `10000.0f`). Literal `1.0f/9.0f` instead of an `extern const` label
  fixed the f30/f31 swap (the double 0x4330 constant must get f31); literal
  `1.3f` is *not* hoisted into an FPR, whereas `extern const float` was.
  Needs `-mps-float` (retail frame 112 vs 96 without: 8 unused bytes per saved
  FPR f30/f31). `verify_unit.py` → `118/134`; all 7 mismatches are rodata
  relocs; asmcheck 0. Generated .rodata (40 bytes: 1.3f, pad 0, double
  0x4330000080000000, 1/9, 0.4, 0.45, 1.0, 0.5, 10000) is byte-identical to
  retail 0x80275648–0x80275670, which no other function references.

## Blockers

- Needs `extra_cflags=["-mps-float"]` in configure.py and the split line
  `	.rodata     start:0x80275648 end:0x80275670` under
  `game/fn_8015d670.cpp:` in `config/GJXP51/splits.txt` (not applied by this
  agent; parallel-work rule).

## Sources

- `build/GJXP51/asm/auto_03_802755A0_rodata.s` (retail rodata bytes).
