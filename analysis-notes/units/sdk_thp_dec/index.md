---
unit: game/sdk_thp_dec
symbol: fn_802193F0
status: open
score: 15/19
updated: 2026-12-22
levers: []
---

# sdk_thp_dec

## Summary

Dolphin SDK THP video decoder, 0x802193F0-0x80220930: baseline JPEG frames to tiled Y, U and V textures. CodeWarrior code,
split from `particle_effects_simulation` on 2026-12-22. Built with GC/1.2.5 (owner's approval of 2026-12-22, this unit only).

| Function | What it does |
|---|---|
| `fn_802193F0` | decodes one frame |
| `fn_80219634` | sets the block buffers up in the work area |
| `fn_80219678`, `fn_802197B4` | frame header, scan header |
| `fn_802198D0` | quantization tables, scaled for the inverse DCT |
| `fn_80219C8C`, `fn_80219E6C`, `fn_80219F5C`, `fn_80219FC4` | Huffman tables: read, code sizes, codes, decoder tables |
| `fn_8021A180` | restart interval |
| `fn_8021A1D4` | aligns the bit stream and picks the tables of each component |
| `fn_8021A420` | all rows of a frame |
| `fn_8021A52C`, `fn_8021BFB4`, `fn_8021DA40` | one row of macroblocks: 512x448, 640x480, any size |
| `fn_8021F4EC`, `fn_8021FB68`, `fn_80220210` | Huffman decoding of a Y, U, V block |
| `fn_802208B8` | set-up of the locked cache buffers and quantization registers |

## Compiler

Same source, instructions that differ from retail:

| Function | GC/1.2.5n | GC/1.2.5 |
|---|---:|---:|
| `fn_802198D0` | 2 | 0 |
| `fn_8021A420` | 10 | 8 |
| `fn_80219C8C` | 20 | 18 |
| `fn_80219634` | 10 | 10 |
| `fn_8021A1D4` | 81 | 81 |

Eight more functions were exact with both. The later exact versions of `fn_80219634` and `fn_8021A420` are source changes.
`fn_8021A52C` and `fn_8021BFB4` end with `addi r1; mtlr r0`, not the 1.2.5 order seen in `sdk_mtx`. With their real bodies
both compilers give retail's epilogue, so they do not contradict 1.2.5.

## Attempts

- 2026-12-22: 11/19 exact. `fn_80219634` needs a `u8` loop index with `&buffer[i * 64]`; `fn_8021A420` needs both saved
  quantization registers in one declaration at function scope.
- 2026-12-22: 15/19 exact (`fn_80219C8C`, `fn_8021A1D4`, `fn_8021A52C`, `fn_8021BFB4`).
  - `fn_80219C8C` 18 -> 0 differing instructions: table class and number in two `u8` locals, `index` built in two steps.
  - `fn_8021A1D4` 48 -> 0: `*(u8*)(code + valPtr + (s32)values)`. Every pointer form (`values[valPtr + code]`, a local pointer,
    an inline helper) gives another order of the additions. The six table numbers are locals.
  - `fn_8021A52C`, `fn_8021BFB4` 1455 -> 0: the inverse DCT is two inline helpers with asm blocks and `register` operands. The
    register that CodeWarrior gives an operand of an inlined helper depends on declaration order and on the **number** of locals,
    parameters and parameter copies in helper and caller. Decisive: parameter copies (`in = source`, `xPos = column`), the
    `QuantTable(info, component)` helper, and a block-local `cnt`.
  - `fn_8021DA40` open, all register numbers. `width / 2` has to be written in the loop: retail hoists it with the loop constants.
    With the shared helpers it differs in 287 instructions. Without `QuantTable` the best is 44 (one work pointer `r10` for `r9`, and
    `r4`/`r3` for `r5`/`r4` in the restart code), but then the other two functions are not exact. Tried without success: more locals,
    other declaration and statement orders, a restart helper, other forms of the size and restart arithmetic.
