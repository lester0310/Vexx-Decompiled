# Subagent 5 Matching & Triage Report (Tier 3: 208B - 224B) — 2026-11-15

## 1. Matches Achieved (OK N/N, 0 asm instructions)

### Unit 1: `fn_8015ecd8` (216B / 54 insns)
- **Symbol**: `fn_8015ECD8`
- **Location**: `src/game/fn_8015ecd8.cpp`
- **Instruction count**: 54/54 (216 B)
- **Mechanism & Levers**:
  - Unused stack padding (`char stack_pad[16]`) to force retail 48-byte (0x30) frame layout.
  - Array iteration with end pointer computed via integer offset addition `(Entry*)(self + offset)`.
  - Timer increment and removal via `fn_8024FB5C` (memmove/copy elements).
- **Gate Status**:
  - `python3 tools/verify_unit.py build/GJXP51/obj/game/fn_8015ecd8.o /tmp/... --all` -> `OK fn_8015ECD8 54/54`
  - `python3 tools/asmcheck.py game/fn_8015ecd8` -> 0 asm instructions.

### Unit 2: `fn_801a34c4` (216B / 54 insns)
- **Symbol**: `fn_801A34C4`
- **Location**: `src/game/fn_801a34c4.cpp`
- **Instruction count**: 54/54 (216 B)
- **Mechanism & Levers**:
  - Unused stack padding (`char stack_pad[20]`) to preserve retail 72-byte (0x48) frame.
  - Three sequential `UpdateEffectiveTime` conditional calls on `_m_pParticle__23CParticleFormulaHandler`.
  - Modulation calculation `x_sin__Ff(x_ModAngle__Ff(...))` multiplied by scaled particle time.
- **Gate Status**:
  - `OK fn_801A34C4 54/54`
  - `tools/asmcheck.py game/fn_801a34c4` -> 0 asm instructions.

### Unit 3: `fn_801a359c` (216B / 54 insns)
- **Symbol**: `fn_801A359C`
- **Location**: `src/game/fn_801a359c.cpp`
- **Instruction count**: 54/54 (216 B)
- **Mechanism & Levers**:
  - Unused stack padding (`char stack_pad[20]`) to preserve retail 72-byte (0x48) frame.
  - Exact cosine twin of `fn_801A34C4` using `x_cos__Ff(x_ModAngle__Ff(...))`.
- **Gate Status**:
  - `OK fn_801A359C 54/54`
  - `tools/asmcheck.py game/fn_801a359c` -> 0 asm instructions.

### Unit 4: `fn_801b05a0` (216B / 54 insns)
- **Symbol**: `fn_801B05A0`
- **Location**: `src/game/fn_801b05a0.cpp`
- **Instruction count**: 54/54 (216 B)
- **Mechanism & Levers**:
  - Virtual method dispatch via offset `+0x260` into vtable `+0x260`.
  - Pointer threshold address local `const float* threshold = &lbl_802815F8` prevents early constant hoist.
  - Actor re-reads without caching `actor = *(self + 0x588)` across helper and virtual calls, matching retail register allocation.
- **Gate Status**:
  - `OK fn_801B05A0 54/54`
  - `tools/asmcheck.py game/fn_801b05a0` -> 0 asm instructions.

---

## 2. Blocked Units & Triage Classification

### Unit 5: `fn_801976a0` (208B / 52 insns)
- **Status**: 47/52 instructions matched.
- **Blocker**: Stack-slot ordering and FPR allocation tie in `fn_801357B8` intpart/fractional helper call.
- **Details**:
  - Retail layout: `intpart` at `0x8(r1)`, conversion float temp at `0x20(r1)`.
  - GCC 2.95 local stack allocation assigns `0x10(r1)` to `intpart` when frame padding is inserted, shifting the `addi r3, r1, 0x8` to `0x10`.

### Unit 6: `fn_8019331c` (212B / 53 insns)
- **Status**: 51/53 instructions matched (1 difference: store schedule inversion).
- **Blocker**: Haifa scheduler (`sched1`) ready-list tie-break between parameter registers `r3` and `r5` in pre-call setup:
  - Retail: `li r5, 127; addi r3, r1, 8; bl x_strncpy`
  - GCC: `addi r3, r1, 8; li r5, 127; bl x_strncpy`
  - All arguments have equal latency to call insn; irreducible sched1 tie without compiler hack.

### Unit 7: `fn_801715cc` (216B / 54 insns)
- **Status**: 50/54 instructions matched.
- **Blocker**: Store scheduling order of zero-vector components and stack frame allocation.
  - Retail: direct stores `stfs f0, 4(r9); stfs f0, 8(r9); stfs f0, 0x1c(r10); stfs f0, 4(r11); stfs f0, 8(r11); stfs f0, 0x11c(r31)` interleaved with pointer calculations.

### Unit 8: `apply_30clinkeventtodisplayjinxmessagecfp6cactorp6cactorp6cactor` (220B / 55 insns)
- **Status**: 52/55 instructions matched.
- **Blocker**: Register allocation on conditional text selection and color argument pointer.
  - Retail uses `r30` for resolved text across `get__17safe_ptrCFv`.

### Unit 9 & 10: `fn_801a330c` (220B / 55 insns) & `fn_801a33e8` (220B / 55 insns)
- **Status**: 49/55 instructions matched.
- **Blocker**: Open `f30`/`f31` FPR allocation swap class (same mechanism as `fn_801A7A48`).
  - Threshold constant `lbl_8027F910` and `p2->m_time` swap registers `f30` and `f31` due to identical `allocno_compare` priority scores.

### Unit 11: `fn_8017ac60` (224B / 56 insns)
- **Status**: 50/56 instructions matched.
- **Blocker**: Irreducible vector component sub/store schedule in distance calculation (`diff.x`, `diff.y`, `diff.z`).
