# Assembly exceptions

`AGENTS.md` forbids inline assembly in game source. This page lists the functions
that are exempt, why, and how to add another one. The project owner approved the
first four on 2026-12-21, and hand-written Dolphin SDK functions as a group on 2026-12-22.

An exception covers **one function**, not a file or a unit. The list that the
tools enforce is `ASM_EXCEPTIONS` in [`tools/asmcheck.py`](../tools/asmcheck.py): each function has
the exact number of asm instructions it may contain. A different number, or asm in
any other function, still fails the gate.

## Approved functions

| Function | Address | Source | Asm instructions | What is asm |
|---|---|---|---:|---|
| `x_sqrt__Ff` | `0x80136288` | `src/game/x_math.cpp` | 11 of 25 | Paired-single square root |
| `x_asin__Ff` | `0x80135B40` | `src/game/x_math.cpp` | 11 of 59 | The same square root, inlined |
| `x_1oversqrt__Ff` | `0x801364CC` | `src/game/x_math.cpp` | 6 of 19 | Paired-single reciprocal square root |
| `x_MemoryInit` | `0x801368EC` | `src/game/x_memory_heap.cpp` | 1 of 101 | `.long 1` trap when no memory is left |
| `SetSkinningFormats__12CDynamicMeshFv` | `0x80203208` | `src/game/DynamicMesh.cpp` | 2 of 15 | Writes GQR6 and GQR7, the number formats of the skinning |
| `SkinOneBone__12CDynamicMeshFi` | `0x80203244` | `src/game/DynamicMesh.cpp` | 70 of 165 | Paired-single skinning, one bone for each vertex |
| `SkinTwoBones__12CDynamicMeshFi` | `0x802034D8` | `src/game/DynamicMesh.cpp` | 130 of 251 | The same with two bones |
| `SkinThreeBones__12CDynamicMeshFi` | `0x802038C4` | `src/game/DynamicMesh.cpp` | 205 of 331 | The same with three bones |
| `Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride` | `0x800F5454` | `src/game/Anim.cpp` | 150 of 1749 | Paired-single matrix product, one inline helper of 50 instructions used three times |

Everything else in these functions is C++. The square roots live in two inline
helpers, `PairedSqrtEstimate` and `PairedInvSqrt`. The four skinning functions were approved on 2026-12-24 by the coordinating
session, under the authority that the project owner delegated to it (`AGENTS.md`). The project owner confirmed them as final on 2026-12-26.

**Why there is a rule at all:** early in the project, agents used assembly as a shortcut to a match. The rule stops that. Assembly that the
original had, shown by evidence and listed here, is the correct source, and such a function counts as fully matched.

## Dolphin SDK functions

The SDK's register, cache, exception and matrix code was written in assembly. The
project owner approved these functions as a group on 2026-12-22, so a new one needs
no separate approval if **all** of these are true:

- The unit is Dolphin SDK code, built with CodeWarrior.
- The retail function contains instructions that the compiler never emits from C++
  (privileged, cache-control, synchronization or paired-single instructions), or uses
  registers in a way it never does (reads `r1`, jumps to another function without a
  frame). A near match is not evidence.
- A function that is mostly C++ stays C++, with an `asm` block for only the
  instructions that need it. A lone `sync` is the `__sync()` intrinsic, not asm.
- The body is written from the retail disassembly, not copied from `tools/ref/`.
- The function has a row here and its exact count in `ASM_EXCEPTIONS`.

Game code still needs approval function by function.

| File | Function | Asm instructions | Evidence in the retail code |
|---|---|---:|---|
| `PSMTXMultVec` | `PSMTXMultVec` | 21 of 21 | `psq_l`, `ps_madd`, `ps_sum0`, `psq_st` |
| `PSMTXMultVec` | `PSMTXMultVecSR` | 21 of 21 | `psq_l`, `ps_mul`, `ps_sum0`, `ps_madd`, `psq_st` |
| `sdk_ai` | `__AICallbackStackSwitch` | 22 of 22 | saves `r1` and loads another stack pointer into it |
| `sdk_axfx_reverb` | `HandleReverb` | 237 of 237 | `stfiwx`; saves `f14`-`f20` upwards below the saved GPRs' normal place; one compare result kept in `cr7` across the loop |
| `sdk_db` | `__DBExceptionDestination` | 4 of 4 | `mfmsr`, `mtmsr` |
| `sdk_gx_transform` | `WriteMTXPS4x3` | 13 of 13 | `psq_l`, `psq_st` |
| `sdk_gx_transform` | `WriteMTXPS3x3from3x4` | 13 of 13 | `psq_l`, `psq_st` |
| `sdk_gx_transform` | `WriteMTXPS4x2` | 9 of 9 | `psq_l`, `psq_st` |
| `sdk_mtx` | `PSMTXIdentity` | 8 of 11 | `psq_st`, `ps_merge01`, `ps_merge10` |
| `sdk_mtx` | `PSMTXCopy` | 13 of 13 | `psq_l`, `psq_st` |
| `sdk_mtx` | `PSMTXConcat` | 51 of 51 | `psq_l`, `ps_muls0`, `ps_madds1`, `ps_madds0`, `psq_st` |
| `sdk_mtx` | `PSMTXInvXpose` | 50 of 50 | `psq_l`, `ps_merge10`, `ps_mul`, `ps_msub`, `ps_sub`, `ps_madd` ... |
| `sdk_mtx` | `PSMTXTrans` | 10 of 13 | `psq_st` |
| `sdk_mtx` | `PSMTXScale` | 8 of 10 | `psq_st` |
| `sdk_os` | `__OSDBIntegrator` | 9 of 9 | `mtmsr` |
| `sdk_os` | `__OSDBJump` | 1 of 1 | `bla 0x60`: an absolute call to low memory |
| `sdk_os` | `OSExceptionVector` | 39 of 39 | `mtsprg`, `mfsprg`, `mfcr`, `mfxer`, `mfsrr0`, `mfsrr1` ... |
| `sdk_os` | `OSDefaultExceptionHandler` | 22 of 22 | `mfspr`, `mfdsisr`, `mfdar` |
| `sdk_os_alarm` | `__OSPSInit` | 2 of 14 | `sync`, `mtspr` |
| `sdk_os_alarm` | `DecrementerExceptionHandler` | 20 of 20 | `mfspr` |
| `sdk_os_cache` | `DCEnable` | 5 of 5 | `sync`, `mfspr`, `mtspr` |
| `sdk_os_cache` | `DCInvalidateRange` | 12 of 12 | `dcbi` |
| `sdk_os_cache` | `DCFlushRange` | 13 of 13 | `dcbf`, `sc` |
| `sdk_os_cache` | `DCStoreRange` | 13 of 13 | `dcbst`, `sc` |
| `sdk_os_cache` | `DCFlushRangeNoSync` | 12 of 12 | `dcbf` |
| `sdk_os_cache` | `DCZeroRange` | 12 of 12 | `dcbz` |
| `sdk_os_cache` | `ICInvalidateRange` | 14 of 14 | `icbi`, `sync`, `isync` |
| `sdk_os_cache` | `ICFlashInvalidate` | 4 of 4 | `mfspr`, `mtspr` |
| `sdk_os_cache` | `ICEnable` | 5 of 5 | `isync`, `mfspr`, `mtspr` |
| `sdk_os_cache` | `__LCEnable` | 51 of 51 | `mfmsr`, `mtmsr`, `dcbt`, `dcbst`, `mfspr`, `mtspr` ... |
| `sdk_os_cache` | `LCDisable` | 10 of 10 | `dcbi`, `mfspr`, `mtspr` |
| `sdk_os_cache` | `LCStoreBlocks` | 9 of 9 | `mtspr` |
| `sdk_os_cache` | `LCQueueWait` | 6 of 6 | `mfspr` |
| `sdk_os_context` | `__OSLoadFPUContext` | 73 of 73 | `mtfsf`, `mfspr`, `psq_l` |
| `sdk_os_context` | `__OSSaveFPUContext` | 74 of 74 | `mffs`, `mfspr`, `psq_st` |
| `sdk_os_context` | `OSLoadFPUContext` | 2 of 2 | `addi` and a jump without a frame: CodeWarrior always calls |
| `sdk_os_context` | `OSSaveFPUContext` | 2 of 2 | `addi` and a jump without a frame: CodeWarrior always calls |
| `sdk_os_context` | `OSSetCurrentContext` | 23 of 23 | `mfmsr`, `mtmsr`, `isync` |
| `sdk_os_context` | `OSSaveContext` | 32 of 32 | `mfspr`, `mfcr`, `mfmsr`, `mfxer` |
| `sdk_os_context` | `OSLoadContext` | 54 of 54 | `mtspr`, `mtxer`, `mfmsr`, `mtmsr`, `mtsrr0`, `mtsrr1` ... |
| `sdk_os_context` | `OSGetStackPointer` | 2 of 2 | reads the stack pointer |
| `sdk_os_context` | `OSSwitchFPUContext` | 33 of 33 | `mfmsr`, `mtmsr`, `isync`, `mtsrr1`, `mtsrr0`, `mtxer` ... |
| `sdk_os_interrupt` | `OSDisableInterrupts` | 5 of 5 | `mfmsr`, `mtmsr` |
| `sdk_os_interrupt` | `OSEnableInterrupts` | 5 of 5 | `mfmsr`, `mtmsr` |
| `sdk_os_interrupt` | `OSRestoreInterrupts` | 9 of 9 | `mfmsr`, `mtmsr` |
| `sdk_os_interrupt` | `ExternalInterruptHandler` | 20 of 20 | `mfspr` |
| `sdk_os_memory` | `Config24MB` | 32 of 32 | `isync`, `mtdbatu`, `mtdbatl`, `mtibatu`, `mtibatl`, `mfmsr` ... |
| `sdk_os_memory` | `Config48MB` | 32 of 32 | `isync`, `mtdbatu`, `mtdbatl`, `mtibatu`, `mtibatl`, `mfmsr` ... |
| `sdk_os_memory` | `RealMode` | 6 of 6 | `mtsrr0`, `mfmsr`, `mtsrr1`, `rfi` |
| `sdk_os_reboot` | `Run_80035694` | 4 of 16 | `sync`, `isync` |
| `sdk_os_reset` | `Reset` | 28 of 28 | `mfspr`, `mtspr`, `isync`, `sync`, `mftb` |
| `sdk_os_sync` | `SystemCallVector` | 8 of 8 | `mfspr`, `mtspr`, `isync`, `sync`, `rfi` |
| `sdk_os_time` | `OSGetTime` | 6 of 6 | `mftb` |
| `sdk_os_time` | `OSGetTick` | 2 of 2 | `mftb` |
| `sdk_ppc` | `PPCMfmsr` | 2 of 2 | `mfmsr` |
| `sdk_ppc` | `PPCMtmsr` | 2 of 2 | `mtmsr` |
| `sdk_ppc` | `PPCMfhid0` | 2 of 2 | `mfspr` |
| `sdk_ppc` | `PPCMthid0` | 2 of 2 | `mtspr` |
| `sdk_ppc` | `PPCMfl2cr` | 2 of 2 | `mfspr` |
| `sdk_ppc` | `PPCMtl2cr` | 2 of 2 | `mtspr` |
| `sdk_ppc` | `PPCMtdec` | 2 of 2 | `mtdec` |
| `sdk_ppc` | `PPCSync` | 2 of 2 | `sc` |
| `sdk_ppc` | `PPCHalt` | 5 of 5 | `sync` |
| `sdk_ppc` | `PPCMfhid2` | 2 of 2 | `mfspr` |
| `sdk_ppc` | `PPCMthid2` | 2 of 2 | `mtspr` |
| `sdk_ppc` | `PPCMfwpar` | 3 of 3 | `sync`, `mfspr` |
| `sdk_ppc` | `PPCMtwpar` | 2 of 2 | `mtspr` |
| `sdk_ppc` | `PPCSetFpNonIEEEMode` | 2 of 2 | `mtfsb1` |
| `sdk_thp_dec` | `__THPDecompressYUV` | 10 of 67 | `mfspr`, `mtspr` (graphics quantization registers) |
| `sdk_thp_dec` | `THPInit` | 12 of 30 | `mtspr` (graphics quantization registers) |
| `sdk_thp_dec` | `InverseDCTTopLuma`, `InverseDCTTopChroma`, `InverseDCTBottom` (inline helpers in `__THPDecompressiMCURow512x448`, `__THPDecompressiMCURow640x480` and `__THPDecompressiMCURowNxN`) | 253, 253, 254 | `psq_l`, `ps_mul`, `ps_madd`, `ps_nmsub`, `ps_merge10`, `psq_st` ... Also 57, 57 and 58 ordinary instructions (`lwz`, `lhz`, `addi`, `add`, `or`, `cmpwi`, `bne`, `mtctr`, `bdnz`): the row and column loops, their pointers and the tests for empty rows. They stand between the paired-single instructions, whose values stay in registers over the whole loop, so they cannot move to C. The rest of the three functions is C. |

### THP Huffman decoder: approved one by one, double check open

These three functions are almost all ordinary integer code, so the group approval does not cover them. The project owner approved them as whole
assembly functions on 2026-12-23, to be **double-checked later**. That the original was assembly from start to end is not proven. Evidence, tests,
block map and checklist: [review note](../analysis-notes/units/sdk_thp_dec/2026-12-23-huffman-asm-review.md).

| File | Function | Asm instructions | Evidence in the retail code |
|---|---|---:|---|
| `sdk_thp_dec` | `__THPHuffDecodeDCTCompY` | 415 of 415 | dead `li r0,20` and three more dead loads of 20; `subfc.` with an unused carry; `andi.` where the compiler gives `clrlwi.` |
| `sdk_thp_dec` | `__THPHuffDecodeDCTCompU` | 426 of 426 | the same dead loads; `subfc.` with an unused carry |
| `sdk_thp_dec` | `__THPHuffDecodeDCTCompV` | 426 of 426 | the same dead loads; otherwise the code of `__THPHuffDecodeDCTCompU` |

## SN Systems debugger stub

`src/game/sn_debugger_stub.cpp` (0x80003380 - 0x80004830) is the part of the SN debugger that
runs on the console. The original is one hand-written assembly file. The project owner approved
0x800035C0 - 0x80004830 on 2026-12-22, and 0x80003380 - 0x800035C0 on the same day where assembly
is the only way to match. For that part, C++ versions were compiled with ProDG and CodeWarrior first:
neither gives these instructions. The eight functions that are a lone `blr` are C++. The approval does
not cover other SN library code (the next section has its own). Every function in the table is assembly in full. It is file-scope `asm`, because ProDG cannot compile a function
without a prologue.

| Function | Asm instructions | Evidence in the retail code |
|---|---:|---|
| `snFileserver` | 63 | reads `r31` unset, never returns |
| `cmdFS_ACK` | 21 | reads `r31` unset, ends in jumps without a frame |
| `cmdFS_STOP` | 5 | jumps into the middle of `snFileserver` |
| `snInitFileserver` | 29 | addresses with `lis @h`/`ori @l`, into code that it overwrites |
| `snFileserverNotAvailable` | 11 | `lis @h`/`ori @l` between the prologue and the call; 11 instructions where both compilers give 12 |
| `PCinit` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `PCcreat` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `PCopen` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `PCclose` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `PCread` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `PCwrite` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `PClseek` | 1 | a lone jump into another function; both compilers make a call with a frame |
| `SNCopyMemory` | 22 | part of the same file; its loops use `lwzu`/`stwu` with a pointer compare |
| `DBcallback` | 33 | reads the state address with `lis @h`/`ori @l` |
| `EnableMetroTRKInterrupts` | 20 | saves `lr` before `stwu`, addresses with `ori @l` |
| `SNDebugInit` | 82 | two different epilogues, `r31` saved after the first exit |
| `SNCommandLoop` | 49 | loads `r1`, never returns, branches to itself as a loop |
| `SNCommsError` | 6 | returns through `r30` without saving it |
| `cmdStop` | 17 | returns through `r30`, reads `r31` unset |
| `cmdRecvRegs` | 17 | returns through `r30`, reads `r31` unset |
| `cmdSendRegs` | 21 | returns through `r30`, reads `r31` unset |
| `cmdRecvMem` | 38 | returns through `r30`, reads `r31` unset |
| `cmdSendMem` | 52 | returns through `r30`, reads `r31` unset |
| `cmdSendStatus` | 16 | returns through `r30`, reads `r31` unset |
| `cmdModuleList` | 41 | returns through `r30`, reads `r31` unset |
| `cmdModuleList_unreachedError` | 1 | a lone jump into another function |
| `cmdThreadList` | 75 | returns through `r30`, reads `r31` unset |
| `cmdThreadList_unreachedReturn` | 4 | returns through `r30` |
| `cmdGo` | 52 | loads every register, `rfi` |
| `lbl_80003E4C` | 13 | the command table: 13 addresses between the functions |
| `SNRestoreSpecialRegs` | 17 | `mtspr`, `mtsrr0`, `mtsrr1` |
| `SNRestoreFloatRegs` | 113 | `mtmsr`, `isync`, `psq_l` |
| `SNSaveFloatRegs` | 113 | `mtmsr`, `isync`, `psq_st` |
| `SNSaveSpecialRegs` | 133 | `mfspr`, `mfsr`, `mfsprg`, `mfdar` |
| `SNExceptionVector` | 75 | `mfsrr0`, `rfi`, four data words, position-independent start |
| `SNHandleException` | 72 | takes the state in `r3` and `r31`, ends in a jump to the command loop |
| `SNInstallVectors` | 39 | copies the code of `SNExceptionVector` by address |
| `ISIentry` | 11 | `mtsprg`, a second entry point in the middle |
| `SNSaveContext` | 47 | `mfsrr0`, `mfsprg`, ends in a jump |

## SN Systems runtime functions for CodeWarrior code

`src/game/sn_runtime_helpers.cpp` (0x800048A0 - 0x80004904) gives CodeWarrior-built code its runtime functions. The
original is one assembly file in SN's library (`tealeaf.o` in `libsn.a`, as the RE4 project also found). The project owner
approved these eight functions on 2026-12-22. Every function is assembly in full, at file scope.

| Function | Name | Asm instructions | Evidence in the retail code |
|---|---|---:|---|
| `__cvt_fp2unsigned` | `__cvt_fp2unsigned` | 18 | separate `addi` for the constant's address; six SN compilers all fold it into the `lfd` |
| `__shr2u` | `__shr2u` | 1 | a lone jump into libgcc; the compilers make a call with a frame |
| `__div2i` | `__div2i` | 1 | the same |
| `__shl2i` | `__shl2i` | 1 | the same |
| `__mod2i` | `__mod2i` | 1 | the same |
| `__shr2i` | `__shr2i` | 1 | the same |
| `__div2u` | `__div2u` | 1 | the same |
| `__mod2u` | `__mod2u` | 1 | the same |

## SN Systems start-up code

`src/game/sn_startup.cpp` (0x80003100 - 0x800032A0, section `.init`) is the first code that runs. The project owner approved its three
functions on 2026-12-26. They are assembly in full, at file scope, like the other SN library code above.

| Function | Asm instructions | Evidence in the retail code |
|---|---:|---|
| `__start` | 64 | sets `r1`, `r2` and `r13` with `lis`/`ori`, writes `msr`, `srr0` and `srr1`, ends in a jump to `exit`; no compiler prologue |
| `InitArgumentsFromBI2` | 27 | returns two values, in `r3` and `r4`; called only by `__start`; two addresses built with `lis`/`addi` for one load or store |
| `__init_hardware` | 8 | writes `msr`; keeps the return address in `r31` without saving that register |

- **What it does:** sets the stack and the small data bases, turns on floating point and the caches, connects to SN's debugger if there is one, starts the
  operating system and calls `main`.
- **Not a guess:** the instructions are those of the game. The file name and the purpose of three addresses in its data are INFERRED.
- **Levers:** none was measured. No C++ statement sets the stack pointer or `r13`. Only `InitArgumentsFromBI2` could be written in C++ in part, but not with two results.
- **Bug of the original:** both `memset` calls in `__start` have their arguments one register too far, with a size of 0, so they clear nothing.
- **Port:** leave the file out. The C runtime of the platform starts the program.

## Evidence

### Square roots (`x_sqrt__Ff`, `x_asin__Ff`, `x_1oversqrt__Ff`)

- The code uses `ps_rsqrte`, `ps_res`, `ps_mul` and `ps_sub` on plain `float`
  values. Standard C++ has no way to ask for them.
- All three functions run the same sequence on the same fixed registers
  (`f0`-`f3`), although the code around them is different.
- Inputs are moved out of those registers first (`fmr f10,f1`), and the constants
  land in `f11`-`f13`. That is what GCC does when an `asm` block lists `f0`-`f3`
  as clobbered.
- SN's paired-single builtins (`__builtin_ps_*`) were tried first. They emit the
  right operations, but the compiler picks other registers and another order,
  and all three functions come out the wrong size.
- With the asm block, `x_1oversqrt__Ff` matched on the first attempt, and the other
  two matched after changes to the C++ around it.

### Out-of-memory trap (`x_MemoryInit`)

- The loop that looks for the largest free block contains the word `0x00000001`
  at `0x80136A24`. It is not a valid PowerPC instruction, so it stops the console.
- No C++ statement compiles to it. It is reached only when the size drops to zero.

### Bone matrices (`Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride`)

- The same 50 instructions stand in three places of the function, in the same order and on the same registers `f0`-`f13`. The compiler does not repeat its
  register choice like that in different surroundings.
- The block starts with a write to GQR7 (`mtgqr 7,r0`), and all its loads and stores use GQR7. No built-in writes that register, and the compiler's own code uses GQR0.
- Built-ins were tried first: with `__builtin_ps_*` 367 of 1749 instructions differ, with the block 0. The rest of the function is C++.
- The block does not name `r0` or memory as changed: with `r0` named, 10 instructions differ. Evidence and tests: `analysis-notes/units/anim/2026-12-24-evaluate-asm-request.md`.
- **Port:** replace the helper `multiply` with a C++ loop; the comment above it gives the formula. It is an ordinary product of affine matrices.

### Vertex skinning (`SetSkinningFormats__12CDynamicMeshFv`, `SkinOneBone__12CDynamicMeshFi`, `SkinTwoBones__12CDynamicMeshFi`, `SkinThreeBones__12CDynamicMeshFi`)

- `SetSkinningFormats__12CDynamicMeshFv` writes two graphics quantization registers. No C++ statement does that. The values are ordinary bit fields in C++.
- The other three use `psq_l`, `psq_lu`, `psq_st` (the vertices with the formats in GQR6 and GQR7) and `ps_madds0`, `ps_madds1`, `ps_muls1`. That
  alone does not prove assembly: the compiler emits all of them through its built-ins. The evidence is the **fixed registers**. All
  three functions use `r14`-`r20` for the same roles and `f24`-`f31` for the vertex and the results, although `f8`-`f13` are free in `SkinOneBone__12CDynamicMeshFi`.
- Built-ins (`__builtin_ps_*`, `__builtin_psq_*`), measured on 2026-12-24 in `SkinOneBone__12CDynamicMeshFi`. Instructions different of 165:

  | Form | Different | Ours has |
  |---|---:|---|
  | Empty body | 164 | 1 |
  | Vertex block with `psq_l`, pointer stepped before each load; the two morph blocks stay asm | 65 | 174 |
  | The same with `psq_lu` | 65 | 174 |
  | Vertex block with plain loads of the matrix rows and `psq_l` at `in`, `in + 2`, `in + 4`; morph blocks stay asm | 61 | 170 |
  | That form, and the two morph blocks with built-ins too: no asm | 148 | 162 |
  | Asm blocks (the present source) | 0 | 165 |

  The arithmetic of the vertex loop comes out as the same operations in the same order, but in `f0`-`f13`, never in `f24`-`f31`. `__builtin_psq_l` and
  `__builtin_psq_lu` always address `0(rX)` with an `addi` before it, where retail has `psq_l f1,8(r14),1,0` and `psq_lu f24,8(r20),0,6`. Without
  asm the frame is 80 bytes and saves no float register; retail has 176 bytes and saves `f24`-`f31` and `r14`-`r31`. The other two functions
  were not measured with built-ins. A form that nobody tried could still be closer. The project owner knows this and closed the question on 2026-12-26.
- The original was C++ with GCC asm blocks, not whole assembly functions. The blocks use the same registers in all
  three functions, and the code around them has a compiled prologue and compiled register choices. With three blocks in each function
  (first morph target, further morph targets, the vertices) and C++ for the rest, all three match exactly.
- The blocks name no `"memory"` change, and the last one in `SkinThreeBones__12CDynamicMeshFi` does not name `r19`. Both follow from retail: `morphs->sets` is
  loaded once before a loop that contains a block, and `count` is in `r18`, not `r19`. Both are harmless with this compiler.
- **Port:** replace all four. `SetSkinningFormats__12CDynamicMeshFv` only sets formats (floats in, `s16` out with `vertexShift` and 14 bits of fraction), and
  the others become plain C++ loops. The comment above each block gives the formula.

## Adding an exception

Assembly is the last resort, not a way to finish a near match. Before you ask:

1. Show that the original was assembly. Good evidence: instructions the compiler
   never emits from C++, fixed registers repeated across functions, or a raw data
   word in the code. "I could not find the C++" is not evidence.
2. Try the compiler's own builtins and record the result.
3. **Get the project owner's approval** for that function by name (Dolphin SDK
   functions: see the group approval above).

Then:

1. Keep the asm as small as possible: only the instructions that need it, in an
   inline helper if it is used more than once. Use operands (`%0`, `"f"(x)`) for
   inputs and outputs. No `register ... asm("rN")` pins and no empty constraints.
2. Put a comment above it: `// ASM EXCEPTION (docs/asm-exceptions.md): <reason>`.
3. Add the function and its exact instruction count to `ASM_EXCEPTIONS`.
4. Add a row and an evidence section here. `tests/test_asm_exceptions.py` fails if
   a listed function is missing from this page.
5. Run every gate in `AGENTS.md`. `asmcheck.py` must report `0 asm instructions`
   plus the allowed count.

Register pins and empty constraints are not in this list: no unit has them since 2026-12-22.
