---
unit: game/enemies_world_combat_tail
symbol: enemies_world_combat_tail (0x801FEF00-0x80207978)
status: pending
score: 112/120
updated: 2026-12-24
levers: [volatile-index, inline-setter-constants, stale-prototype, explicit-count-expression]
---

# enemies_world_combat_tail

## Summary

GameCube side of the material manager, shadows, dynamic (skinned) meshes, sorted triangles and THP movies. 112 of 120 functions are
exact in `check.py`. Three more differ there only in the address of the write-gather pipe (see below), five are near matches.

## Attempts

- 2026-12-24: 43 → 108 of 120 (`check.py`). `verify_unit.py game/enemies_world_combat_tail` gives `OK` for 79 functions. In the four others that
  were compared word by word, only the write-gather pipe and the offsets into our own `.rodata` differ (`splits.txt` gives this unit no `.rodata` yet).
  Nothing was linked. `tools/match/constants.py`: 3 differences left, all the same address written as `lbl_8031ED80` + offset.

- 2026-12-24: 108 → 112. The four skinning functions are exact: C++ with asm blocks, 2 of 15, 70 of 165, 130 of 251 and 205 of 331 asm instructions.
  Rounds (instructions different for `fn_80203244` / `fn_802034D8` / `fn_802038C4`): all in one function 32 / 55 / 56; inline helpers and `"memory"`
  left out of the clobbers 43 / 56 / 54; `to = work` as a second variable 13 / 13 / 18; the morph weights as a local reference 11 / 11 / 16; one
  variable `points` for both asm blocks 0 / 0 / 6; `r19` left out of the last clobber list of `fn_802038C4` 0. SN's assembler does not know `mtgqr`
  and then fails without a message: write `mtspr 918` and `mtspr 919`.
  The loops of the blocks are `bc 17,0` (word 0x4220....): SN's assembler ignores the hint of `bdnz-` and gives 0x4200. `check.py` does not show
  this difference, `verify_unit.py --symbol` does. All four are `OK` there now. Also 0.01745329238f in `fn_80201714` (was one bit too small).

## Blockers

Expected to be right after the link: `fn_80200D58` (13), `fn_8020492C` (15), `fn_8020779C` (21). Every difference is `GXWGFifo`, which
`ldscript.ld` puts at 0xCC008000 (retail shows `lis -13311` / `-32768`). `GC_Font` uses the same form.

Near matches (instructions different, what differs, what was tried, best idea):

- `fn_80202C7C` Render (2 of 355): `addi r21,r29,720` (`lights = &self->lights`) must come two instructions later, after `addi r8,r29,988`
  in the copy of `world`. Tried: `lights` after the copy (10), after `Translate` (10), offset through a reference or pointer (49). Idea: another
  inline form of `Matrix::Translate`, so that the address of `offset` is made earlier.
- `fn_802054EC` (2 of 115): `addi r3` of the format text one place too early before a `printf`. Six forms tried. Idea: a debug wrapper.
- `fn_80205AFC` THPPlayerOpen (4 of 274): order of the stores that reset the player. Hill climbing over the order gives 2 at best with: readIndex,
  currentOffset, readFrames, readSize, decodeIndex, audioDecodeIndex, audioOutputIndex, preFetchState, audioState, isLoop, textureFrame, open,
  volume, targetVolume, dvdError, rampCount. Retail stores 208, 168, 188, 344, 160, 200, 184, 192, 172, 180, 384, 388, 164, 165, 166, 196.
- `fn_80200B78` SetMaterialAlpha (4 to 7 of 63): `f12`/`f13` are swapped between 160.0f and the converted value. The same inline `ApplyAlpha` stands
  twice in `fn_801FFBF0`, where the present form is right. About 700 orders tried. The call `fn_80013FC4(13, value)` does have the float argument.
- `fn_801FFBF0` DeferredRender of one material (19 of 496): (1) the stack variable `lastForce` takes its -1 from `lastThrough` (`stw r14,124(r1)`); with
  `lastThrough` first the two swap places (25). (2) `lwz r22,32(r29)` (`lastTimer`) comes after the load of the method offset. Tried all orders of
  the four assignments before `ActivateMaterial`, and `client->time` / `client->timer` as arguments. Idea: `lastForce` tested first with other uses.

Assembly (exact since 2026-12-24): `fn_80203208`, `fn_80203244`, `fn_802034D8`, `fn_802038C4`. **Decision:** approved on 2026-12-24 by the
coordinating session under the delegated authority, for exactly these four functions. The request:

1. Levers tested: none can apply. `fn_80203208` is `mtgqr 6` / `mtgqr 7`, a privileged register write that the compiler never makes, and it
   uses `r8` and `r10` without setting them first. The other three have quantized `psq_lu` / `psq_st` with these registers and `ps_madds` over `f0`-`f31`, in blocks
   inside code with a compiled prologue. The paired-single `matrix4` product that the compiler does emit uses only GQR0. Without the exception the
   functions stay empty: 14/15, 164/165, 250/251, 330/331 instructions different.
2. Earlier approvals of the same kind (`docs/asm-exceptions.md`): the paired-single code in `x_math` (`x_sqrt__Ff`, `x_asin__Ff`, `x_1oversqrt__Ff`) and
   `fn_8021929C` / `fn_802192F0`. Like those, the instructions prove assembly. Unlike those, the blocks are long.
3. Purpose: the vertex skinning of animated meshes. `fn_80203208` sets the fixed-point formats; the others move and rotate the vertices that have one,
   two and three bones. They run for each animated character. The assembly would be the original algorithm, not a guess. A port must replace all four
   with plain C++ loops.

## Findings to reuse

- An early `return` for the failure case, in place of nested `if`s, moved the last argument move (`fn_80200958`, 2 → 0).
- Wrong prototype: a float in `f1` with no visible use was an argument that the callee ignores or that our declaration left out. Compare with the definition.
- `count - savedCount[level]` written out in each loop test gives other registers than the same text in an inline function (`fn_8020492C`, 143 → 99).
- A setter inline with several `int` parameters shares one zero register between `stb` and `stw` (`fn_80202C7C`, 57 → 8).
- `(uint)` before `u8 * float` gives the conversion without `xoris` (`fn_8020492C`).
- `volatile int isValid` keeps the ring-buffer loops of THP forward with an index (`fn_80206078`, `fn_80206508`).
- `const float x = K;` declared early gives an early `lis` and a late `lfs` (`fn_80200D58`).
- `struct TevKColor { GXColor value; }` built from a literal gives `li r0,-1; stw` for each call (`fn_80207100`, `fn_802072B0`).
- An element taken by reference (`MeshChunk& chunk = chunks[i]`) changes the order of the pointer sums (`CDynamicMeshResource::Load`).

## Sources

- `src/game/camera_behavior_follow.cpp`, `fn_80216BA4`: sister function of `SetTarget` (`edges[5]`, division by 2.0f).
