---
unit: game/widget
symbol: CWidget (0x800EF804-0x800F3958)
status: matched
score: 52/52
updated: 2026-12-24
levers: [void-callee-schedule, list-accessor-form, late-inline-pragmas]
---

# widget

## Summary

`CWidget`: focus, layout, text and sprite rendering. `range_check.py`: 33 exact, 15 equal but for constants (own `.rodata` needed), 3 open.
`verify_unit.py --all`: 32/52 OK (9 before). Not split, not promoted, no DOL check yet.

## Attempts

- 2026-12-23: The functions after the static initializer are `inline` definitions after `#pragma implementation`/`#pragma interface`: retail order, no flag.
  This alone removes the shifted `size` failures of `verify_unit.py`.
- 2026-12-23: `fn_800EF804` 97 to exact code (constants only): `finalized` is set before `field270`, and `Vector2(a, b)` calls an out-of-line **void**
  `Set` (`fn_802454F4`). With a callee that returns a value, `r3` has one dependent insn less and `addi r3,r1,8` is scheduled after both `fmr`.
- 2026-12-23: `fn_800F1DD0` 67/67 and `fn_800F1EDC` 70/70: the first loop uses `first()`/`last()` (`count ? x : 0`), the second one an accessor written
  `if (!count) return 0; return x;` (`head()`/`tail()`, INFERRED). With `?:` cse knows that `found` is 0 and drops retail's second test.
- 2026-12-23: `fn_800F02DC`: `fn_800B26CC` takes `(font, x, y, text, scaleX, scaleY, 0, 0, 0, 0)` (PS2 signature). Exact but for constants.
- 2026-12-23: the property table `lbl_8026A4B8` and its strings are defined in the source.
- 2026-12-24: **52/52, promoted.** `FinalizeX`: both sums (`dx`, `dy`) are computed before the first store (301 to 303 instructions, 25 lines to 3), and `Vector2 textSize` holds the returned size (0 lines).
  The same order in the first branch also fixed the order of the constants. `ParseProperty`: `SubstitutionList& list` instead of `self->substitutions` (50 lines to 42), and the packed color goes through
  four `unsigned char` locals, declared and stored alpha first (0 lines).
- 2026-12-24: constants. `.rodata` is 0x8026A308-0x8026A600 with the four strings of `x_debug.hpp` as named constants. The bytes after it have no reader and stay outside. `.bss` is 0x8030A0A8-0x8030A0B4. The
  next word, `lbl_8030A0B4`, went to `alpha_manager` (INFERRED). The initializer is `_GLOBAL_.I.lbl_8026A308`: the compiler names it after the first global of the file.

## Blockers

None.

## Sources

- PS2 names from `analysis-notes/runs/ps2-gc-function-matches.tsv`.
- 2026-12-23 (night/matching-progress): fn_800F1674 884/888 -> 212/222. Lever: `Vector2 textSize = fn_800F1C08(self, self->font); float bottom = self->y + textSize.y;` flipped self to r31 (was r30). Remaining diffs are only .rodata offsets (unit .rodata order shifted by 4/8 bytes, e.g. missing double-pair at 0x30 in fn_800F01C4's constant layout) — not this function's code. Ruled out: `Widget* child` declared outside loop (no change).
