---
unit: game/GC_Video
symbol: fn_8000C14C (0x8000C14C-0x8000CAA4)
status: matched
score: 14/14 functions
updated: 2026-12-22
levers: [mps-float, separate-allocation-temp, unit-split]
---

# GC_Video

GameCube video: display setup, page flip, frame timing.

## Attempts

- 2026-12-22: split from `platform_gc_video_vram_suite` at 0x8000CAA4. The range holds two copies of 0.0f and of the
  integer-to-float bias (0x80258678/0x80258740 and 0x802586E8/0x80258748), which one source file cannot produce.
- 2026-12-22: 14/14. `fn_8000C498` 64/72 -> 72/72 and `fn_8000C14C` frame 64 -> 80 with `-mps-float`, as in the view units.
  `fn_8000C14C` 205 -> 211/211: allocate into a local first (retail does not hold the global's address over the call),
  then store allocation, buffer 1, buffer 2, current buffer, FIFO in that order; size is `width * lines << 1`.
- The unit owns `.rodata` 0x80258668-0x802586F8. "Press DPAD RIGHT + Z Trigger to skip..." has no reference in the
  binary; the source keeps it as an uncalled `static inline` function (the function name is a guess).
- The two draw-sync polls use `while (...) ;`. `lint_fakes.py` flagged the `{}` spelling as an empty block; they are
  real busy-waits (retail repeats the call with no body), so this was a false positive, not a missing macro.
