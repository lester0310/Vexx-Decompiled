---
unit: game/GC_MemoryCard
symbol: MC_PRINT__FUcPce (0x800084BC-0x80009F5C)
status: matched
score: 15/15 functions
updated: 2026-12-22
levers: [callee-return-type-argument-order, switch-case-also-tested-before, inline-setter-by-index, constant-in-local, mps-float, 64-bit-field-register-pair]
---

# GC_MemoryCard

Memory card manager (`PS2MemoryUnitManager` in the PS2 version).

## Attempts

- 2026-12-22: split from `platform_boot_hardware_init_suite`. Each original file repeats the `x_debug.hpp` strings at the
  start of its constants, which gives the boundaries (see the session note `2026-12-22-span-10-boot-split.md`).
- 2026-12-22: not read yet. The source still has the old empty stubs.
- 2026-12-22: **14/15.** The whole unit is rewritten as the manager class with its state machines (mount, format, save, load, delete) and the
  sector reader and writer. Points that were not obvious:
  - `CARD_BUSY` leaves the state early and is also listed in the group of known results in the `switch` that follows. The second listing
    changes the compare tree (`cmpwi cr7` is reused).
  - Library functions whose result is ignored must still be declared with it (`char* x_strncpy`, `s32` for `_STDIO_Seek` and `fn_8000B12C`).
    With `void` the arguments are set up in another order.
  - `divw` by a constant 24 comes from an inline read helper that divides by its `size` parameter.
  - Deleting an entry goes through an inline setter of `SavedGames` that takes the index, with -1 passed from a local.
  - **Open: `fn_80008508`, the constructor (0.74).** In the loop that constructs `units`, retail keeps four separate constants in r25, r26,
    r28 and r29 (-1 for the id, 0 for +68, +96 and +100). Ours always shares one zero. About 250 forms gave the same result: initializer
    list or assignment, any order, nested or flat icon data, default arguments, setters with parameters, locals. Its later stores
    also suggest one inline reset of the transfer state that includes +216 and +220.
  - This unit, `GC_MemoryUnit` and `platform_dvd_memory_bridge` share one constant section in retail (0x80258108 on), so they are probably one original file.
- 2026-12-22: **matched, 15/15, and promoted.** The constructor `fn_80008508`:
  - The "separate constants" in r28 and r29 are one **64-bit zero**: +96 is a single `s64`, not two words. That also explains the bigger frame.
    The name `serialNumber` is a guess (the SDK's card serial number is 64-bit); only its reset is seen. `icon` in `MemoryUnit` was wrong.
  - One inline `Reset` clears the transfer, +284 and +288 included. `bScanning` is cleared before +64.
  - Equal 32-bit constants in a loop are always merged by `combine_movables` in `loop.c`, unless they are also live outside the loop. So
    no order or initializer form could have worked.
- 2026-12-26: joined with `GC_MemoryUnit` and `platform_dvd_memory_bridge` (0x800084BC-0x8000B318, 77 functions, 77 exact). Evidence: one block of x_debug strings (0x80258108).
  All raw offsets are fields of `GCMemoryUnitManager` now. The file owns `.rodata` 0x80258108-0x80258448 and `.data` 0x8029CA30-0x8029CA4C (names of the commands).
  The order of the texts shows that the original had the small functions in another order. So the texts are named arrays in retail's order.
  The handlers are methods in the original (pointers to methods at 0x80258304). Here they are plain functions, and `HandlerWords` is the pointer as the compiler stores it.
