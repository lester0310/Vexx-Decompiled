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

- 2026-12-22: split from `platform_gc_video_vram_suite` at 0x8000CAA4. A second copy of the `x_debug.hpp` strings (0x802586F8,
  header text is emitted once per source file) starts the VRAM constants. Repeated floats prove nothing: the pool is per function.
- 2026-12-22: 14/14. `fn_8000C498` 64/72 -> 72/72 and `fn_8000C14C` frame 64 -> 80 with `-mps-float`, as in the view units.
  `fn_8000C14C` 205 -> 211/211: allocate into a local first (retail does not hold the global's address over the call),
  then store allocation, buffer 1, buffer 2, current buffer, FIFO in that order; size is `width * lines << 1`.
- The unit owns `.rodata` 0x80258668-0x802586F8. "Press DPAD RIGHT + Z Trigger to skip..." has no reference in the
  binary; the source keeps it as an uncalled `static inline` function (the function name is a guess).
- The two draw-sync polls use `while (...) ;`. `lint_fakes.py` flagged the `{}` spelling as an empty block; they are
  real busy-waits (retail repeats the call with no body), so this was a false positive, not a missing macro.
- 2026-12-26: the file owns more of its data: .rodata 0x80258620-0x802586F8 (was 0x80258668-0x802586F8). `verify_unit.py` -> 14/14 functions, `main.dol` identical.
