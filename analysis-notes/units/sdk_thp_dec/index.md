---
unit: game/sdk_thp_dec
symbol: fn_802193F0
status: matched
score: 19/19
updated: 2026-12-23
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
- 2026-12-22 (second session): **16/19, `fn_8021DA40` exact** (1707/1707), `fn_8021A52C` and `fn_8021BFB4` still exact. DOL SHA-1 OK.
  - The luma and chroma blocks use **separate helpers**, `InverseDCTTopLuma` and `InverseDCTTopChroma`. The code is the same; luma takes the block
    index and declares `work` before `in`. A wrapper does not work (the compiler does not inline the second level). That the original
    had two copies is inferred from the registers.
  - The rest: base, width, `x`, table in that order; `fileInfo` used directly for the tables; plain `width / 2` and `width / 16`;
    `currMCU` read into `x`; one `info` pointer re-read for the test and again for the `cnt` line. No block-local `cnt` in the siblings.
  - **Two older data errors fixed**, which opcode comparison alone did not show: `idctQuant` lacked `aligned(32)` (every later variable was 0x1C
    too low), and the `aanScaleFactor` constants need an `f` suffix (retail holds doubles rounded to float). `verify_unit` failed on both.
  - `verify_unit --symbol` is OK for all 16 functions. Lint: `(u16*)&workArea[257]` fixes one finding; the empty `0xD8` branch now
    has `status = 0;` (exact, leaves no instruction, so it is a guess); `status != 0xD8` differs in 2 instructions, `continue` in 1. Lint: 0 blocking.
- 2026-12-22 (second session), Huffman functions, all in scratch files:
  - **No asm at all** (`fn_8021F4EC`, one inline decoder and one inline receive helper, `__rlwnm`, `__cntlzw`, `__dcbz`): 438 instructions
    for retail's 415, 4 in the right place, 124 opcodes align. With shifts for `__rlwnm`: 471 and 174. Not tested for correct decoding.
  - `lwzu`, `rlwimi`, `rlwnm`, `cntlzw`, `dcbz` do come from C++, so they prove nothing. These do not: the dead `li r0,20` (5 forms, never
    kept), `subfc.` (9 forms: `subf.` or a compare; only a cut-off 64-bit subtraction gives it), `andi.` with 15 (10 forms, always `clrlwi`).
  - `fn_8021FB68` has `subfc.` in its first receive block and `subf.` in its second; `fn_80220210` has `subf.` in both.
  - Written as three whole `asm` functions (415, 426, 426 instructions) all three are exact, with the same relocations as retail.
    Requested on 2026-12-22, approved on 2026-12-23 (next bullet). A scratch build with them passes `verify_unit --all`, 19/19
    (`analysis-notes/runs/2026-12-22-huffman-asm-unapproved.cpp`, git-ignored).
- 2026-12-23: **19/19, promoted.** The owner approved the three Huffman functions as whole `asm` functions ("Approved, but document them to double
  check them later"). The double check is **open**: [`2026-12-23-huffman-asm-review.md`](2026-12-23-huffman-asm-review.md).
- 2026-12-26: `.sdata2` 0x80321528-0x80321548: the constants 0.5 and 3 of `sqrtf` and `sqrt` in math.h, now from the inline functions in `sdk_math.hpp`. CodeWarrior writes the `static const` locals of an unused inline function into each file that includes it. Data only; `main.dol` OK.

## Huffman functions

**Signs of assembly in retail:** a dead `li r0,20` and `li r11,20; li r11,5`; `andi. r29,r30,15` in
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
