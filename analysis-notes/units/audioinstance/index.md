---
unit: game/AudioInstance
symbol: AudioInstance (35 functions)
status: matched
score: 35/35
updated: 2026-12-23
levers: [inline-accessor-per-test, offset-variable-walk, constant-through-inline-parameter, named-object-shares-slot, or-assign-of-call-result]
---

# AudioInstance

## Summary

Acclaim `AAA_Lib\AudioInstance.cpp` (Quagmire engine). 35 functions, 7,929 instructions, text 0x8013B9A8-0x8014358C. It was `Matching` only through a
top-level asm block, demoted on 2026-12-17. The source was written again on 2026-12-23 on the classes of `src/game/audio_driver.hpp`, which the six matched
audio units share. All 35 functions match in pure C++98, without exceptions.

Details: [playback functions](2026-12-23-playback.md), [setup, values and variations](2026-12-23-values.md).

Names and signatures are in the unstripped PS2 build (`tools/names/ps2_disasm.py`). No other project has decompiled this library.

## Faults of the original that the source keeps

A port may want to correct them. All four were read in the matched source.

- `FillPlayingList` sets `selection` back to null and writes through it, if `FillEligibleList` did not run before.
- `RestoreDefaultModulatorValue(PARM_9)` sets parameter 8. The case `PARM_ALL` is separate.
- `Get3DParameterModulatorValue` exchanges the parts 2 (distance) and 3 (cone), compared with `Set3DParameterModulatorValue`.
- `QueueInstance`, list types 129 and 130: when the weights differ, it chooses an item and does not play it.

## What is known

- **Flag:** `-mps-float`. Six functions save float registers. `SetModulatorValue` leaves 8 bytes of its frame unused (`stmw r25,20(r1)`), as the flag does.
- **Offset 72 has two uses.** For a list it is the loaded table (`table`): the variances (`VARIANCE_IDVAL`), then the items. An item is an instance pointer
  and one value for each variance. Types 129, 130 and 135 have one more number. For a stream of a sequence it is the list that owns it (`list`).
- **Values:** offsets 24, 36 and 44 are volume, pan and pitch as set; 32, 40 and 48 include the default of the object. Parameter 7 (92) is the chance that a random list plays the
  item, 8 (96) the delay before the start in seconds, 9 (100) its random spread, 11 (52) the fade-in time, 12 (56) the fade-out time. `field104` counts how often a list chose the item.
- **Names:** `symbols.txt` had `RestoreDefaultModulatorValue` on 0x80141A50, which only sets the 3D parameters. The PS2 order and sizes, and the calls in
  `audio_platform` (parameter 13 = all for one, 7 = all 3D parameters for the other) show that it is `Restore3DDefaultModulatorValue`. The other one is 0x80141D88.
  `fn_80141890` is `GetModulatorValue`, `fn_80143370` is `RampModulatorValue`. `fn_80143180` fills 12 bytes for a caller and has no PS2 counterpart.
- **Pause and resume:** `symbols.txt` had `PausePlayback`/`ResumePlayback` and `CallBack_Paused`/`CallBack_Resumed` exchanged. 0x8013D5BC sets the state to paused and `AAA_PauseAll` reaches it; the PS2
  build has the same order and tests event 8 in `CallBack_Paused`. `AudioDriver::PauseAll`/`ResumeAll` and the two event names in the driver source followed the mistake. All are corrected.
- **Data:** the unit owns the constants 0x802723C8-0x802724A0 and nothing else. `m_FrameTime` (`.bss`) belongs to `AudioDriver`: its static initializer is in `audio_driver`.
- The names of members, parameters and enum values are descriptive guesses. A change of `audio_driver.hpp` needs a new check of the six matched units.

## Attempts

- 2026-12-17: Demoted from asm-backed `Matching`. Progress cost: matched code
  16.89% → about 15.59% of the DOL; game category 17.42% → about 16.08%.
- 2026-12-23: removed the unit's `.data` claim (0x802A4A20-0x802A678C) from `splits.txt`; the source is unchanged. Data follows the order of the code, and this
  range holds the variables of many other files, from `deity` to `audio_spu_memory`. The retail code of this unit reads only `_g_GameAllocator` and
  `DriverPointer__11AudioDriver` there, and neither place fits this file. With the claim, dtk reports a cyclic link order when `machine_connection` owns its
  two flags. The variables at the top of `AudioInstance.cpp` belong to other files and should go when the unit is worked on.
- 2026-12-23: new source and corrected header; the old draft and `AudioInstance.hpp` are removed. The 13 functions under 100 instructions: `range_check.py` →
  EXACT 12, CONST 1 (`RampModulatorValue`, only the place of its constants), FAIL 0. The six matched audio units have the same code as before, 156/156. DOL SHA-1 OK.
- 2026-12-23: the other 22 functions, by two agents (8 playback, 14 values), then joined. `verify_unit.py` 35/35, `asmcheck.py` 0, DOL SHA-1 OK, `lint_fakes.py` 0. Promoted to `Matching`.

## Sources

