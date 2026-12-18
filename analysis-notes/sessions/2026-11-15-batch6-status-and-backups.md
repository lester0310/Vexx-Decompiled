# Tier 4 Complex Logic — Batch 6 In-Progress & Near-Match Status Report
Date: 2026-11-15
Session: Final Complex Logic push before usage limit

## Overview
Due to usage constraints, work on Batch 6 of Tier 4 Complex Logic was halted.
All intermediate candidate source files, disassembled PowerPC references, and experimentation harnesses created in `/tmp/` and `/tmp/opencode/` have been backed up into `analysis-notes/candidates/`.

---

## Detailed Status by Group

### Group 1 (Subagent 1)
- **`bosses_cnormalyabu1`** (`Begin__Q26Bosses12CNormalYabu1`, 84 insns / 336 B)
  - **Match Status**: 64 / 84 instructions matched (exact target size of 336 bytes reached).
  - **Candidates Preserved**:
    - `analysis-notes/runs/candidates/tmp_root/test_bosses.cpp` through `test_bosses7.cpp`
    - `analysis-notes/runs/candidates/tmp_root/test_yabu.cpp` through `test_yabu16.cpp`
  - **Mechanism & Blockers**:
    - Discovered that the loop structure uses `SafePtr iter` with pointer `piter = &iter` passed to `fn_802256C0(piter)` (identical to sibling `CNormalYabu2`).
    - Frame uses `lmw r28, 0x10(r1)`.
    - Remaining mismatch is register allocation (`r29` vs `r30` for `this` vs safe_ptr) and branch target ordering for loop termination `if (count == 4)`.

- **`fn_8016d41c`** (`fn_8016D41C`, 80 insns / 320 B)
  - **Match Status**: 53 / 80 instructions matched (`src/game/fn_8016d41c.cpp`).
  - **Blockers**: Struct copy `*(vector3*)(phys + 0x28) = *r30` and bitmask `&= ~0x20`.

- **`fn_801b60e4`** (`fn_801B60E4`, 84 insns / 336 B)
  - **Match Status**: 328 / 336 bytes reached (`src/game/fn_801b60e4.cpp`).
  - **Blockers**: `cror` float branch and `f31` cross-call lifetime.

---

### Group 2 (Subagent 2)
All 10 target units disassembled to pure PowerPC assembly with relocations intact via `dtk elf disasm` and backed up to `analysis-notes/candidates/tmp_disasm/`:

- **`collision_part_ctor`** (356 B / 89 insns across 4 functions):
  - **Constituent functions resolved**:
    - `fn_80122640` (8 B, 2 insns): `self->m_Radius = r;` (`stfs f1, 0x2c(r3)`).
    - `__ct__Q214CCollisionPart9CPartInfoFv` (92 B, 23 insns): Inits bounding box to 0.0f (`lbl_8026E214`), `m_Flags` to 0x78, part/material index to -1, string data to `m_EmptyData__Q25x_std6string`.
    - `__ct__14CCollisionPartFQ214CCollisionPart8KindType` (156 B, 39 insns): Embedded `CPartInfo` at offset `+0x4`, string at `+0x28`, vtable at `+0x34` (`lbl_802B1040`), calls `Initialize__14CCollisionPartFv`, sets `m_Kind` at `+0x20`.
    - `fn_80122740` (100 B, 25 insns): Destructor helper. Deletes `m_StringData` via `Delete__Q25x_std6stringFv`, calls `__dl__19CGameClassAllocatorPv` if `flags & 1`.
  - **Key Finding for Match**: Struct alignment was off by 4–8 bytes in initial candidate draft (`m_Radius` at +0x2c instead of +0x20; string at +0x28; vtable at +0x34).

- **`bosses_cmummyball`** (356 B / 89 insns) — `Bosses::CMummyBall::AdvanceBounceMode` (0x801AFAB4).
- **`player_death_sequence`** (356 B / 89 insns) — `fn_80188304`: Death collapse timer decremented by dt.
- **`player_shadow_energy`** (356 B / 89 insns) — `fn_80188468`: Shadow energy accumulation / drain.
- **`player_health_heal`** (364 B / 91 insns) — `fn_80187820`: Health recovery calculation.
- **Other mapped units**: `fn_80188ee4`, `fn_8019de8c`, `fn_801b1ed8`, `fn_801b2cf4`, `fn_801ae2c0`.

---

### Group 3 (Subagent 3)
- **`fn_801abaa0`** (368 B / 92 insns)
  - **Match Status**: 61 / 92 instructions matched.
  - **Preserved Candidate**: `analysis-notes/runs/candidates/tmp_opencode/cand_fn_801abaa0.cpp`
  - **Mechanism & Blockers**: Copies level microphone orientation & actor position / rotations (`BuildAngles__15CSchizoRotationFRC10quaternion`). Dual `safe_ptr` checks at `0x7D4` and `0x6F8`. Stack layout ordering: `vector3 pos` (offset 8) vs `radian3 rot` (offset 24).

- **`conditionistrue_19chitbycreaturecausecfpc6cactorpc6cactorpcv`** (372 B / 93 insns)
  - **Match Status**: 27 / 93 instructions matched (exact 372 byte frame achieved).
  - **Preserved Candidate**: `analysis-notes/runs/candidates/tmp_opencode/cand_cond.cpp`
  - **Findings**: `CHitByCreatureCause::ConditionIsTrue` performs bitmask checks on `this+0x14` and `this+0x1C`, then traverses cause linked list via `fn_800D61AC` and `FindNextCause__6CActorCFR18CLinkCauseIterator`. Stack frame is 48 bytes with `CLinkCauseIterator` placed at `0x8(r1)`.

---

### Group 4 (Subagent 4)
- **`fn_801b0d64`** (376 B / 94 insns)
  - **Match Status**: 38 / 94 instructions matched.
  - **Preserved Candidate**: `analysis-notes/runs/candidates/tmp_opencode/cand_fn_801b0d64.cpp`
  - **Findings**: Initializes actor timer / random ranges with three consecutive `x_frand__Fff` / `max__H1Zf_5x_stdRCX01T1_RCX01` clamps into structs at offsets `0x5f4`, `0x604`, `0x614`. Virtual call at `*(self + 0x260)`. Needs stack alignment to 56 bytes.

- **`player_shore_reach`** (`fn_80179508`, 380 B / 95 insns)
  - **Findings**: Vector math: `target = actor_pos_offset + (shore_pt - prev_pt) * 0.5f + actor->WorldDirection(vector_const)`.

---

### Group 5 (Subagent 5)
- **`fn_801609dc`** (`fn_801609DC`, 396 B / 99 insns)
  - **Match Status**: 67 / 99 instructions matched (~68% match ratio).
  - **Preserved Candidate**: `analysis-notes/runs/candidates/tmp_opencode/cand_fn_801609dc.cpp`
  - **Findings**: Parser dispatch routine handling viewport/camera color attributes (`vm_fc`, `vm_bc`). Performs endian byte reordering generating `rlwinm` (`extrwi r0, r11, 8, 16` and `extrwi r8, r11, 8, 8`).

---

## Candidate File Archive Summary
The following repositories inside `analysis-notes/candidates/` now permanently store all work-in-progress materials:
1. `analysis-notes/candidates/tmp_opencode/`: 106 candidate `.cpp`, `.o`, and test script files.
2. `analysis-notes/candidates/tmp_root/`: 163 candidate test `.cpp` iterations (including 16 Yabu iterations and 7 Sumo iterations).
3. `analysis-notes/candidates/tmp_disasm/`: 10 disassembled `.s` reference files for Batch 6 Group 2.
