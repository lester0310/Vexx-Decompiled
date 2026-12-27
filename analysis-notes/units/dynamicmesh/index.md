---
unit: game/enemies_world_combat_tail
symbol: enemies_world_combat_tail (0x802020CC-0x80204170)
status: near-match (code and .rodata exact, vtable blocks the link)
score: 18/18
updated: 2026-12-24
levers: [volatile-index, inline-setter-constants, stale-prototype, explicit-count-expression]
---

# enemies_world_combat_tail

## Summary

GameCube side of the material manager, shadows, dynamic (skinned) meshes, sorted triangles and THP movies. 115 of 120 functions are
exact in `check.py`. Three more differ there only in the address of the write-gather pipe (see below), two are near matches.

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

- 2026-12-24: 112 → 115. `fn_80205AFC`: `targetVolume = volume = 127.0f` with the other stores in the natural order. `fn_80200B78`: body written out
  with an early return instead of the inline `ApplyAlpha`. `fn_80202C7C`: no local `lights`, `&self->lights` at each use.
  `constants.py`: 5 differences left, all of them one address written as `lbl_8031ED80` + offset.

- 2026-12-24: built-ins tried in `fn_80203244` in place of the asm blocks: 61 at best with one block replaced, 148 with all three. Asm kept.
- 2026-12-26: The file owns its early variables (0x802A7F90-0x802A7FA0). Its tables (or those of its neighbours) sit in table units, because the link order has all early data before the tables. `verify_unit.py --all`: 18 of 18 functions exact.
- 2026-12-26: writes the method table of `CDynamicMeshResourceBase` too (0x802D2320, 32 bytes), with a named `#pragma interface` around the class. Its destructor stands in `engine_level_runtime_tail`.
- 2026-12-26: the project owner confirmed the assembly of the four skinning functions as final. ObjDiff gave three of them 99.9% although the bytes are the same: the loops end in `bc 17,0`, whose hint reads as `+` or `-` by the direction of
  the jump, and our object had no distance there before linking (12 branches). `symfix.py` now fills it in; the relocations stay and `main.dol` is the same. Report: 10,710 to 10,713 functions, all functions of our source. `verify_unit.py` 18/18 as before.

## Blockers

Expected to be right after the link: `fn_80200D58` (13), `fn_8020492C` (15), `fn_8020779C` (21). Every difference is `GXWGFifo`, which
`ldscript.ld` puts at 0xCC008000 (retail shows `lis -13311` / `-32768`). `GC_Font` uses the same form.

Near matches (instructions different, what differs, what was tried, best idea):

- `fn_802054EC` (2 of 115): `addi r3` of the format text one place too early before a `printf`. Six forms tried. Idea: a debug wrapper.
- `fn_801FFBF0` DeferredRender of one material (19 of 496): (1) the stack variable `lastForce` takes its -1 from `lastThrough` (`stw r14,124(r1)`); with
  `lastThrough` first the two swap places (25). (2) `lwz r22,32(r29)` (`lastTimer`) comes after the load of the method offset. Tried all orders of
  the four assignments before `ActivateMaterial`, and `client->time` / `client->timer` as arguments. Idea: `lastForce` tested first with other uses.
  Also tried: `lastTime = client->time` / `lastTimer = client->timer` as arguments of `ActivateMaterial` (22), `lastForce = lastThrough = -1` (25),
  `lastForce = lastThrough` (25), `lastThrough = lastForce` in both ways (19).
- `fn_802054EC`, also tried: both getters called in the argument list, only the rate there, `double rate` (all 2).

Assembly (exact since 2026-12-24): `fn_80203208`, `fn_80203244`, `fn_802034D8`, `fn_802038C4`. **Decision:** approved on 2026-12-24 by the
coordinating session under the delegated authority, for exactly these four functions. The request:

1. Levers tested. `fn_80203208` writes GQR6 and GQR7 (`mtspr`): no C++ form and no built-in. For the other three the first request said that no
   lever can apply; that was wrong, because the compiler has `__builtin_ps_*` and `__builtin_psq_*`. Measured afterwards on `fn_80203244` (of 165): empty
   164; vertex block with built-ins and morph blocks in asm 65, 65 and 61; no asm at all 148; asm blocks 0. The operations are right, but the registers
   are `f0`-`f13` and not `f24`-`f31`, and `psq_l` / `psq_lu` never get a displacement (always `addi` and `0(rX)`). Details: `docs/asm-exceptions.md`.
   Evidence for assembly: the fixed registers `r14`-`r20` and `f0`-`f31`, with the same roles in all three functions. Empty bodies in the others: 250/251, 330/331.
2. Earlier approvals of the same kind (`docs/asm-exceptions.md`): the paired-single code in `x_math` (`x_sqrt__Ff`, `x_asin__Ff`, `x_1oversqrt__Ff`) and
   `fn_8021929C` / `fn_802192F0`. Like `x_math`, the fixed registers point to assembly, not the instructions alone. Unlike those, the blocks are long.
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

- 2026-12-24: split into six units by the strings of the shared headers: `ps2_material_and_shadow_managers` (34/36), `ps2_system_install` (7/7), this unit, `ps2_fog_manager` (10/10), `dynamic_mesh_morph_targets` (2/2) and
  `alpha_and_video_managers` (44/47). This unit is now the dynamic mesh, 0x802020CC-0x80204170, 18/18, complete, and owns .rodata 0x80288FF0-0x802891E0. It keeps its name because the approved assembly exceptions are recorded for this file.

- 2026-12-24: NOT promoted. With our object the image differs: undefined `__pure_virtual`, two vtable copies and a separate copy of `~CSkinnedMeshResource` (linkonce, 140 bytes). Next step: make the unit own its vtable data range, or declare the class so that this file does not write the vtable, then promote.
- 2026-12-24 (second pass): 115 to 116 of 120. `fn_802054EC` (MPEG_Load) is exact: `x_printf` returns `int`, not `void`.
  `fn_801FFBF0` stays at 19 of 496: all 24 combinations of declaration order, test order, assignment order and mask order of `lastForce` and `lastThrough`, 24 chained or copied starts, a struct for both, 11 forms of the
  `ActivateMaterial` block. In retail reload takes the -1 for the stack variable `lastForce` from the register of `lastThrough`, so `lastThrough` is set first and still has the higher priority: it needs one more use.
- 2026-12-26: `CDynamicMesh` and `CDynamicMeshResource` are real classes on `CDynamicMeshBase` (`dynamic_mesh.hpp`), 18/18, own method tables (0x802D2178, 0x802D2300). The approved assembly did not change.
  Compiler facts: `Load` returns nothing (8 bytes too long with a value); an inline member of a class without `#pragma interface` is written out, so `ResourceOf` is a free function.

## Link state and split plan (2026-12-24)

- The 17 extra functions and 10 virtual tables are gone (`#pragma interface` in the types header). The order of the functions equals retail.
- The constants equal retail except one: in `fn_80200D58` -0.9999995f must come after 0, 4 and 1 (0x80288EB8). It is not fixed here because that body belongs to another task. Tried: the literal
  in the call in place of `const float depth` puts more instructions wrong (13 to 26).
- Not split and not linked yet; no image check. The runs of "x_debug.hpp" strings show the original files. Plan (code; own `.rodata`):
  1. material manager 0x801FEF00-0x80200C80; 0x80288CE0-0x80288E30 (blocked by `fn_801FFBF0`)
  2. shadow manager 0x80200C80-0x80201EE8; 0x80288EA0-0x80288F54 (that length is not a multiple of 8: check the alignment)
  3. system start 0x80201EE8-0x802020CC; 0x80288FC4-0x80288FEC
  4. dynamic mesh 0x802020CC-0x80204170; 0x80289060-0x802891DC
  5. fog 0x80204170-0x802046AC; 0x80289228-0x80289250
  6. morph targets 0x802046AC-0x8020492C; 0x80289298-0x80289300
  7. sorted triangles 0x8020492C-0x80204DF8; 0x80289370-0x80289378
  8. streaming video and GC_MPEG 0x80204DF8-0x802059C8; 0x802893C0-0x80289694 (blocked by `fn_802054EC`; may be two files, cut at 0x8020542C / 0x80289508)
  9. THP player 0x802059C8-0x80207100; 0x80289698-0x802896B8
  10. THP drawing 0x80207100-0x80207978; 0x802896B8-0x802896E0
  Parts 2, 7 and 10 have functions that differ only in the address of `GXWGFifo`; the link should resolve it.
  The exact cuts of the code between 2/3 and 3/4 are INFERRED: no constant proves them.

The source file was `enemies_world_combat_tail.cpp` until 2026-12-26; it is `DynamicMesh.cpp` now.
