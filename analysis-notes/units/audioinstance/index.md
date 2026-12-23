---
unit: game/AudioInstance
symbol: AudioInstance (35 functions)
status: open
score: 0/35 (demoted)
updated: 2026-12-23
levers: []
---

# AudioInstance

## Summary

Acclaim `AAA_Lib\AudioInstance.cpp` (Quagmire engine). 35 functions, 7,929
instructions, plus a 7.5 KB data section. Was `Matching` only through a
top-level asm block; demoted to `NonMatching` on 2026-12-17 and the asm was
removed (the retail disassembly is in `build/GJXP51/asm/` after a local build). The source now
holds the earlier partial C++ attempt (12 of 35 symbols), which compiles for GC.

No other project has decompiled this library. Real names and signatures for
every function are in the unstripped PS2 build
(`tools/ref/vexx_ps2/`), and the Red Star Xbox map
(`Other_Builds/RedStar/default.map`) lists about 248 `AudioInstance`
entries. Unnamed GC functions: `fn_80141890` = `GetModulatorValue`,
`fn_80143370` probably `RampModulatorValue` (see
`analysis-notes/runs/ps2-gc-function-matches.tsv`).

Largest functions: `UpdateInstancePlayStatus` (1,688 instructions),
`StartPlayback` (1,010), `QueueInstance` (968). Start with the 13 functions
under 100 instructions.

## Attempts

- 2026-12-17: Demoted from asm-backed `Matching`. Progress cost: matched code
  16.89% → about 15.59% of the DOL; game category 17.42% → about 16.08%.
- 2026-12-23: removed the unit's `.data` claim (0x802A4A20-0x802A678C) from `splits.txt`; the source is unchanged. Data follows the order of the code, and this
  range holds the variables of many other files, from `deity` to `audio_spu_memory`. The retail code of this unit reads only `_g_GameAllocator` and
  `DriverPointer__11AudioDriver` there, and neither place fits this file. With the claim, dtk reports a cyclic link order when `machine_connection` owns its
  two flags. The variables at the top of `AudioInstance.cpp` belong to other files and should go when the unit is worked on.

## Sources

