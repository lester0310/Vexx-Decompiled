# actor_draw_dist & actor_max_draw_dist — Byte-exact matches (2026-11-15)

## 1. Summary

Two companion units promoted from `NonMatching` to `Matching` with 100% byte verification:
- `game/actor_draw_dist.cpp` (`fn_800D6C58` / `CActor::SetNormalDrawDistance`): 180 bytes / 45 instructions (100% exact match).
- `game/actor_max_draw_dist.cpp` (`fn_800D6D0C` / `CActor::SetMaxDrawDistance`): 180 bytes / 45 instructions (100% exact match).

Both units pass all four verification gates:
1. `tools/verify_unit.py <unit> --all` → `OK` on all functions.
2. `tools/asmcheck.py <unit>` → `0 asm instructions`.
3. `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → exact DOL match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
4. `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py` → clean report update.

---

## 2. Lever Analysis

### Multi-stage boolean predicate materialization
- **Residual:** Naive logical `&&` expressions (`if ((flags & 0x40) != 0 && flag2E != 0)`) collapsed the control flow into direct jump chains, omitting the retail materialization:
  ```asm
  001c: lwz r0, 0x40(r3)
  0020: li r11, 0x0
  0024: li r9, 0x1
  0028: andi. r10, r0, 0x40
  002c: bne 0x34
  0030: li r9, 0x0
  0034: cmpwi r9, 0
  0038: beq 0x4c
  003c: lbz r0, 0x2e(r3)
  0040: cmpwi r0, 0
  0044: beq 0x4c
  0048: li r11, 0x1
  004c: cmpwi r11, 0
  0050: beq 0x84
  ```
- **Mechanism:**
  Two sequential boolean flags are materialized:
  1. Outer flag `b2 = 0` (in `r11`),
  2. Inner flag `b1 = 1` (in `r9`), set to `0` if `(flags & 0x40) == 0`.
  3. If `b1` is non-zero and `flag2E != 0`, `b2` is set to `1`.
  4. Finally `if (b2 != 0)` branches to the render grid insertion logic.
- **Source form:**
  ```cpp
  int b2 = 0;
  int b1 = 1;
  if ((*(unsigned int*)((char*)self + 0x40) & 0x40) == 0) b1 = 0;
  if (b1) {
      if (*(unsigned char*)((char*)self + 0x2E) != 0) b2 = 1;
  }
  if (b2 != 0) { ... }
  ```
  This source structure reproduces retail's register allocation (`r11` for `b2`, `r9` for `b1`, `r10` for `cr0`) and jump labels byte-for-byte in both `SetNormalDrawDistance` and `SetMaxDrawDistance`.
