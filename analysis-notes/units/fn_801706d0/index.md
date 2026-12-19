---
unit: game/fn_801706d0
symbol: fn_801706D0
status: matched
score: 174/174
updated: 2026-12-18
levers: [branchless-eq-zero, switch-tree-root, inline-absf, mul-operand-order, struct-copy-frame, real-vtable-class, owned-rodata-pool]
---

# fn_801706d0

## Summary

`fn_801706D0` (696 B, 174 insns). Matches 174/174 + 24/24 B `.rodata`
(`0x8027A27C..0x8027A294`) in pure ISO C++98 under stock flags (0 asm, 0 lint findings).

## Attempts

- 2026-12-18 (matched 174/174, promoted): pure ISO C++98, 0 asm, 0 blocking/0 review lint:
  1. `int res = (fn_80179CA8(self, dt) == 0);` emits branchless `subfic/adde`.
  2. `switch (self->m_ClimbState)` with `case 0: SetMode(74); case 1: SetMode(75); case 2: default: m_ClimbState = 0; SetMode(74);` roots the comparison tree at `1` with shared virtual tail.
  3. Inline `AbsF(x) { return x < 0.0f ? -x : x; }` emits `fcmpu/bge/fneg` instead of `cror/bso`.
  4. `stickX * (lbl_802A7B04 * 0.017453292f) * dt` fixes `fmuls f1,f13,f1` operand order.
  5. `vector3 newPos = fn_80179508(self); vector3 delta = newPos; const vector3& pos = self->m_Pos; delta.X -= pos.X; delta.Y -= pos.Y; delta.Z -= pos.Z;` matches retail's 208-byte frame, 3-word copy `8(r1)->24(r1)`, and exact load/fsubs/stfs schedule.
  6. Real `CActor` / `CPlayerObject` structs with `virtual void SetMode(int)` at vtable `+0x260` eliminate all raw pointer casts.
  7. Owned `.rodata` split `0x8027A27C..0x8027A294` (24/24 bytes exact: `0.0f, 0.01f, 0.3f, 0.017453292f, 0.7f, 0.1f`).
  8. `verify_unit.py --all` → `OK fn_801706D0 174/174`, `asmcheck.py` → 0 asm.

## Blockers

- None (matched 174/174; `config/GJXP51/splits.txt` `.rodata start:0x8027A27C end:0x8027A294` left unstaged per pre-existing dirty-file rules).
