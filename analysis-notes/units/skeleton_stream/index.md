---
unit: game/skeleton_stream
symbol: fn_800F94A4
status: open
score: 1/3
updated: 2026-12-23
levers: [variables-shared-between-switch-cases, discarded-peek]
---

# skeleton_stream

## Summary

Decompression of animation blocks. `fn_800F9464` (GetBlockRotationBufferSize) and `fn_800F9750` (AnimationCompressor::DecompressBlock) have the
retail instructions, but the gate fails the second one (367/373) because its two float constants are at another place in `.rodata`.
`fn_800F94A4` (AnimationCompressor::DecompressS16) has the right 171 instructions, with 13 different (158/171).

## Attempts

- 2026-12-23: `fn_800F9750`: all 373 instructions agree, was 37 different. `verify_unit.py` → 367/373: the 6 are the constants, see Blockers.
  - The three samples go in **four variables that all cases share** (`short x, y, z, w;` before the `switch`), named by the component that they
    fill: case 0 fills `y, z, w`, case 1 `x, z, w`, case 2 `x, y, w`, case 3 `x, y, z`. Retail shows it: each component has one register in
    all cases (x r0 or r10, y r10, z r8, w r7). With one variable per array the result was 10 different; with variables inside the cases, 36.
  - The track flags are read through a second pointer (`next = tracks`), which puts `mr r22,r7` in the right place.
- 2026-12-23: `fn_800F94A4` from 170 instructions (65 different) to 171 (12 different when aligned; `verify_unit.py` → 158/171).
  - The inner loop is `while (true)`. `for (;;)` puts the negation block at the head of the loop.
  - Retail copies the position (`mr r7,r0`) after the first peek. We get this only when the 4 bits are **peeked again and ignored** before
    `skip(4)`. This call is inferred. It has no other trace, and the PS2 code does not show it.
  - `BitInStream::read` changes its value in two steps (`value = peek(bits); value = value >> position & mask;`). In one step `change` gets r0.

## Blockers

- `.rodata`: retail uses the bias at 0x8026AA48 and 1.0f at 0x8026AA50. The unit starts at 0x8026AA30, so 0x18 bytes come first: 8 zero bytes, then
  another copy of the same two constants. Ours starts with the bias. After them come the tags `ANIM`, `TYPE`, `VERS`, `DATE`, `HDR`, `SKEL`,
  `BONE`, `STRM`, `BKBY`, `DOF`, 2.0f and 3. So the split takes in constants of code that is not in this unit yet, or of another file.
  `skeleton` and `actor_skeletal_anim_tail_suite` also refer to this range. Settle the owner first, then the start of the split.

- `fn_800F94A4`: retail has `add r0,r27,r3; extsh r27,r0; add r9,r29,r27` in the first loop, ours has `add r3,r27,r3`. The other differences are
  r10 and r11 swapped where the mask is made. The registers of `change` (r3) and of the value from `read` (r9) are right.
- Other forms that came close, all measured in the same way:
  - `change` declared once for both loops, with this `read`: 14 different (`sraw r9,r3,r7`), but the first loop is right.
  - `read` as `int value = mask; value &= peek(bits) >> position;` with one `change`: 172 instructions, 9 different.
  - One function-scope `raw` for the first peek and the inner read: 171 instructions, 11 different (`sraw r3,r9,r0`).
- Next idea: find a body for `read` that keeps `and r9,r9,r4; extsh r3,r9` as two registers with one shared `change`. Print the allocation order
  with `-dg -dl`: `change` must not take r0, and `low` must come after it (retail r12).

## Sources

- PS2: `python3 tools/names/ps2_disasm.py DecompressBlock__19AnimationCompressor` (also `DecompressS16__19AnimationCompressor`).
- Mechanism: playbook, "Variables shared between the cases of a switch".
