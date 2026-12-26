---
unit: game/region
symbol: ApplyTo__7CRegionFR6CActorfR7vector3f
status: matched
score: 33/33
updated: 2026-12-24
levers: [deferred-inline, accessor-const-reference, float-locals]
---
# region (0x800E8A5C-0x800EBD7C)

## Attempts

- 2026-12-23: first source. By `range_check.py`: 22 EXACT, 10 CONST (equal except constants addressed through our own `.rodata`),
  only `ApplyTo` (0x800E8BB0, 9076 bytes) is not written. `.bss` 0x8030A0A0-0x8030A0A8 (object count) added to `splits.txt`.
  No full build, DOL check or promotion was run.
  - Every function after the static initializer is a deferred `inline` (`#pragma implementation` + `#pragma interface`).
  - `fn_800EB44C` (ParseProperty): `if (a) found = 1; else if (b) found = 1;` 26/26. `a || b` in one test or a returned expression: 17/26.
  - `fn_800EAF24` (sphere Setup): `Size()` accessor by const reference in every expression. A local `size` reference: 364 of 368 bytes.
  - `fn_800EB820`, `fn_800EBB44` (box, cylinder Setup): copy x, y, z to float locals, then `vector3(x, y, z)`. Direct construction: 47/53.
    `fn_800EB9B4` (split Setup) is the box Setup expanded inline.
  - `fn_800EB414` (path effect constructor): scalar effect constructor expanded inline, then path, inField, inRamp, inHorizontal.
    The 48 flat store orders tried all failed.

## ApplyTo, read from the retail code

- `int ApplyTo(CRegion*, CActor& actor, float seconds, vector3& gravity, float gravitySeconds)`, returns 1. The target is the region itself when `r_tt` is set.
- Order: gravity factor and added gravity (x 9.8), fluid lift from the density difference, drag (step limited to 1/60 s, speed at least 0.01),
  then linear, point, axial, planar, circular and path effects, then damage (`fn_80102210`) and the virtual call at 328 (`rank`, `rankPower`).
- Each effect ends in a switch on its type: 1 force x 100, 2 force x drag x area x 100, 3 add to the displacement at 284, 4 set the velocity (`AddPhysics` if missing).
- Helpers seen inlined: sign (`>= 0 ? 1 : -1`), absolute value, `Max(value, 0)`, clamp to 0-1, cross product, vector operators by value.
- PS2 listing: `python3 tools/names/ps2_disasm.py --funcs build/GJXP51/tmp/ps2f.tsv ApplyTo__7CRegionFR6CActorfR7vector3f`.

INFERRED: most member names in `region_types.hpp`, the effect type names, `CActorBody::area`, and `CActorMethods::ApplyRank`.
- 2026-12-23 (night/matching-progress): fn_800EB278 34/38 — .rodata only. .rodata is 1784 vs retail 1824 bytes: tail packing differs (retail pads a 1.0f + 12 zero bytes at 0x6f0-0x720; ours packs two 1.0f at 0x6e4/0x6ec). CProperty records are otherwise identical (string-pointer encoding 0 vs section offset). Not a per-function fix.
- 2026-12-24: removed the hand-written `fn_800EB094(int, int)` of 2026-12-23. Its test was inverted (`b != 0xFFFF`; retail runs only for `0xFFFF`) and it was an extra function: the match is the static
  initializer that the compiler makes for `lbl_8030A0A0` (renamed in `sym_fixups.json`). `verify_unit.py` shows 0/0 for this unit until `ApplyTo` exists, because the function counts differ.
- 2026-12-24: **33/33, promoted.** `ApplyTo` (9 KB) written: 2269/2269. From 518 different lines to 0, in this order: the switch of each effect in place, not in an inline function with `vector3&` (311);
  `Clamp(value, low, high)` with the limits as parameters (289); `physics` read into a local before the force is computed (2248 to 2266 instructions, 59 lines); `Position()` accessor in `position - self->Position()` (15);
  a `bool none` in `DamageBehaviour()` (6); a nested accessor, `associates->Damage()`, for the last read (0). With all functions present, `.rodata` is byte-identical without further work.
- 2026-12-26: **on real classes, 33/33.** `CRegion` and its five shapes are classes in `region_types.hpp`; the compiler writes their six method tables (`Region_table`, 0x802ACA28-0x802ADCE8). The constructors no longer set the table by hand.
  The constructor of `CRegion` has no separate copy in retail: its body stands behind the class under `#pragma interface "region_parts"`. INFERRED: that `CSplitRegion` derives from `CBoxRegion` (its `Setup` calls the one of `CBoxRegion`).
