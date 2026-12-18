# Match and Triage Results — Tier 4 Batch 4 (320B - 340B) — 2026-11-15

## Summary
Subagent 4 target batch: 11 units in the 320B - 340B range.
- **Fully Matched & Verified Units (4 / 11):**
  1. `fn_801acdbc` (`fn_801ACDBC`, 84/84 insns, 336 B) — 100% OK
  2. `fn_80172d98` (`fn_80172D98`, 80/80 insns, 320 B) — 100% OK
  3. `fn_8016c50c` (`fn_8016C50C`, 80/80 insns, 320 B) — 100% OK
  4. `fn_801ae064` (`fn_801AE064`, 83/83 insns, 332 B) — 100% OK
- **Triaged & Near-Match Units (7 / 11):**
  5. `bosses_cnormalyabu1` (84 insns, 336 B)
  6. `fn_8016d41c` (80 insns, 320 B)
  7. `fn_801b60e4` (84 insns, 336 B)
  8. `fn_8016c970` (83 insns, 332 B)
  9. `fn_8017f78c` (83 insns, 332 B)
  10. `fn_8016e6b8` (84 insns, 336 B)
  11. `fn_80165fb0` (85 insns, 340 B)

---

## Detailed Unit Analysis

### 1. `fn_801ae064` (MATCHED - 83/83)
- **Source:** [`src/game/fn_801ae064.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_801ae064.cpp)
- **Status:** `OK fn_801AE064 83/83`, 0 asm instructions.
- **Mechanism:**
  - Logic mirrors `fn_801afc98` with additional early checks for `lbl_802A7D04` and vtable dispatch at offset `0x260`.
  - Frame layout required `char pad[3]; (void)pad;` at function entry to properly size the stack frame to `0x30` (`stfd f31, 0x28(r1)` and `stmw r27, 0x14(r1)`).

### 2. `fn_801acdbc` (MATCHED - 84/84)
- **Source:** [`src/game/fn_801acdbc.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_801acdbc.cpp)
- **Status:** `OK fn_801ACDBC 84/84`, 0 asm instructions.
- **Mechanism:**
  - Iteration over `MiniCamIterator` updating bounding box min/max components.
  - Ternaries `(min <= pos) ? min : pos` and `(max >= pos) ? max : pos` compile into exact `cror un, eq, lt` / `cror un, eq, gt` pairs with `bns`.

### 3. `fn_80172d98` (MATCHED - 80/80)
- **Source:** [`src/game/fn_80172d98.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_80172d98.cpp)
- **Status:** `OK fn_80172D98 80/80`, 0 asm instructions.
- **Mechanism:**
  - `CPlayerObject` state routine calculating float ratios and interacting with `_g_JinxedGame`.
  - Safe-ptr vtable dispatch using offset `0x1B0`/`0x1B4` guarded by `*(void**)((char*)safe_ptr + 8) != 0`.

### 4. `fn_8016c50c` (MATCHED - 80/80)
- **Source:** [`src/game/fn_8016c50c.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_8016c50c.cpp)
- **Status:** `OK fn_8016C50C 80/80`, 0 asm instructions.
- **Mechanism:**
  - `CPlayerObject` animation speed / velocity updater.
  - Stack padding `float stack_pad[4]` sized stack to `0x30`.
  - Linker alias `SetAnimationMultiplier__6CActorfi` -> `CActor::SetAnimationMultiplier` resolved symbol mangling.

### 5. `bosses_cnormalyabu1` (84 insns, 336 B)
- **Source:** [`src/game/bosses_cnormalyabu1.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/bosses_cnormalyabu1.cpp)
- **Status:** 68/84 opcodes matching.
- **Blocker / Mechanism:**
  - Discovered that `r29` is `this`, `r31` is `count`, `r28` is `&it`, and `r30` is a temporary pointer to `m_628` created inside the `strcmp == lbl_802A7C70` branch (`addi r30, r29, 0x628`).
  - GREG register priority: `CActorTree::CIterator it(tree)` at function scope vs loop scope determines whether `r28` or `r29` gets assigned to `&it`.
  - Loop continuation calling `fn_802256C0(pit)` at loop bottom.

### 6. `fn_8016d41c` (80 insns, 320 B)
- **Source:** [`src/game/fn_8016d41c.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_8016d41c.cpp)
- **Status:** 59/80 opcodes matching.
- **Blocker / Mechanism:**
  - Contains struct copy `*(vector3*)(phys + 0x28) = *r30;` and bitmask `*(unsigned int*)(self + 0x40) &= ~0x20` (`rlwinm r0, r0, 0, 27, 25`).
  - Stack frame is `0x30`. Needs exact sequence of float assignments vs vector struct copy so `r10`, `r8`, `r0` register definitions match retail scheduling around call to `fn_80196F8C`.

### 7. `fn_801b60e4` (84 insns, 336 B)
- **Source:** [`src/game/fn_801b60e4.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_801b60e4.cpp)
- **Status:** 66/84 opcodes matching.
- **Blocker / Mechanism:**
  - Float comparison `r11[1] <= lbl_802820E8` emits `cror un, eq, lt` / `bns`.
  - `f31` holds `lbl_802820EC` across the vtable dispatch call `vfunc(s + offset, 9)`.
  - When `f31` is passed to `max__H1Zf_5x_stdRCX01T1_RCX01(f31, diff)`, GCC requires `char pad[3]` to push frame to `0x30`, but we need to ensure `f31` is assigned to a callee-save float register across the call.

### 8. `fn_8016c970` (83 insns, 332 B)
- **Source:** [`src/game/fn_8016c970.cpp`](file:///home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_8016c970.cpp)
- **Status:** Structure decompiled.
- **Mechanism:**
  - Checks `self + 0x114` (calls `AddPhysics__6CActorFv` if null).
  - Clears `phys + 0x1C` velocity components with `lbl_8027A0E8`.
  - Calls `fn_80196F8C(self, 1, f1, f1)` and `BuildAngles__15CSchizoRotationFRC10quaternion(&angles, ...)`.
  - Updates orientation angles and stores target focus info from `fn_80182754(self)`.
  - Struct copy `angles = *(vector3*)(other + 0x54C)` produces retail's `lwz r0/r9/r11; stw r0/r9/r11` stack spill pattern.

### 9. Remaining Units Disassembled and Prepared:
- `fn_8017f78c` (83 insns, 332 B)
- `fn_8016e6b8` (84 insns, 336 B)
- `fn_80165fb0` (85 insns, 340 B)
