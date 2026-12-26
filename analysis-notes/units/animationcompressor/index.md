---
unit: game/skeleton_stream
symbol: fn_800F94A4
status: matched
score: 3/3
updated: 2026-12-23
levers: [variables-shared-between-switch-cases, save-position-then-skip, one-variable-for-two-loops, order-of-two-masks]
---

# skeleton_stream

## Summary

Decompression of animation blocks: `fn_800F9464` (GetBlockRotationBufferSize), `fn_800F94A4` (AnimationCompressor::DecompressS16) and `fn_800F9750` (AnimationCompressor::DecompressBlock).
All three are exact and the unit is `Matching`. `fn_800F94A4` has one inferred piece, approved by the project owner: see "Exception".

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
- 2026-12-23: `fn_800F94A4` 171/171, `fn_800F9750` 373/373, `fn_800F9464` 16/16 (`verify_unit.py`), `asmcheck.py` 0, `lint_fakes.py` 0, DOL SHA-1 OK in a test build with `Matching`. Then set back to `NonMatching`.
  - Loops with one index that counts up, as in the PS2 code: same result as the countdown by hand. The compiler turns the loop round.
  - `low` before `sign`: 158 → 165. `change` declared once for both loops: the first loop is right.
  - `read` keeps the position, skips, and only then shifts and masks: `int value = peek(bits); int shift = position; skip(bits); return value >> shift & ~(-1 << bits);` → 171.
    Check: the same text as a separate function gives all 50 instructions of retail `fn_80245BF4` (`short Read(int bits)`, a stub in `engine_camera_mesh_transform_suite`).
  - `.rodata` is 0x8026AA48-0x8026AA58. The tags from 0x8026AA58 on are read by `skeleton`, and nothing reads 0x8026AA30-0x8026AA48.

- 2026-12-23: `skipAny` in place of the ignored peek, promoted to `Matching`. `verify_unit.py` 3/3, `asmcheck.py` 0, `lint_fakes.py` 0, DOL SHA-1 OK.

## Exception: the piece between the test and the skip

**Decision, 2026-12-23: the project owner approved form 1**, for this unit only. It is also listed in `AGENTS.md`.

After the test "are the next 4 bits 0?", the function skips these 4 bits. Retail copies the position to another register there (`mr r7,r0`). This needs a label between the test and the skip that is gone
later, so the original had something there that left no other instruction. The PS2 code does not show it. Two forms are exact (all three functions):

1. **A skip function that first steps over whole bytes**, used here only: `void skipAny(int bits) { while (bits >= 8) { ++at; remaining -= 8; bits -= 8; } skip(bits); }`. It is correct for any number of bits. For 4 the loop does nothing.
2. **A peek with an ignored result** before `skip(4)`. It does nothing. It was in the source before the decision.

Measured without them, in the same source: only `skip(4)` 170 instructions; `read4()` ignored 175; `read(4)` ignored 180; result of `read4()` or `peek4()` in an unused variable 175; `skip` with a test for 0 bits 170,
with a test of the remaining bits 172; test by an inline `bool` function 170 (or 174 when negated); `switch` on the 4 bits 170; test for `<= 0` or `< 1` 170; two tests of one variable 170.

Effect on a port: none. Both forms can be replaced by `skip(4)`.

Earlier approvals of the same kind: `GC_Input` (`ReportPadError`, an empty call), `HandleFootSphereCollision` (a block that never runs, behind `MATCHING_BUILD`), `light_manager` (an unused counter), `GC_Engine` (two stand-in functions).

## Sources

- PS2: `python3 tools/names/ps2_disasm.py DecompressBlock__19AnimationCompressor` (also `DecompressS16__19AnimationCompressor`).
- Mechanism: playbook, "Variables shared between the cases of a switch".

The source file was `skeleton_stream.cpp` until 2026-12-26; it is `AnimationCompressor.cpp` now.
