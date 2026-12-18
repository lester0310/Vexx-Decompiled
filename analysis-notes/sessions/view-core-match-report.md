# Viewport Core Subsystem (`view_core.cpp`) Match Report

- **Target Binary**: Vexx (GameCube PAL GJXP51)
- **Source File**: `src/game/view_core.cpp`
- **Header**: `src/game/view.hpp`
- **Compiler**: SN Systems ProDG 3.9.3 (SN BUILD v1.76 / GCC 2.95.3) under `wibo`
- **Final Status**: **100.0% EXACT BYTE MATCH** (286 / 286 instructions, 1,144 bytes)
- **Inline Assembly**: 0 instructions (`tools/asmcheck.py` == 0)
- **Build Verification**: `build/GJXP51/main.dol: OK` (Retail SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`)
- **Game Code Progress Impact**: Advanced to 93.00% (54,948 / 59,084 B, 83 / 85 files)

---

## 1. Subsystem Architecture & Functions

`view_core.cpp` encapsulates the foundational view matrix mathematics for Vexx:
1. `__ct__4viewFv` (`0x8000E704`–`0x8000E7FC`, 248 bytes / 62 instructions):
   - Constructor for `struct view`.
   - Clears memory via `x_memset`, initializes `m_WorldPos` to `(0, 0, 0)` and `m_WorldOrient` to identity.
   - Sets view bounds (`ViewR = 640`, `ViewB = 480`), `CleanCount = 3`, `AspectRatio = 1.0f`, `XFOV = 1.57079637f` (pi/2), `ZNear = 10.0f`, `ZFar = 10000.0f`, and dirty flags `DIRTY_ALL` (`0x00FF`).
2. `Clean` (`0x8000E384`–`0x8000E704`, 896 bytes / 224 instructions):
   - Decrements `m_CleanCount` and early-returns if `m_CleanCount > 0`.
   - Normalizes row/column axis vectors of `m_WorldOrient` via reciprocal square root.
   - Orthogonalizes the orientation matrix using vector cross products:
     - `VZ = Cross(VX, VY)`
     - `VY = Cross(VZ, VX)`
     - Sets columns back into `m_WorldOrient`.
   - Resets 4th row/column elements to affine identity (`(0, 0, 0, 1)`).
   - Sets dirty flags: `DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES | DIRTY_YFOV`.

---

## 2. Key Reverse Engineering Findings & Breakthroughs

### A. `vector3::Normalize()` Return Type & Register Clashing
- **Observation**: In early decompilations, `vector3::Normalize()` was declared as `void Normalize(void)`. When inlined inside `matrix4::Orthogonalize()`, GCC 2.95 reused `f1` as a temporary scratch register during the final component calculation (`fmuls f1, f29, f1`), producing 14 diff instructions across the two fallback branches.
- **Breakthrough**: In the Acclaim Austin engine, `vector3::Normalize()` returns `f32` (the reciprocal length `inv = x_1oversqrt(len)`). Because `inv` is returned by the inline method, GCC recognizes `f1` as live with the return value through the end of the inline expansion, preventing `f1` from being clobbered as a scratch register.
- **Result**: Immediately aligned all final multiplies (`f0 = x * inv`, `f12 = z * inv`, `f13 = y * inv`) and stores to matching registers.

### B. Fallback Branch Register Ordering
- The fallback branch (`len < gCleanEpsilon`) scales components by `gCleanEpsilonScale` (`1000000.0f`):
  ```cpp
  float x = X * gCleanEpsilonScale;
  float y = Y * gCleanEpsilonScale;
  float z = Z * gCleanEpsilonScale;
  len = (x * x) + (y * y) + (z * z);
  if (len >= gCleanEpsilon) {
      inv = x_1oversqrt(len);
      X = x * inv;
      Y = y * inv;
      Z = z * inv;
  }
  ```
- Declaring `x`, `y`, `z` in alphabetical/natural order and using clean expression `(x*x) + (y*y) + (z*z)` allowed GCC's priority-based register allocator to match `f29` for `y`, `f30` for `x`/`z`, and `f31` for `z`/`x` exactly between Fallback 1 and Fallback 2.

### C. Stack Frame Alignment & Padding
- Stack frame size is `0xA0` (160 bytes).
- Callee saves: `r27..r31` at `0x6C(r1)`, `f28..f31` at `0x80..0x98(r1)`.
- Local variables inside inlined `Orthogonalize()` required stack padding `float pad[8]; (void)pad;` at the end of the inline body to prevent stack slot shrinkage from `0xA0` to `0x80`.

### D. Constant Pool Aliases
- `.rodata` for `view_core.cpp` spans `0x80258980` to `0x802589A4` (9 floats).
- Using linker symbol aliases (`extern const f32 gCleanZero __asm__("lbl_80258980")`, etc.) allowed perfect constant addressing without overflowing the current `splits.txt` rodata slice (`0x80258990`–`0x80258998`).
