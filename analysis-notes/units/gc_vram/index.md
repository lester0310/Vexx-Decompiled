---
unit: game/GC_VRAM
symbol: fn_8000CAA4 (0x8000CAA4-0x8000D37C)
status: matched
score: 17/17 functions
updated: 2026-12-22
levers: [loop-weighted-refs]
---

# GC_VRAM

GameCube texture memory: registers bitmaps and loads them as GX textures.

## Attempts

- 2026-12-22: split from `platform_gc_video_vram_suite` (see `gc_video`). 16/17 from a rewrite of the retail code.
- 2026-12-22: `fn_8000CB58` 253/261, right size and order. Only three saved registers rotate: retail has palette format
  r28, texture format r27, `pTlut` r26; ours has r26, r28, r27.
  - Priorities (refs, length): pTexture 502, texture format 3/116 = 258, pTlut 2/82 = 243, palette format 3/138 = 217.
    Retail needs the palette format between 258 and 502. `update_equiv_regs` doubles the length of a register whose first
    assignment has a constant `REG_EQUAL` note; undoubled (3/69) it would be 434, which fits.
  - `cse` adds that note to every constant assignment to a register. Ruled out (about 190 shapes): types u8/s8/u16/s16/
    u32/enum, function scope, inline helper by value, reference or pointer, ternary, switch, if/else, a bool in
    between, a default in another variable. `do { } while (0)` gives refs 5 and r29 (too high), and is not allowed.
- 2026-12-22: `fn_8000CB58` again, about 15,000 generated forms (types, declaration order, conditional shapes, named arguments, variables shared
  with the other branch): none changes the three-register rotation to retail's r28/r27/r26.
- 2026-12-22: `fn_8000CB58` again, about 4,700 forms, none exact. New facts:
  - `update_equiv_regs` in `local-alloc.c` doubles the length at the first assignment (in instruction order) with a constant note. An
    assignment without a note, or with another kind of target, marks the register first and prevents it.
  - A `switch` with its own `colors = 1` for each format and no initial value gives retail's registers (r28/r27/r26), because the variable
    then has four references. But the `li r28,1` moves into the case, so the function is 262 instructions (0.9790).
  - Of 1,008 forms of the two tests, only an initial `colors = 1` gives retail's instructions, and always with r26/r28/r27. `cse` removes a
    repeated `colors = 1`, so the fourth reference is lost.
  - Ruled out: both formats in one struct (register pair: r30/r31), a one-member struct, helper functions with early returns or a switch.
- 2026-12-22: `fn_8000CB58` again, about 450 forms, none exact. New facts:
  - Compiler flags are not the cause: 18 single flags tried in a scratch build (`-mps-float` included), none changes the rotation.
  - A palette format narrowed from an `int` (`u8`, `u16`, `s8`) gives retail's registers, because the copy has no constant note, but it leaves a
    `clrlwi` or `mr` that retail does not have. A `bool`-sized copy folds away and the rotation is back.
  - The priorities fit retail in three cases only: a fourth reference that disappears after global allocation, no constant note on the first
    assignment, or about 9-13 more instructions between `format = 9` and `colors = 1` when `flow` measures lengths. For the third, 40 lookup
    forms (reference, pointer, copy, bool, named value) leave the lengths at 138/116/82 or make them worse.
  - Out-parameter helpers (312 forms: pointer or reference, both formats or one) do not help either.
- 2026-12-22: `fn_8000CB58` solved as a trial, outside the project rules (the source is unchanged; the project owner decides). Two forms are exact,
  17/17 and DOL SHA-1 OK:
  - No asm: `do { ... } while (0)` around the test that sets `colors = 2`, and a second one around the last mipmap block
    (`if (pBitmap->GetNMips() > 1) { ... }`). References inside a loop count twice, so `colors` gets 4 (579) and `pTexture` 7 (585), and the order is
    retail's r29/r28/r27/r26. The second wrapper can also hold only the last `GXInitTexObjLOD` or the last `GXInitTexObj`. One wrapper alone is
    not enough. It suggests macros in the original, but their names and exact extent are unknown. `lint_fakes.py` blocks this form.
  - Asm: `__asm__("li %0,1" : "=r"(colors))` for the first assignment. The value is then not a known constant, so its length is not doubled. It
    confirms the diagnosis, but nothing in retail points to asm here. Register pins and empty constraints do not match.
  - Any promotion of this unit also needs a `GC_VRAM.o` entry in `tools/sym_fixups.json`: `UNREF__FRCQ25x_std84vector_` ->
    `UNREF<>__FRCQ25x_std84vector<>`. Without it the link fails with code 99 and no message, and the old `main.dol` stays.
- 2026-12-22: 17/17, promoted (DOL SHA-1 OK, 0 asm). The project owner accepted the two `do { } while (0)` blocks in `fn_8000CB58`; a comment in the
  source explains them. `lint_fakes.py` still reports `do-while-0` for this unit, on purpose. Replace the blocks if the real macros are found.
- 2026-12-22: tried the lever that matched `fn_801231F8` (`collision_cylinder_damage_bridge`) on `fn_8000CB58` without the two loops: named
  constants for 1, 2, 9, 8 and 0.0f, const or not, at function or block scope, and named compared values. 44 forms, none changes the
  r26/r28/r27 rotation, so the exception stays. Reason: that lever moves the load of a pooled float inside one block, which
  changes a live range by one instruction in `local-alloc`. Here the values are small integers without a load, they live across calls, so
  `global-alloc` orders them, and `colors` needs about twice its priority (217, and it must pass 258).
- 2026-12-22: recheck: plain blocks instead of the loops give 8 differences of 261. The exception stays.
