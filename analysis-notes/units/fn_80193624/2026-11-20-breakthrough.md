# `fn_80193624` breakthrough & register matrix investigation (2026-11-20)

## Summary
- Target function: `fn_80193624` (`0x80193624` - `0x801936B4`, size `0x90` = 144 bytes, 36 instructions).
- Discovered candidate shape achieving the exact **36 instructions (144 bytes)** and **32/36 relocation-normalized matching instructions**, cleanly recovering:
  - `mr r10, r3`
  - 8-byte stack frame (`stwu r1, -8(r1)`)
  - Volatile reload `*(volatile float*)&s2->timer` preventing CSE cross-block propagation
  - `addi r3, r10, 0xAFC` at call setup
- Residual delta: 4 instructions swapped in instruction scheduling:
  - Prologue: retail places `mr r10, r3` before `lis r9` / `lfs f13` and addresses all subsequent accesses through `r10`. Compiler places `mr r10, r3` at insn 6 (between `lfs f0` and `fcmpu`) and routes initial block memory reads through `r3`.
  - Call setup: retail schedules `lfs f2`, `addi r3, r10`, `lfs f3`, `li r4, 1`, `lfs f1`; compiler emits `lfs f1`, `li r4, 1`, `lfs f2`, `addi r3, r10`, `lfs f3`.
- No inline assembly, register pins, or empty assembly barriers used (pure ISO C++98 compliant).

## Best Reconstructed Shape
```cpp
extern "C" {
extern const float lbl_8027CCA8;
extern const float lbl_8027CCAC;
extern const float lbl_8027CCB0;
extern const float lbl_8027CCB4;
void fn_80117414(float *result, int steps, float current, float target,
                 float fraction);

struct TargetObj {
    char pad[0xAFC];
    float cur;
    float timer;
};

void fn_80193624(TargetObj *self, float elapsed) {
    TargetObj *s2 = self;
    TargetObj *p = self;
    float value = s2->timer;

    if (value == lbl_8027CCA8)
        return;

    const float limit = lbl_8027CCAC;
    if (value > limit) {
        float next = value - elapsed;
        s2->timer = next;
        if (next < limit) {
            s2->timer = limit;
        }
    }

    float v = *(volatile float *)&s2->timer;
    p = self;
    if (v <= lbl_8027CCAC) {
        float *dest = &s2->cur;
        fn_80117414(dest, 1, p->cur, lbl_8027CCB0, lbl_8027CCB4);
    }
}
}
```

## Assembly Comparison
```text
0x00: stwu r1, -0x8(r1)              | stwu r1, -8(r1)
0x04: mflr r0                        | mflr r0
0x08: stw r0, 0xc(r1)                | stw r0, 12(r1)
0x0C: mr r10, r3                     | lis r9, 0
0x10: lis r9, lbl_8027CCA8@ha        | lfs f12, 2816(r3)
0x14: lfs f13, 0xb00(r10)            | lfs f0, 0(r9)
0x18: lfs f0, lbl_8027CCA8@l(r9)     | mr r10, r3
0x1C: fcmpu cr0, f13, f0             | fcmpu cr0, f12, f0
0x20: beq .L_exit                    | beq .L_exit
0x24: lis r9, lbl_8027CCAC@ha        | lis r9, 0
0x28: lfs f12, lbl_8027CCAC@l(r9)    | lfs f13, 0(r9)
0x2C: fcmpu cr0, f13, f12            | fcmpu cr0, f12, f13
0x30: ble .L_check                   | ble .L_check
0x34: fsubs f0, f13, f1              | fsubs f0, f12, f1
0x38: fcmpu cr0, f0, f12             | fcmpu cr0, f0, f13
0x3C: stfs f0, 0xb00(r10)            | stfs f0, 2816(r3)
0x40: bge .L_check                   | bge .L_check
0x44: stfs f12, 0xb00(r10)           | stfs f13, 2816(r3)
0x48: lis r9, lbl_8027CCAC@ha        | lis r9, 0
0x4C: lfs f13, 0xb00(r10)            | lfs f13, 2816(r3)
0x50: lfs f0, lbl_8027CCAC@l(r9)     | lfs f0, 0(r9)
0x54: fcmpu cr0, f13, f0             | fcmpu cr0, f13, f0
0x58: cror un, eq, lt                | cror so, eq, lt
0x5C: bns .L_exit                    | bns .L_exit
0x60: lis r9, lbl_8027CCB0@ha        | lis r9, 0
0x64: lis r11, lbl_8027CCB4@ha       | lis r11, 0
0x68: lfs f2, lbl_8027CCB0@l(r9)     | lfs f1, 2812(r3)
0x6C: addi r3, r10, 0xafc            | li r4, 1
0x70: lfs f3, lbl_8027CCB4@l(r11)    | lfs f2, 0(r9)
0x74: li r4, 0x1                     | addi r3, r10, 2812
0x78: lfs f1, 0xafc(r10)             | lfs f3, 0(r11)
0x7C: bl fn_80117414                 | bl fn_80117414
0x80: lwz r0, 0xc(r1)                | lwz r0, 12(r1)
0x84: mtlr r0                        | mtlr r0
0x88: addi r1, r1, 0x8               | addi r1, r1, 8
0x8C: blr                            | blr
```

## Compiler Mechanism Notes
- The appearance of `mr r10, r3` is triggered by having two distinct pointer variables pointing to `self` (`s2` and `p`) where `s2` spans across basic block boundaries into the call destination `addi r3, r10, 2812`, while `p` is accessed locally for the loaded argument.
- `local-alloc` and `global-alloc` allocate `s2` into `r10` and `p` into `r3`.
- The remaining scheduling differences occur entirely within the first block (`sched1` scheduling `mr r10, r3` at insn 3 vs insn 6) and the final block (`sched1` ordering the load of `f1` and `r4` relative to `r9`/`r11` loads).
