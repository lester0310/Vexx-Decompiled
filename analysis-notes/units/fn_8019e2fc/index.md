---
unit: game/fn_8019e2fc
symbol: fn_8019E2FC
status: matched
score: 176/176
updated: 2026-12-18
levers: [extern-symbols, bool-inline-isdead, cross-jump-tail, loop-preheader-slotarr, vtbl-reuse-byte-copy]
---

# fn_8019e2fc

## Summary

`fn_8019E2FC` (704 B, 176 insns). Matches 176/176 in pure ISO C++98 under stock flags
(0 asm, no splits or `sym_fixups.json` changes needed).

## Attempts

- 2026-12-18 (matched 176/176, promoted): pure ISO C++98, 0 asm:
  1. Used extern symbols `lbl_80273C84`, `lbl_8027D8D8`, `lbl_8027D8DC`, and `extern char* _g_JinxedGame`.
  2. Loaded `self+672` (`r30`) and `self+668` (`r31`) before `SetRendered__6CActorFi`, reloaded `self+856` after; inlined `ActorCheck::IsDead()` returning `bool` for the `cror/bns/li r0,1/cmpwi` checks; split `if (r8 != 0) ... else ...` so cross-jumping merges the `FindHistoryItem`/`fn_80043B9C` tail.
  3. Fixed semantic bug in loop tail: stores `0` (`NULL`) to `((SlotArr*)(self + 836))->v[idx]` and loads `idx = *(int*)(act + 1468)` before the virtual call on `r29`.
  4. Loop preheader `if (count > 0) { void* empty = 0; char** acts = (char**)(self + 788); int n = count; do { ... } while (--n != 0); }` with `SlotArr` member array produces exact `li r24,0; addi r27,r28,788; addi r25,r28,836` and `stwx r24,r25,r30`.
  5. Reused `char* vtbl` (`BASE_REGS` → `r9`) for the 1-byte copy `saved[0] = spawned[745]` with `void* level = *(void**)(self + 88)` loaded before the copy.
  6. `verify_unit.py --all` → `OK fn_8019E2FC 176/176`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 176/176).
