# Actor Type Info (`fn_800D6DC0`) Matching Evidence (2026-11-09)

## Function Metadata

- **Unit**: `game/actor_type_info.cpp`
- **Function**: `fn_800D6DC0`
- **Address**: `0x800D6DC0` – `0x800D6DE4`
- **Size**: 36 bytes (9 instructions)
- **Relocations**: 1 (`SetUpdateGridPlacement__6CActorFv`)
- **Status**: Matching (100% exact byte and relocation match)

## Function Implementation

```cpp
#include "game/actor_internal.hpp"

extern "C" {
void SetUpdateGridPlacement__6CActorFv(void* self);
}

extern "C" void fn_800D6DC0(CActor* self, float dist)
{
    *(float*)((char*)self + 0x5C) = dist;
    SetUpdateGridPlacement__6CActorFv(self);
}
```

## Assembly Comparison

```
Target (Retail):                               Compiled (ProDG 3.9.3):
0000: stwu    r1, -0x10(r1)                    0000: stwu    r1, -0x10(r1)
0004: mflr    r0                               0004: mflr    r0
0008: stw     r0, 0x14(r1)                     0008: stw     r0, 0x14(r1)
000C: stfs    f1, 0x5c(r3)                     000C: stfs    f1, 0x5c(r3)
0010: bl      SetUpdateGridPlacement__6CActorFv 0010: bl      SetUpdateGridPlacement__6CActorFv
0014: lwz     r0, 0x14(r1)                     0014: lwz     r0, 0x14(r1)
0018: mtlr    r0                               0018: mtlr    r0
001C: addi    r1, r1, 0x10                     001C: addi    r1, r1, 0x10
0020: blr                                      0020: blr
```

## Verification

- `fdiff.py src/game/actor_type_info.cpp`: 100.00% exact match (9/9 opcodes).
- `ninja build/GJXP51/main.dol`: Clean link into final ELF/DOL.
- `sha1sum -c config/GJXP51/build.sha1`: `OK`.
- Zero inline assembly instructions.
