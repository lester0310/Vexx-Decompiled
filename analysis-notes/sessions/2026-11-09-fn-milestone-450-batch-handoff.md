# Milestone 450 Promotion Evidence & Handoff (2026-11-09)

## 1. Executive Summary
- **Milestone Reached**: **450 / 1,936** configured matching game units (**450 / 1,972 total files**).
- **Functions Matched in Milestone 450**:
  1. `fn_80195054.cpp` (24 B, 6 insns): Bit clear and multi-field store using sequence-guaranteed volatile stores.
  2. `fn_80196ce0.cpp` (32 B, 8 insns): Float conditional accessor returning either float field at `+0x930` or rodata float `lbl_8027CE84`.
  3. `fn_80198eb4.cpp` (40 B, 10 insns): 12-byte struct copy from `.bss` `lbl_8031E410` to `object + 0x37E0`.
  4. `fn_8015ddc8.cpp` (48 B, 12 insns): CTR decrement-loop clearing 8 contiguous words downwards from `0x2A0` to `0x284`, then setting sentinel `-8` at `0x2A4` and `0` at `0x280`.
- **Match Status**: 100% byte and relocation match against retail GameCube `GJXP51` DOL (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Inline Assembly**: 0 instructions across all promoted units (`tools/asmcheck.py` clean).
- **Empty Leaf Units Regression Suite**: 73 / 73 passed.

---

## 2. Unit Details & Implementations

### A. `src/game/fn_80195054.cpp` (24 bytes, 6 instructions)
- **Address**: `0x80195054`
- **Reconstructed ISO C++98 Code**:
```cpp
extern "C" {
void fn_80195054(char *object) {
    *(volatile unsigned int *)(object + 0xB10) = 1;
    *(volatile unsigned int *)(object + 0xA6C) = 5;
    *(volatile unsigned int *)(object + 0xB14) = 1;
}
}
```

### B. `src/game/fn_80196ce0.cpp` (32 bytes, 8 instructions)
- **Address**: `0x80196CE0`
- **Reconstructed ISO C++98 Code**:
```cpp
extern "C" {
extern const float lbl_8027CE84;
float fn_80196CE0(void *object) {
    char *bytes = (char *)object;
    if (*(int *)(bytes + 0x8C4) == 0) {
        return lbl_8027CE84;
    }
    return *(float *)(bytes + 0x930);
}
}
```

### C. `src/game/fn_80198eb4.cpp` (40 bytes, 10 instructions)
- **Address**: `0x80198EB4`
- **Reconstructed ISO C++98 Code**:
```cpp
struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
void fn_80198EB4(void *object) {
    *(Vec3 *)((char *)object + 0x37E0) = lbl_8031E410;
}
}
```

### D. `src/game/fn_8015ddc8.cpp` (48 bytes, 12 instructions)
- **Address**: `0x8015DDC8`
- **Reconstructed ISO C++98 Code**:
```cpp
extern "C" {
void fn_8015DDC8(void *object) {
    char *bytes = (char *)object;
    int *p = (int *)(bytes + 0x2A0);
    for (int i = 8; i > 0; i--) {
        *p-- = 0;
    }

    *(int *)(bytes + 0x280) = 0;
    *(int *)(bytes + 0x2A4) = -8;
}
}
```

---

## 3. Verification Log
- `configure.py`: 450 units marked as `Matching`.
- `ninja -j 1`: Clean build.
- `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
- `verify-empty-leaf-units.py`: 73/73 passed.
- `tools/asmcheck.py`: 0 new inline assembly instructions.
