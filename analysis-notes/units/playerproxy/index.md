# PlayerProxy

- **Source:** `src/game/PlayerProxy.cpp`, on the real `CActor`. The file name is from the PS2 build.
- **Range:** 0x8019A1C0-0x8019A480, 10 functions; `.rodata` 0x8027D340-0x8027D3D8 (only the usual strings); `.bss` 0x8031E740-0x8031E748
- **Status:** Matching, 10/10

## Attempts

- 2026-12-25: joined from 10 units (`fn_8019a1c0` to `fn_8019a454`). No exception. The method table is compared with retail.
  - `PlayAnyModeAnimation` calls the virtual `GetAnimationTransitionInfo` of the player. The modes are read with `IsNull() ? 0 : ...`; `Get() ? ... : 0` gives 24/56.
  - The two helpers for the modes are not members: GCC would keep separate copies of them.
