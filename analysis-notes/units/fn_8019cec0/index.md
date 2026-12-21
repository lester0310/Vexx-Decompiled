---
unit: game/fn_8019cec0
symbol: fn_8019CEC0
status: matched
score: 356/356
updated: 2026-12-21
levers: [loop-counter, register-allocation, loop-motion, mps-float]
---

# fn_8019CEC0

## Summary

Sets up the mini-game referee, shadow actors and players. Promoted with `-mps-float`. All 1,424 bytes match after relocation checks.

## Attempts

- 2026-12-21: Shared the countdown variable across both player loops and initialized it before the float and index. Removed volatile from the byte copy. Corrected the object key and allocation symbol in sym_fixups.json. With the parked -mps-float option and output basename fn_8019cec0.o, verify_unit.py --all reports 345/356 at 1,424 bytes, 0 asm. The default Ninja rule omits that option.

- 2026-12-21: Sharing an unsigned word between the actor byte and later vtable load selects r9. Volatile reads of the level and byte preserve load order. With -mps-float, verify_unit.py --all reports 347/356, first difference 0x2cc. No asm.

- 2026-12-21: 356/356. A single-pass assignment of the remaining count followed by a top-tested countdown keeps GCC from moving the high address of `SpawnShadowVexx` before the loop during partial redundancy elimination. Separating the owner address calculation from the store keeps the two loop passes at 74 and 72 instructions. Both reject moving the high address. Declaring the position buffer and pointer before the loop and copying the three words explicitly restores the register choices and instruction order at 0x2CC. The first store uses the local and the others use the pointer.

## Verification

The configured Ninja object passed `python3 tools/verify_unit.py game/fn_8019cec0 --all` (356/356) and asmcheck (0 instructions). The linked DOL SHA-1 is `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The report and dashboard checks passed.
