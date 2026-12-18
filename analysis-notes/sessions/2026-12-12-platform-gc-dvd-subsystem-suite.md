# platform_gc_dvd_subsystem_suite: promoted 20/20 (2026-12-12)

Unit: `src/game/platform_gc_dvd_subsystem_suite.cpp` (+ `src/game/GC_DVD.hpp`).
Start of session: 9/20. Promoted in 217641a: all gates pass (verify 20/20, asmcheck 0, main.dol SHA-1 OK, report 100%).

## Commits

| Commit | Result |
| --- | --- |
| e8e1b25 | Globals and `x_printf` strings become `lbl_` externs (14/20) |
| 7e0e07f | `GAMECUBE_Open`, `GAMECUBE_Close` (16/20) |
| a09c260 | `ProcessFilename` via real `x_std::string` members (17/20) |
| 7a6c4f8 | `GAMECUBE_Synchronize` (18/20) |
| 0cb9a9d | `ReadProxy` rewrite reaches retail size (112/136) |
| 806e8ac | `ReadProxy` 136/136 (19/20) |
| 217641a | `GAMECUBE_Read` via inline `CBufferedFile::Read`; promotion |

## Levers

1. **Global `operator new`, not a class-member one.** The file-scope form
   attaches `REG_NOALIAS` to the result, so sched2 can move stack stores past
   the heap stores. Native gcc names it `__builtin_new`; map it to
   `__nw__FUi` in `tools/sym_fixups.json`.
2. **Real `x_std::string` members.** Declare out-of-line constructors,
   `operator=`, `x_to_upper` and `Delete`, plus `m_EmptyData`. Do not use
   inline wrappers over `extern "C"` mangled names. gcc 2.95 manglings need
   fixups to the retail F-suffixed names.
3. **Request pump in `GAMECUBE_Synchronize`.** Retail is
   `if (!empty()) { while (!empty()) { if (Init(...) == 1) return; erase(begin()); } }`.
   A do-while or `break` form rotates the loop and swaps the two
   `fn_80220FC0` stack temporaries (+24 / +28).
4. **ReadProxy wait loops.** Retail matches an inline helper:
   `while (DVDGetDriveStatus() != 0) { do { GC_CheckForReset(); s = DVDGetDriveStatus(); if ((u32)s > 3) cb(s); } while ((u32)s > 3); }`.
   This is the same inner idiom as `GAMECUBE_Synchronize`.
5. **GCSE PRE hoists an OR above an inner loop.** `x_memcpy_pointer(dst, bounce | lead, n)`
   after the wait loop was hoisted to the end of the block before the loop:
   `-dG` shows `PRE/HOIST: ... copying expression`. Its operands were both
   pseudos that the wait loop does not change. The fix is to recompute the
   aligned buffer, `((uintptr_t)buf & ~0x1F) | lead`, at the memcpy instead
   of reusing a `bounce` local. The address is then defined in the same
   block, so the OR is not anticipatable earlier. Loop invariant motion
   still merges the address into one callee-saved register, as retail does.
   PRE still hoists the counter increments, which retail also does.
6. **Allocator priority via a loop copy.** Retail gives `fileOffset` a
   higher register (r29) than `pDest`/`lead` (r28). Advancing a
   `u32 pos = fileOffset;` copy in the chunked loop shortens the parameter's
   live range, which restores retail's r29/r28/r27 order.
7. **Named partial sums decide reassociation.** `pad = (off & 3) + 0x1F; (n + pad) & ~0x1F`
   gives retail's `clrlwi r5; addi r5,r5,31; add r5,n,r5`. An inline
   `(n + (lead + 0x1F))` gets reassociated to `(n + 31) + lead`.
8. **Separate pre-clamp temporary.** `u32 n = min(remaining, 0x10000); u32 chunk = n + ((n + lead + 31) & 31);`
   keeps the pre-clamp value in volatile r5, as retail does. One reused
   `chunk` variable puts it in r31.

## GAMECUBE_Read: the inline-member wrapper lever

Every flat form topped out at 34/36. The best one gave retail's allocation
but read the parameter, not the `want` copy, in `end = want + pos`.
Every flat form that reads the copy lets regmove's copy optimization fold the
copy into the incoming value, so `want` wins r5.

The fix is to make `GAMECUBE_Read` a wrapper:
`return pFile->Read(pDest, bytesToRead);`. `CBufferedFile::Read` is an inline
member in `GC_DVD.hpp`. Inline integration gives the `count` parameter a
fresh pseudo, initialized from the caller's. That reproduces retail's
`mr r11,r5`, with the clamped size in r5 and the add after the size load.
The body ends with `if (n <= 0) return 0;` and then the read, which gives
retail's branch layout (`bgt` to the call). `if (n > 0) {...} return 0;`
inverts it.

**Rule:** when a short function shows a stray parameter copy (`mr rX,rArg`)
that no flat source form reproduces, try writing it as a wrapper over an
inline member or helper with the same parameters.
