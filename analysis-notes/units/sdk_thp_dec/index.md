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
- 2026-12-22: stopped on request at 15/19 committed. Open: `fn_8021DA40`, `fn_8021F4EC`, `fn_8021FB68`, `fn_80220210`.
  - `fn_8021F4EC` is exact (415/415) in an **uncommitted** candidate, but 375 of its 415 instructions are asm: `DecodeSymbol`, an inline
    asm helper (160), and 215 in the function (receive code, loop set-up, whole AC loop body). Most are ordinary integer instructions, which the
    SDK group approval does not cover, so it needs the owner's approval first. See "Huffman functions" below.
  - `fn_8021FB68`: best 106 of 426 differ, right length, register numbers only. `fn_80220210` was not built in that form. It is the same
    code with the V tables, the third DC predictor, and `subf.` for `subfc.` at instruction 175.
  - Stand-in check: this unit, `sdk_thp_audio` and `particle_effects_simulation` have no stand-in functions. `fn_80220E60` is empty in retail.
  - Lint: 2 blocking to fix before promotion (empty `else if (status == 0xD8)` branch in `fn_802193F0`; `(u16*)(workArea + 257)`), 13 `goto`
    reviews in `fn_802193F0`, 965 placeholder-name reviews.

## Huffman functions

**Signs of assembly in retail:** a dead `li r0,20` and `li r11,20; li r11,5`; `lwzu` steps through the file; `andi. r29,r30,15` in
`fn_8021F4EC` where our compiles give `clrlwi.`; `subfc.` in U against `subf.` in V for the same step. These prove some asm, not that the
whole function was asm.

**What made `fn_8021F4EC` exact** (instructions that differ, of 415):

| Step | Differ |
|---|---:|
| decoder and receive code in asm, rest in C | 128 |
| sign extension, table lookup and store in asm too | 73 |
| `cnt`, `lengths`, `currByte` set up in asm; `andi.`/`srawi`/`beq` in one asm block | 36 |
| `k = 1` and the `jpegNaturalOrder` address in the same set-up block | 0 |

Clue for each step: a "temporary" that always sits in the register of an asm variable (here `offset`, `limit`) is that variable.

**`fn_8021FB68`, tried without success:** the same asm tail (best 111), asm for only part of the tail (120), `symbol` passed into the
decoder (127), one-return and multi-return decoders, DC and AC results in one or two variables, many declaration orders. The allocator
model below gives retail's registers only if the decoder result is one variable over both calls and the tail stays in C. No source
tried gives that: the copy of a helper's return value always disappears.

## Register allocation model (CodeWarrior)

Inferred from compiled output; it predicted 40 of 40 variants of `fn_8021FB68`. Not checked on other units.

- One register for each variable that asm writes.
- Graph colouring. Variables with fewer than 29 neighbours are removed in index order and coloured in the opposite order: expression
  temporaries first, then locals of inlined helpers, then the caller's locals. A crowded variable is coloured before them.
- Register order: `r0` (not for a base address), `r3`-`r12`, saved registers in use, then new ones from `r31` down.
- `x = Helper()` leaves no variable `x`. A literal `r0` in asm keeps the compiler from using `r0`: name an operand instead.
- `zeros = __cntlzw(...)` moves the value from the temporaries to the locals, so its register changes.
