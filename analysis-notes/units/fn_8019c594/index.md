---
unit: game/fn_8019c594
symbol: fn_8019C594
status: near-match
score: 101/120
updated: 2026-12-18
levers: [mps-float, duplicated-tail-for-loop-hoist, inline-container-methods, literal-floats-rodata-split]
---

# fn_8019C594

## Summary

RingsGame referee (same class as fn_8019f818): clears `slot.actor` for every
24-byte slot in `self->list`, then for each of `mgr->count` actors does a sphere
sweep straight down (`FindClosestBlockingCollisionFromSphere`, dir (0,-20,0),
r 0.25). If the hit actor's name matches `lbl_802A7B38` it stores the hit's slot
index into `mgr->slots[actor->idx]` and records the actor in the slot. If it
matches `lbl_802A7B3C` it stores the slot of the nearest slot object (XZ
distance). Otherwise it stores -1. Size and control flow are exact (480 bytes).
The only differences left are `.rodata` offsets and register choice in the
nearest-slot branch.

## Attempts

- 2026-12-18: clean rewrite from 456/480 (mostly mismatched) to `verify_unit.py --all` →
  `FAIL fn_8019C594 94/120`, 480/480 bytes, asmcheck 0. What made the difference:
  1. **`-1` written twice** (`else` of the inner strcmp chain and `else` of the
     sweep test). loop.c then sees two `li -1` movables and hoists `-1` into r22,
     and cross-jumping merges the two tails into the single retail store. With
     one `-1` store, loop.c hoists the radius `lis` instead.
  2. **Literal floats** (`0.0f, -20.0f, 0.25f, 100000.0f`) instead of extern
     `lbl_`. They are this unit's own `.rodata` (0x8027D660..0x8027D670, in
     source order). A literal radius stops loop.c from hoisting its `lis`.
  3. `CCollision* pCol = &col; vector3* pDir = &dir;` inside the loop gives the
     hoisted `addi r29,r1,8` / `addi r26,r1,112`. Writing `pDir->x` gives
     `stfs 112(r1)`, and y/z go through r26.
  4. Inline `SlotList::begin()/end()/operator[]`. The first loop is
     `Slot* s = begin(); Slot* e = end(); for (; s != e; ++s)`. The level is
     cached as `char* level = self->level;` in the loop body.
  5. The nearest-slot search is an inline `SlotList::Nearest(const vector3&)`
     used as the right-hand side of `mgr->slots[idx] = Nearest(...)->slot`. The
     left-hand address (`mgr+864`, idx) is evaluated before the inlined loop.
  Tried without effect: reordering the locals in Nearest, a free/Self-member
  form, `int` return, pointer argument, a DistXZ helper, `s++`, no `o` temp, an
  explicit `dst`/`idx` temp (`idx` temp is worse, 91).

- 2026-12-18 (follow-up): the coordinator added the split `.rodata 0x8027D660-0x8027D698`
  and the per-TU string `lbl_8027D670` at the end of the source. `verify_unit.py --all` →
  `FAIL fn_8019C594 101/120 first@0128`. The only remaining difference is register
  choice in the Nearest branch (0x128-0x1a4).
  **Mechanism (traced with `-dl -dg`):** in the last block (`lwz 616(target)`,
  `slwi idx,2`, `stwx`), sched1 puts the `lwz` (insn 345) before the `slwi` (339).
  local-alloc then gives the shorter-lived shifted index r0 and the value r9.
  Because of that, `idx` (pseudo 191) picks up a preference for r0 (`;; 191 preferences: 0 5 7`).
  global.c `find_reg` then keeps `e` (157) off r0/r5/r7 through `regs_someone_prefers`,
  so `e` goes to r4 and the whole branch shifts. Retail has value r0 and shifted r9,
  so idx goes to r5 and e to r0. A slot-array form without the separate `mgr+864` pseudo
  (`*(int*)((char*)mgr + 864 + idx*4)`) does give retail's idx r5 / e r0 / s r10, but it
  folds 864 into `stw r0,864(r9)` and drops the `addi r4,r25,864` (93/120).
  Tried without effect (101): loop forms `s != end()` (488 bytes) or `e` declared
  first; Nearest taking `char* hit` and setting minDist before hp; returning `int`;
  `[0x268/4]`; target assigned separately; temps `t`/`v` for the result;
  `int* slots` temp. Worse: `idx` temp (97), `int&`/`int*` dst (484 bytes).

- 2026-12-20: verified the `local-alloc.c` (`QTY_CMP_PRI`) lock on the 3-insn exit
  block (`lwz 616(target)`, `slwi idx,2`, `stwx`). Because `lwz` has latency 2 and
  `slwi` has latency 1, `sched1` always places `lwz` before `slwi`, making
  `qty_death - qty_birth` = 2 for `slwi` vs 4 for `lwz` (`QTY_CMP_PRI` 10000 vs 5000).
  Both have `pref = GENERAL_REGS`, so `local-alloc` always assigns `slwi` to `r0`
  and `lwz` to `r9`. Tried 20+ additional forms (unsigned index, `volatile` load/store/ptr,
  `RingActor` struct, `SetSlot` inline, `Nearest(CCollision*)`, `NearestSlot` returning
  `int`/`int*`, `do{}while(0)` on `slots`/`idx`/`v`/store, shared `slot`/`idx`, `ptr_add`,
  `arr_cast`, `byte_off`): every `stwx` form stays at 101/120; every `add + stw 864(r9)`
  form (`byte_off`, `ptr_add`, `arr_cast`, `ref_after`) confirms the mechanism by giving
  `slwi=r9`, `lwz=r0`, `e=r0`, `s=r10`, `idx=r5`, `o=r11`, but drops `addi r4,r25,864`
  (93/120). Needs a lever that either makes `slwi` `BASE_REGS` while keeping `stwx r0,r4,r9`,
  or adds a reload-deleted insn separating `slwi` from `stwx`.

## Blockers

- (Resolved by the coordinator 2026-12-18: split 0x8027D660-0x8027D698 plus `lbl_8027D670` string.) Original note: `.rodata` ownership needs the split line
  `.rodata start:0x8027D660 end:0x8027D670` under `game/fn_8019c594.cpp`. The
  retail bytes there are 0, -20, 0.25, 100000. 0x8027D670 starts the string
  "Blocking on an sync load…", which belongs to another unit. symbols.txt gives
  `lbl_8027D66C` size 0x2C, which is wrong: it should be 0x4. That accounts for
  3 mismatches (`lfs` offsets 4/8/12).
- Register allocation in the nearest-slot branch (about 23 instructions). Retail has
  hit r11, begin r10, end r0, target r9, slots r4, idx r5. Ours has hit r10,
  begin r11, end r4, target r7, idx r0, slots r3. The instruction sequence is
  the same apart from that and a lis/lwz order swap at 0x128.

## Sources

- src/game/fn_8019f818.cpp (sibling, same class)
- GC source code/NGC_GNU_SRC/NGC/gcc/loop.c `move_movables` threshold (-3 per move)
