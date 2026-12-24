---
unit: game/widget
symbol: CWidget (0x800EF804-0x800F3958)
status: pending
score: 32/52
updated: 2026-12-23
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

## Blockers

- `fn_800F11B8` size 1204/1212: retail reads `root` height through `addi r10,r8,148` + `4(r10)`, twice. No gain from: a `const Point3&` or pointer local (all or
  part of the reads), `X()`/`Y()` accessors, `x`/`y` locals for the differences, `Vector2::copy`. Leaving out the parentheses is worse (1200). Not measured: a
  `Vector2` built from the size, or a helper that takes the size by reference. Constant order in retail: 32, 24, 1/64, -0.5, 48, 0.5, 0; ours differs.
- `fn_800F1674` size 884/888: `self` and `parent` are swapped (r31/r30). Not worked on in this session.
- `CWidget::ParseProperty` 209/297: retail keeps `&substitutions` in r30 before `operator new`, loads `last` before `first`, and packs the color with
  other shifts. Not worked on.

## Next step: constants

- Retail `.rodata` of this file most likely starts at 0x8026A308, not 0x8026A37C (our section is 8-aligned, 0x8026A37C is not): three header strings come first
  (`C:/Projects/NewTech/TNT/x_files/x_debug.hpp`, `OS HALTED in DebugHalt()\n`, `Filename not saved in release builds.`).
- After `"\\/"` (0x8026A5FC) come `Blocking on an async load for CRC=%x.\n` and floats that no function reads, up to 0x8026A690. End the split at 0x8026A600 or
  define them as `extern const`, as in `swoosh.cpp`.
- `.bss` 0x8030A0A8-0x8030A0B4 (three colors) belongs to the unit, and `_GLOBAL_.I.fn_800EF804` needs a `"ctor"` entry (`fn_800F392C`). The vtable `lbl_802AEFE8` and
  the type info `lbl_802A633C` are still external.

## Sources

- PS2 names from `analysis-notes/runs/ps2-gc-function-matches.tsv`.
- 2026-12-23 (night/matching-progress): fn_800F1674 884/888 -> 212/222. Lever: `Vector2 textSize = fn_800F1C08(self, self->font); float bottom = self->y + textSize.y;` flipped self to r31 (was r30). Remaining diffs are only .rodata offsets (unit .rodata order shifted by 4/8 bytes, e.g. missing double-pair at 0x30 in fn_800F01C4's constant layout) — not this function's code. Ruled out: `Widget* child` declared outside loop (no change).
