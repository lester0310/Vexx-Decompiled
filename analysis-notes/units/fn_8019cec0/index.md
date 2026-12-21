---
unit: game/fn_8019cec0
symbol: fn_8019CEC0
status: pending
score: 347/356
updated: 2026-12-21
levers: [loop-counter, register-allocation]
---

# fn_8019CEC0

## Summary

Sets up the mini-game referee, shadow actors and players. Still NonMatching.

## Attempts

- 2026-12-21: Shared the countdown variable across both player loops and initialized it before the float and index. Removed volatile from the byte copy. Corrected the object key and allocation symbol in sym_fixups.json. With the parked -mps-float option and output basename fn_8019cec0.o, verify_unit.py --all reports 345/356 at 1,424 bytes, 0 asm. The default Ninja rule omits that option.

- 2026-12-21: Sharing an unsigned word between the actor byte and later vtable load selects r9. Volatile reads of the level and byte preserve load order. With -mps-float, verify_unit.py --all reports 347/356, first difference 0x2cc. No asm.

## Blockers

- The compiler hoists the SpawnShadowVexx high address into r23. Retail constructs the address in r6 inside the loop. The changed loop entry also shifts the back edge. Inline call wrappers and equivalent countdown forms did not resolve it.
- The .gcse dump shows PRE inserting HIGH before the loop. A goto countdown allowed CSE2 to rematerialize HIGH, but lost the spawnPoints copy and changed allocation. The structured countdown keeps that copy.
