---
unit: game/GC_MemoryCard
symbol: MC_PRINT__FUcPce (0x800084BC-0x80009F5C)
status: open
score: 14/15 functions
updated: 2026-12-22
levers: [callee-return-type-argument-order, switch-case-also-tested-before, inline-setter-by-index, constant-in-local, mps-float]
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
