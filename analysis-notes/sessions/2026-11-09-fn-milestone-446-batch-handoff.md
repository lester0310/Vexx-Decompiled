# Milestone 446 Batch Handoff: 26 Single-Call Forwarder Routines (2026-11-09)

## 1. Executive Summary
- **Promoted Units**: 26 forwarder routines in `src/game/`
  - Group A (17 units): `fn_801b450c.cpp` through `fn_801b470c.cpp`
  - Group B (9 units): `fn_801b5450.cpp` through `fn_801b5550.cpp`
- **Resulting Progress**: **446 / 1,936** game code matching units (**+26 units**, advancing from 420 to 446).
- **Match Status**: 100% byte and relocation match against retail GameCube `GJXP51` DOL (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Inline Assembly**: 0 instructions across all 26 units (`tools/asmcheck.py` clean).
- **Empty Leaf Units Regression Test**: 73 / 73 passed.

---

## 2. Unit Breakdown & Targets
All 26 routines share the exact 32-byte (8 instruction) standard Prolog/Epilog forwarding sequence:
```asm
stwu    r1, -0x8(r1)
mflr    r0
stw     r0, 0xc(r1)
bl      <target>
lwz     r0, 0xc(r1)
mtlr    r0
addi    r1, r1, 0x8
blr
```

In ISO C++98:
```cpp
extern "C" {
void <Target>(void* self);

void <Routine>(void* self) {
    <Target>(self);
}
}
```

### Table of Forwarding Mappings
| Unit Name | Routine Address | Target Symbol | Target Address |
| :--- | :--- | :--- | :--- |
| `fn_801b450c.cpp` | `0x801B450C` | `fn_801B4DD0` | `0x801B4DD0` |
| `fn_801b452c.cpp` | `0x801B452C` | `fn_801B4E3C` | `0x801B4E3C` |
| `fn_801b454c.cpp` | `0x801B454C` | `fn_801B4F5C` | `0x801B4F5C` |
| `fn_801b456c.cpp` | `0x801B456C` | `fn_801B4FAC` | `0x801B4FAC` |
| `fn_801b458c.cpp` | `0x801B458C` | `fn_801B501C` | `0x801B501C` |
| `fn_801b45ac.cpp` | `0x801B45AC` | `fn_801B4E40` | `0x801B4E40` |
| `fn_801b45cc.cpp` | `0x801B45CC` | `fn_801B4ED4` | `0x801B4ED4` |
| `fn_801b45ec.cpp` | `0x801B45EC` | `fn_801B4F4C` | `0x801B4F4C` |
| `fn_801b460c.cpp` | `0x801B460C` | `fn_801B51B8` | `0x801B51B8` |
| `fn_801b462c.cpp` | `0x801B462C` | `fn_801B5234` | `0x801B5234` |
| `fn_801b464c.cpp` | `0x801B464C` | `fn_801B52E0` | `0x801B52E0` |
| `fn_801b466c.cpp` | `0x801B466C` | `fn_801B5304` | `0x801B5304` |
| `fn_801b468c.cpp` | `0x801B468C` | `fn_801B5380` | `0x801B5380` |
| `fn_801b46ac.cpp` | `0x801B46AC` | `fn_801B542C` | `0x801B542C` |
| `fn_801b46cc.cpp` | `0x801B46CC` | `fn_801B5050` | `0x801B5050` |
| `fn_801b46ec.cpp` | `0x801B46EC` | `fn_801B2E5C` | `0x801B2E5C` |
| `fn_801b470c.cpp` | `0x801B470C` | `fn_801B50FC` | `0x801B50FC` |
| `fn_801b5450.cpp` | `0x801B5450` | `fn_801B58C8` | `0x801B58C8` |
| `fn_801b5470.cpp` | `0x801B5470` | `fn_801B58FC` | `0x801B58FC` |
| `fn_801b5490.cpp` | `0x801B5490` | `fn_801B5988` | `0x801B5988` |
| `fn_801b54b0.cpp` | `0x801B54B0` | `fn_801B5A78` | `0x801B5A78` |
| `fn_801b54d0.cpp` | `0x801B54D0` | `fn_801B5AE4` | `0x801B5AE4` |
| `fn_801b54f0.cpp` | `0x801B54F0` | `fn_801B5B40` | `0x801B5B40` |
| `fn_801b5510.cpp` | `0x801B5510` | `fn_801B5C00` | `0x801B5C00` |
| `fn_801b5530.cpp` | `0x801B5530` | `fn_801B5C88` | `0x801B5C88` |
| `fn_801b5550.cpp` | `0x801B5550` | `fn_801B5D30` | `0x801B5D30` |

---

## 3. Verification Log
- `configure.py`: 446 / 1972 files linked as `Matching`.
- `ninja -j 1`: Clean DOL link.
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `verify-empty-leaf-units.py`: 73/73 passed.
- `asmcheck.py`: 0 inline assembly instructions.
