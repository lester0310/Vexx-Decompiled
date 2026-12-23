---
unit: game/actor_skeletal_anim_tail_suite
symbol: fn_800FA248
status: pending
score: 95/195
updated: 2026-12-22
levers: []
---

# actor_skeletal_anim_tail_suite

## Summary

After the mesh split, recovered the mesh part setter, zero initializer, address getters, blink state and scalar accessors. Unnamed signatures are provisional.

## Attempts

- 2026-12-22: Stock ProDG verify_unit.py --all 11/195 exact.
- 2026-12-22: 83/195 by verify_unit, built with -mps-float (retail reserves 8 extra bytes per saved FPR). About 14 more match in every instruction but address their floats through this object's `.rodata`; they need the unit to own the retail constants. The range holds about a dozen original files (screen flash and shake, spring manager and system, text message, video actor, water actor, widget, alpha manager, skeleton stream, animation timer, geometry, mesh), so splitting by file is the route to promotion.
- 2026-12-22: The PS2 build gives the store order of constructors and Initialize functions, including stores that a later store makes dead. Writing those dead stores too gave exact matches (CSpringManager::Initialize): flow.c removes them, but they change the order of the rest.
- 2026-12-22: Resource handles are counted classes passed by value; the callee destroys the argument, so the caller shows only the copy (fn_800FA5FC, fn_800FA6AC, fn_800FB650).
- 2026-12-22: Near: fn_800F3798 (one extra copy of the next sibling), fn_800F388C (retail keeps the vector address and does not fold +700 into the loads), fn_800F9464 (operand order of the last mullw), fn_800FB484 (needs a real constructor for the array loop).
- 2026-12-22: 95/195 by verify_unit (124 match in every instruction, the other 29 only address their floats through this object's `.rodata`). CWidget is now mostly written. Levers: `bool in(mask) { return (state & mask) != 0; }` keeps the flag word in a register across two tests where the int form does not; an iterator with `get()` and `operator!=` methods keeps its stack address in a register over the loop (FindFocus*); an iterator struct with `node` gives the extra copy of the next pointer (fn_800F3798); real constructors with trivial array members give the empty countdown loops (CWidget, CAlphaManager, CMesh), renamed through `tools/sym_fixups.json`.
- 2026-12-22: Open near misses: fn_800F1DD0/fn_800F1EDC (retail tests `found` again before the wrap-around loop), fn_800F07F0 (one register for the text id), fn_800F11B8 (the root scale keeps its own address register), fn_800F1674 (self and parent swap r30/r31), fn_800F388C.
- 2026-12-22: 102/195 by `verify_unit`, 135/195 when float `.rodata` addressing is ignored. New: `RenderText`, `RenderSprite`,
  `RenderBackgroundFill`, `LoadSprite`, both `ParseProperty`, `ChangeFocus`, the alpha radix sort, the spring functions and `CTextMessage::~CTextMessage`.
  Levers:
  - A **real global `new T[n]`** marks its result as unaliased (`special_function_p` knows `__builtin_vec_new` and `__nw`), so later loads
    move above stores through it. A declared helper such as `__nwa__FUiPCci(size)` does not. `symfix` renames the call (`fn_800EE864`).
  - When the first store after `p += n` writes offset 0, combine makes `stwux`. Store another field first (`fn_800EE864`).
  - One loop variable that several loops share, one of them with a memory limit, keeps the counter in a general register (`addic.; bne`)
    instead of `ctr` (`fn_800F3A08`).
  - `const char* line = text;` for a loop that advances: two variables that share one register raise the priority of that register (`fn_800F08A0`).
  - The PS2 name of an inlined helper gives its argument order (`DetermineTextPositionX__FfQ27CWidget17ContentLayoutTypePCciffi`).
- 2026-12-22: wrote the screen flash, screen shake, spring simulation, water, skeleton and skeleton stream functions: 108/195 by `verify_unit.py`,
  153/195 when the addresses of float `.rodata` constants are ignored. Still not exact: `fn_800ECABC`, `fn_800EE2F8`, `fn_800EF4FC`, `fn_800F413C`,
  `fn_800F873C`, `fn_800F8950`, `fn_800F8BA8` and the older near misses. Not written: `fn_800F4B08`, `fn_800F5454`, `fn_800F6FA8`, `fn_800F94A4`, `fn_800F9750` and others.
  - A block-local first value (`float pitchBefore`) instead of the outer variable ties the sum to the first operand's register (`fn_800ED738`).
  - A non-`void` return type on `seekForm`/`seekChunk` and on a constructor helper restores the retail argument load order (`fn_800F452C`, `fn_800F7AF0`).
  - Index through an inline `at(i)` that adds inside both branches, not `get()[i]` (`fn_800F8BA8`).
