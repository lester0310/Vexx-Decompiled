---
unit: game/fn_8015b634
symbol: fn_8015B634
status: matched
score: 386/386
updated: 2026-12-23
levers: [real class layout, Ease(from, to, t) by value, bool accessor with a flag, slot reference, const start values, -mps-float, own rodata]
---

# fn_8015B634

## Summary

`CHealthMeter::Render()` (name suggested by the PS2 build). Draws the backdrop, up to six health wedges, the number of lives, and the
orbiting marker with its trail. `verify_unit.py` gives 386/386. The full DOL gate was not run in the night worktree: it is pending.

## Attempts

- 2026-12-23: baseline of the old draft: `FAIL size 1496/1544`. Besides the wrong frame it had three errors in meaning: the flash alpha is used for
  the **first** wedge (`i == 0`), not for the others; `SetColor` takes the sprite, not the address of its pointer; the number of lives fades in from
  0 to 1, not from 0 to 0.
- 2026-12-23: rewritten from the retail and PS2 code with the class layout of `fn_8015abe8` and the `Smooth`/`Ease` helpers of `fn_8015e43c`, with
  `-mps-float` (frame 304 = 13 saved FPRs x 16 bytes) and its own `.rodata` 0x802752B8-0x80275300. `FAIL size 1540/1544`: the color was passed as a
  temporary. A named `color tint(...)` gives retail's copy; then only the wedge loop and one `lis` differed (357/386 instructions equal, by a sequence
  match of the disassembly, not `verify_unit.py`).
- 2026-12-23: shapes for the wedge loop (same sequence match): `m_slots[i]` at each use 357; `const vector2& offset = m_slots[i].m_offset` 362;
  a `vector2` copy 330; a wrapper struct with `operator[]` 323; `const CSlot& slot = m_slots[i]` 382, and also 382 through an accessor that returns
  a reference or a pointer.
- 2026-12-23: the last `lis` (0.45f, retail loads its address before the first cosine call): `const float fromX/fromY` before the targets gives 384, which
  is everything (the other two are branch hints that objdump prints differently in an unlinked object). The same without `const`, or after the
  targets, falls to 367.
- 2026-12-23: constants. `verify_unit.py` printed 329/386 while one `.rodata` word was one bit off: retail 0x3D919CE1, but `0.0711f` is 0x3D919CE0. The product
  `0.79f * 0.09f` gives the retail word (0.79 is the scale of the meter), and `0.79f * 0.12f` gives the word for 0.0948. → `OK fn_8015B634 386/386`,
  `.rodata` equal in size (0x48) and content, `asmcheck.py` 0, `lint_fakes.py` 0 blocking and 1 review finding (`pad0`).

## New levers

The mechanisms are inferred from the output of the variants, not read from RTL dumps.

- **Symptom:** retail computes `mulli rN,i,12; addi rN,rN,156`, then `add r9,self,rN` for some members and `lfsx f1,self,rN` for another; ours hoists
  `self+160` and `self+164` out of the loop. **Mechanism:** a member read through `array[i].member` adds the member offset to the base first; a reference to
  the element adds the array offset to the index first. **Template:** `const CSlot& slot = self->m_slots[i];` and use `slot.member`. Measured 357 → 382 of 386.
- **Symptom:** retail puts the `lis` of a constant in a saved register before a call and loads it after the call. **Mechanism:** a `const float` local that is
  declared before the call fixes the address there; a plain `float` loads the value there. **Template:** `const float fromY = 0.45f;` before the
  calls. Measured 382 → 384 (exact) of 386; without `const` 367.
- **Symptom:** a retail float constant is one bit away from the short decimal. **Mechanism:** the source had a product of two literals, folded in single
  precision. **Template:** `0.79f * 0.09f` instead of `0.0711f`. Try factors that the class already uses.

## Blockers

- None for the unit. The DOL gate is pending.

## Sources

- Matched siblings: `src/game/fn_8015abe8.cpp` (layout), `src/game/fn_8015e43c.cpp` (helpers), `src/game/fn_8015d264.cpp`.
- PS2 `Render__12CHealthMeterFv` at 0x14AA40 (`tools/names/ps2_disasm.py`).
