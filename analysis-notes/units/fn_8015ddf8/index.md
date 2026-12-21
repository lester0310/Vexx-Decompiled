---
unit: game/fn_8015ddf8
symbol: fn_8015DDF8
status: matched
score: 119/119
updated: 2026-12-20
levers: [mps-float, non-const-array-extern-mem-in-struct, reload-cse-field-zero, sched1-reg-dead-order, typed-structs]
---

# fn_8015ddf8

## Summary

`fn_8015DDF8` (476 B, 119 insns). Matches 119/119 in pure ISO C++98 with
`extra_cflags=["-mps-float"]` (0 asm, 0 blocking/0 review lint, no splits or
`sym_fixups.json` changes needed).

## Attempts

- 2026-12-20 (matched 119/119, promoted): pure ISO C++98, 0 asm, 0 lint findings:
  1. Kept `extra_cflags=["-mps-float"]` in `configure.py` (48-byte frame).
  2. Declared `fn_8012FF64` returning `void*` (`sub = (CSprite*)fn_8012FF64(__nw__FUi(sizeof(CSprite)), 1)`).
  3. Declared `lbl_80275794[1]` (`0.0f`) and `lbl_80275798[1]` (`0.01f`) as non-const array externs so `MEM_IN_STRUCT_P` pins their loads after the `m_Sub`/`m_Vtbl`/`m_PulseTimer` struct stores.
  4. Ascending field store order (`m_HideX..m_Field78`) + sibling `fn_8015ce34.cpp` reload-CSE idiom (`showX = showY = 0;` before `fn_80130264(self, self->m_ShowX, self->m_ShowY)`), keeping `m_ShowX`/`m_ShowY` as memory reloads through `local-alloc` and letting post-reload CSE turn them into `fmr f2,f0` / `fmr f1,f10`.
  5. Reordered final zero stores (`m_Field90, m_Field8C, m_FieldC8, m_Field80, m_Field84, m_Field88`) so `REG_DEAD` issues `m_Field84` first.
  6. Typed `CSprite` (real virtual `~CSprite()` / `SetTexture`) and `CHudCounter` / `CGameLayout` structs (0 lint findings).
  7. `verify_unit.py --all` → `OK fn_8015DDF8 119/119`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 119/119).
