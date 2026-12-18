---
unit: game/collision_part_ctor
symbol: collision_part_ctor
status: matched
score: 4/4 fn (fn_80122640 2/2; CPartInfo ctor 23/23; outer ctor 39/39; fn_80122740 25/25)
updated: 2026-12-17
levers: [real-virtual-class-vptr-first, inline-ctor-placement-new-wrapper, per-function-rodata-literal, vtable-fixup]
---

# collision_part_ctor

## Summary

CCollisionPart constructor unit: SetRadius (fn_80122640), CPartInfo ctor,
CCollisionPart(KindType) ctor, and the deleting destructor (fn_80122740).
`lbl_802B1040` is CCollisionPart's vtable (thunk-less gcc 2.95 layout, 8 bytes
per slot): slot 1 = fn_80122740 (dtor), slot 2 = fn_80122640 (SetRadius),
then fn_80153F40 / fn_801227C0 / fn_8012280C. Layout: CGameClassAllocator
empty base 0x00..0x03, CPartInfo m_Info 0x04, m_Radius 0x2C, vptr 0x34.

## Attempts

- 2026-12-17: cand3 promoted to src (score beats baseline). Lever: reference
  retail symbols via standalone `extern "C"` decls + call
  `CGameClassAllocator::operator delete(self)`. fn_80122640 2/2; CPartInfo
  88/92 B; outer ctor 160/156 B; fn_80122740 17/25. Result: open.
- 2026-12-17: **matched 4/4** (all gates: verify_unit, DOL SHA, asmcheck 0).
  Levers, in the order they mattered:
  1. Real `x_std::string` member with inline ctor/dtor (`m_EmptyData`,
     `Delete()`), dtor wrapper calls `self->CCollisionPart::~CCollisionPart()`
     → fn_80122740 25/25.
  2. The outer ctor *inlines* CPartInfo's ctor, and the two copies load
     different 0.0f labels (`lbl_8026E214` / `lbl_8026E218`): inline
     `CPartInfo()` using `vector3::Zero()` (literal `0.0f`, one pool per
     function), out-of-line copies via `extern "C"` wrappers with
     `::new (self) T`. Plain `new (self)` is hidden by
     `CGameClassAllocator::operator new` and cc1plus silently emits an empty
     object (ninja "succeeds").
  3. Real `virtual ~CCollisionPart() {}` + `virtual void SetRadius(f32)`
     (not defined here, so no vtable is emitted): gcc 2.95 places the vptr
     at 0x34 and stores it first, as retail does.
  4. Body order `PartIndex, MaterialIndex, Extra` after the two `Zero()`s
     (sweep of 18 orders) → 23/23 and 39/39 instruction-identical.
  5. `.rodata start:0x8026E214 end:0x8026E21C` added to the split; fixups in
     `tools/sym_fixups.json` map wrappers → `__ct__...`, `_vt.14CCollisionPart`
     → `lbl_802B1040`, and gcc-2.95 manglings (`Delete__Q25x_std6string`,
     `_Q25x_std6string.m_EmptyData`, `Initialize__14CCollisionPart`) to the
     retail spellings.

## Blockers

None.

## Sources

- retail `build/GJXP51/asm/game/collision_part_ctor.s`
- vtable dump of `lbl_802B1040` from `orig/GJXP51/sys/main.dol`
- `src/game/collision_part_info_new.cpp` (class layout)
