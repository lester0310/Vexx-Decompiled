# Address-to-Subsystem Inventory & First Source Cluster Selection — 2026-10-30

## Executive Summary

Following the full 100.0% matching and linking of all 63 configured Game Code units (ending with `AudioInstance.cpp` at 31,716 bytes and verifying DOL SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`), this document presents the address-to-subsystem classification of the ten largest automatic assembly spans in `build/GJXP51/main.dol`.

The span boundaries and sizes come from the current DOL symbol/split map. The subsystem names and candidate class groupings below are working hypotheses based on symbol names, call references and embedded strings; confidence labels are triage judgments, not proof that every function in a span belongs to the named subsystem. Record address-level evidence before treating a classification as established.

---

## 1. Inventory of the Ten Largest Assembly Spans

| Span Start | Span End | Code Size | Functions | Subsystem Identity | Candidate Classes / Namespaces | Confidence |
| :--- | :--- | :---: | :---: | :--- | :--- | :---: |
| **`0x80159BB4`** | `0x80207978` | 712,132 B | 3,486 | **Gameplay Entities, Boss AI & World Mechanics** | `CPlayerObject`, `Bosses`, `CCreature`, `CGameHUD`, `CVexxTextMessage`, `CWallClimber`, `CRecentPlayerAttacks` | **High** |
| **`0x80044584`** | `0x800ABACC` | 423,240 B | 1,662 | **Level & Scene Graph, Resource System & Particles** | `CLevel`, `CParticleSystem`, `CParticle`, `CTreeFileManager`, `CMaterialManager`, `CGameControllers` | **High** |
| **`0x800B9FA0`** | `0x800FDF70` | 278,480 B | 944 | **Actor Base Hierarchy & Skeletal Animation/Morph** | `CActor`, `CActorTypeInfo`, `CCompiledTextFileParser`, `Anim.cpp`, `Morph.cpp` | **High** |
| **`0x80015C30`** | `0x8004448C` | 190,556 B | 881 | **Standard Containers (`x_std::string`) + Core Game Loop (`CGame`) + Low-Level HAL** | `x_std::string`, `CGame`, `CRealTimeProfiler`, `GXSet*FIFO`, `dvdfs.c` | **High** |
| **`0x800FE04C`** | `0x80123678` | 153,132 B | 447 | **Collision Detection, Spatial Traversal & Physics** | `CCollision`, `CCollisionGeometry`, `CPlatformBehaviour`, `CPrecisePathFollower`, `CSchizoRotation` | **High** |
| **`0x8020860C`** | `0x802257A8` | 119,196 B | 379 | **Camera System (Follow Camera), 2D HUD & Water Surface** | `CHUD`, `CFreeFollowCameraBehavior`, `CSimpleAnimation`, `CWaterMeshBaseResource` | **Medium-High** |
| **`0x8022617C`** | `0x8023EA30` | 100,532 B | 578 | **STL Utility Containers (`x_std::vector`) & Resource Handles** | `x_std::vector<Ui>`, `x_std::vector<CLevelFragment*>`, `TResourceManager`, `CDebugI` | **High** |
| **`0x8014358C`** | `0x80159658` | 90,316 B | 361 | **Audio Hardware Driver (AX/SPU) & Jinxed Save/Session State** | `ItemObject`, `AudioDriver`, `ItemInstancePairManager`, `CJinxedGame`, `CMascotSavedGame`, `CJinxedLevel` | **Very High** |
| **`0x801236B8`** | `0x8013890C` | 86,612 B | 350 | **Fog Effects, Debug Fonts & Spatial Partition Trees** | `CFog`, `CFonts`, `Rendering::CBufferedLineSegmentVertexes`, `CActorTree`, `CNamedItemSearchTree` | **High** |
| **`0x800035AC`** | `0x8000D37C` | 39,856 B | 229 | **Platform HAL, GameCube Memory Card Manager & 2D Engine** | `GCNMemoryUnitManager`, `GCNMemoryUnit`, `ENG_Activate`, `ENG_GetActiveView`, `MC_PRINT` | **High** |

---

## 2. Detailed Span Profiles & Evidence

### Span 1: `0x80159BB4` – `0x80207978` (712,132 bytes, 3,486 functions)
* **File:** `build/GJXP51/asm/auto_01_80159BB4_text.s`
* **Subsystem:** Gameplay Entities, Boss AI, Player Character, and Interactive World Objects (Game Logic).
* **Key Classes:** `CPlayerObject` (21 methods), `Bosses` (17 methods), `CCreature` (13 methods), `CTextIterator` (5 methods), `CGameHUD` (4 methods), `CVexxTextMessage` (4 methods), `CWallClimber` (4 methods).
* **Representative Calls:** `Player__6CLevelCFi` (333 calls), `UpdateEffectiveTime__9CParticleFv` (249 calls), `AddPhysics__6CActorFv` (181 calls), `BuildAngles__15CSchizoRotationFRC10quaternion` (162 calls).
* **Embedded Strings / Paths:** `MeshLoader.cpp`, `first.cpp`, `$\Data\History\FrontEnd.hst`, `$\Data\History\Game.hst`, `$\Data\History\Multiplayer.hst`.
* **Confidence:** **High**.
* **Tractability Assessment:** Very low for a first target. This is the main body of high-level gameplay logic and enemy/boss finite-state machines, highly coupled to player and level pointers.

### Span 2: `0x80044584` – `0x800ABACC` (423,240 bytes, 1,662 functions)
* **File:** `build/GJXP51/asm/auto_01_80044584_text.s`
* **Subsystem:** Core Game Engine / Resource Management / Level Management / Scene Graph / Particle Engine.
* **Key Classes:** `CLevel` (23 methods), `CParticleSystem` (6 methods), `CParticle` (5 methods), `CTreeFileManager` (4 methods), `CMaterialManager` (4 methods), `CGameControllers` (2 methods).
* **Representative Calls:** `LogWarning__5CGameFPCce` (231 calls), `Delete__Q25x_std6stringFv` (190 calls), `x_strcmp` (166 calls), `__nw__19CGameClassAllocatorUi` (146 calls), `NarrateLink__5CGameFP6CActorPCce` (138 calls).
* **Embedded Strings / Paths:** `C:/Projects/NewTech/Shared/Support/ResourceSystem/MemoryHierarchy.cpp`, particle PAK loader warnings, volume/pitch modulator errors.
* **Confidence:** **High**.
* **Tractability Assessment:** Low initial tractability. Functions rely heavily on `x_std::string`, `CTreeFileManager`, and global memory allocators.

### Span 3: `0x800B9FA0` – `0x800FDF70` (278,480 bytes, 944 functions)
* **File:** `build/GJXP51/asm/auto_01_800B9FA0_text.s`
* **Subsystem:** Actor Base System / Animation & Morph Engine / Entity Component Architecture.
* **Key Classes:** `CActor` (base constructor, destructor, initialization, collision registration), `CActorTypeInfo`, `CCompiledTextFileParser`.
* **Representative Calls:** `x_sqrt` (60 calls), `x_sincos` (57 calls), `__opP6CActor__Ct8safe_ptr1Z6CActor` (47 calls), `__nw__19CGameClassAllocatorUi` (46 calls).
* **Embedded Strings / Paths:** `C:/Projects/NewTech/Shared/World/Anim.cpp`, `Morph.cpp`, `anim.h`, `"** ERROR ** Unable to read actor types from \"%s\""`.
* **Confidence:** **High**.
* **Tractability Assessment:** Moderate. Crucial foundational system, but heavily dependent on math libraries (`quaternion`, `vector3`), safe pointer accessors, and parser streams.

### Span 4: `0x80015C30` – `0x8004448C` (190,556 bytes, 881 functions)
* **File:** `build/GJXP51/asm/auto_01_80015C30_text.s`
* **Subsystem:** Standard Library (`x_std::string`) + Game Application Loop (`CGame`) + Low-Level Platform Graphics/DVD Init.
* **Key Classes:** `x_std::string` (`0x80015C30`–`0x80016B00`, ~3.8 KB, ~25 functions), `CGame`, `CRealTimeProfiler`.
* **Representative Calls:** `fn_80032A3C` (173 calls), `fn_80032A14` (144 calls), `GXSetCPUFifo`, `GXSetGPFifo`, `GXInitTexCacheRegion`.
* **Embedded Strings / Paths:** `dvdfs.c`.
* **Confidence:** **High**.
* **Tractability Assessment:** **Very High for the `x_std::string` sub-cluster.** `string_allocator.cpp`, `x_memcpy.cpp`, and `x_string.cpp` are already 100% matched and linked. The string methods are small, clean, leaf/helper functions.

### Span 5: `0x800FE04C` – `0x80123678` (153,132 bytes, 447 functions)
* **File:** `build/GJXP51/asm/auto_01_800FE04C_text.s`
* **Subsystem:** Physics, Collision Detection, Spatial Traversal & Platform Navigation Behaviors.
* **Key Classes:** `CActorChannelConnections`, `CActorSpecialties`, `CActorTimers`, `CActorUpdateInfo`, `CCollision`, `CCollisionGeometry`, `CPlatformBehaviour`, `CPrecisePathFollower`.
* **Representative Calls:** `x_sqrt` (63 calls), `BuildAngles__15CSchizoRotationFRC10quaternion` (51 calls), `AddPhysics__6CActorFv` (40 calls), `x_ModAngle` (40 calls).
* **Confidence:** **High**.
* **Tractability Assessment:** Moderate. Heavy vector/matrix arithmetic and quaternion transformations.

### Span 6: `0x8020860C` – `0x802257A8` (119,196 bytes, 379 functions)
* **File:** `build/GJXP51/asm/auto_01_8020860C_text.s`
* **Subsystem:** Camera Systems (Follow Camera), Basic Animations, Water Mesh Rendering, and 2D HUD Overlays.
* **Key Classes:** `CHUD`, `CFreeFollowCameraBehavior`, `CSimpleAnimation`, `CSimpleAnimations`, `CWaterMeshBaseResource`.
* **Representative Calls:** `__builtin_vec_delete` (61 calls), `__nw__FUiP23x_std_PlacementNewDummy` (46 calls), `__opP6CActor__Ct8safe_ptr1Z6CActor` (39 calls).
* **Confidence:** **Medium-High**.
* **Tractability Assessment:** Moderate. Contains isolated sub-features (HUD sprites, follow camera behavior), but mixed with rendering callbacks.

### Span 7: `0x8022617C` – `0x8023EA30` (100,532 bytes, 578 functions)
* **File:** `build/GJXP51/asm/auto_01_8022617C_text.s`
* **Subsystem:** Resource Handle Management & STL Vector Container Instantiations (`x_std::vector`).
* **Key Classes:** `x_std::vector<Ui>`, `x_std::vector<CLevelFragment*>`, `TResourceManager`, `CDebugI`, `CNavData`.
* **Representative Calls:** `__nw__FUiP23x_std_PlacementNewDummy` (167 calls), `__builtin_vec_delete` (141 calls), `__dl__19CGameClassAllocatorPv` (113 calls), `Delete__Q25x_std6stringFv` (60 calls).
* **Confidence:** **High**.
* **Tractability Assessment:** High for individual vector specializations, but template inlining across multiple compilation units requires careful type reconstruction.

### Span 8: `0x8014358C` – `0x80159658` (90,316 bytes, 361 functions)
* **File:** `build/GJXP51/asm/auto_01_8014358C_text.s`
* **Subsystem:** Audio Hardware Driver (GameCube AX/SPU HAL) & Jinxed Save/Session State Manager.
* **Key Classes:**
  - Part A (`0x8014358C`–`0x80154C78`, ~71 KB): `ItemObject`, `AudioDriver`, `ItemInstancePairManager`, `SampleManager`, GameCube audio HAL (`GCNFreeSPUMemory`, `PlatformPumpStreamingSound`).
  - Part B (`0x80154C78`–`0x80159658`, ~19 KB): `CJinxedGame`, `CJinxedLevel`, `CMascotSavedGame`, `CLevelEntryTask`.
* **Representative Calls:** `x_memcpy_pointer` (131 calls), `x_memset` (34 calls), `LogWarning__5CGameFPCce` (27 calls). Accesses `AudioInstance` globals (`lbl_802A6778`, `lbl_802A677C`, `g_sOneOverTimerTicksPerSecond`).
* **Embedded Strings / Paths:** History tables (`Cheat.hst`, `FrontEnd.hst`, `Game.hst`, `Hearts.hst`, `Inventory.hst`, `MemoryUnit.hst`, `Options.hst`).
* **Confidence:** **Very High**.
* **Tractability Assessment:** **Very High for the `ItemInstancePairManager` / `ItemObject` sub-cluster.** Directly adjacent to our completed `AudioInstance` unit.

### Span 9: `0x801236B8` – `0x8013890C` (86,612 bytes, 350 functions)
* **File:** `build/GJXP51/asm/auto_01_801236B8_text.s`
* **Subsystem:** Rendering Support, Fog Effects, Debug Text Fonts, Line Drawing, and Spatial Search Trees.
* **Key Classes:** `CFog` (`ApplyDistanceFogSettings`, `SetFlags`, `Apply`), `CFonts`, `Rendering::CBufferedLineSegmentVertexes`, `CActorTree`, `CNamedItemSearchTree`.
* **Representative Calls:** `x_printf` (49 calls), `__rf__17safe_ptrCFv` (42 calls), `x_fprintf` (31 calls).
* **Confidence:** **High**.
* **Tractability Assessment:** High for `CFog` (small leaf methods and flag masks).

### Span 10: `0x800035AC` – `0x8000D37C` (39,856 bytes, 229 functions)
* **File:** `build/GJXP51/asm/auto_01_800035AC_text.s`
* **Subsystem:** Platform HAL / GameCube Memory Card Manager & Low-Level Engine Init (`ENG_*`).
* **Key Classes:** `GCNMemoryUnitManager`, `GCNMemoryUnit`, `ENG_*`.
* **Representative Calls:** `x_printf` (48 calls), `MC_PRINT` (18 calls), `x_GetTime` (11 calls), `GXInit` (1 call). Memory card initialization and request diagnostics.
* **Confidence:** **High**.
* **Tractability Assessment:** Moderate. Low-level GameCube SDK interfacing (`CARD`, `PAD`).

---

## 3. First Source Cluster Selection

### Candidate Target: The `x_std::string` Foundation Cluster
* **Full method-family bounds from the current symbol map:** `0x80014CB0`–`0x80016CEC` (44 mapped functions / 8,252 bytes in that address interval; includes the adjacent 20-byte allocator setter at `0x80015C1C`).
* **Correction:** `0x80015C30`–`0x80016B00` is not a valid source split: it begins partway through the family and truncates `fn_80016A8C`, which ends at `0x80016CEC`. First choose complete, function-aligned ranges.
* **Neighboring Units:** Directly follows `src/game/string_allocator.cpp` (`0x80015C1C` – `0x80015C30`), which is already 100% matched and linked.

### Selection Rationale

1. **Zero External Black Boxes:**
   - Calls only `string_allocator` (`set_string_allocator`), `__nwa__FUiPCci` (allocator factory), `x_memcpy_pointer`, `x_string`, and `x_case`.
   - **All of these dependencies are already 100.0% decompiled, verified, and linked into `main.dol`.**

2. **Maximum Architectural Leverage:**
   - `x_std::string` is the single most pervasive fundamental data structure across the Vexx engine.
   - It is referenced across Spans 1, 2, 3, 7, and 8 (`CTreeFileManager`, `CGame`, `CActor`, `CTextFileParser`, `CCompiledTextFileParser`).
   - Recovering `x_std::string` unblocks exact method signatures and member offsets across hundreds of functions in the larger spans.

3. **High Tractability & Verification:**
   - Small, cohesive leaf and helper methods (`Delete`, `assign`, `resize`, `append`, `clear`, `swap`, `find`, `rfind`, `x_to_lower`).
   - Fully testable on Linux host via native unit tests (`tests/`) under ASan/UBSan.

---

## 4. Execution Roadmap for `x_std::string`

1. **Split Definition:** Add `.text` split entry in `config/GJXP51/splits.txt` for `src/game/x_string_class.cpp` (range `0x80015C30`..`0x80016B00`).
2. **Buffer Layout Reconstruction:**
   - `char* m_data;`
   - Treat the proposed pointer/prefix layout as a hypothesis. Confirm size, capacity and data offsets from constructor, resize, append, delete and call-site evidence before committing to a shared type.
3. **Incremental Function Matching:**
   - Phase 1: `Delete`, `x_data`, `clear`, `x_resize`, `resize`.
   - Phase 2: `__ct` (copy constructor, C-string constructor), `assign`.
   - Phase 3: `append`, `operator+=`, `swap`, `find`, `rfind`, `x_to_lower`.
4. **Validation:**
   - Verify 100% instruction match with `objdiff`.
   - Link into `build/GJXP51/main.dol` and verify exact DOL SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
   - Add Linux host test suite in `tests/x_string_class_host.cpp` to verify memory safety under ASan/UBSan.

## Boundary correction

The symbol map lists 44 functions in the interval 0x80014CB0–0x80016CEC, totaling 8,252 bytes; this includes the allocator setter at 0x80015C1C, which is adjacent but not an x_std::string method. The old estimate of about 25 functions / 3.8 KB is inaccurate and its proposed end address cuts through fn_80016A8C. The storage layout and per-span subsystem labels remain hypotheses until corroborated function by function.


## Step-one audit status

See [sessions/step-one-grounded-address-map.md](sessions/step-one-grounded-address-map.md) and its JSON evidence for verified span boundaries, function addresses and direct call sites. The HAL span ends at 0x8000D37C; the earlier 0x8000D15C boundary was incorrect. Subsystem labels remain mixed-span hypotheses. Embedded-path claims, vtable associations and the claim that all string dependencies are recovered remain unverified. The proposed split in the earlier execution roadmap is superseded by the boundary correction above and must not be applied. Step two has not started.
