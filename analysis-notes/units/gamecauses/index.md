# GameCauses

- **Source:** `src/game/GameCauses.cpp`, with `game_causes.hpp` and `link_types.hpp`. The file name is from the PS2 build.
- **Range:** 0x8015F474-0x8015FCBC, 17 functions; `.rodata` 0x80275AF0-0x80275C78; `.bss` 0x8031D08C-0x8031D094
- **Status:** Matching, 17/17

## Attempts

- 2026-12-25: joined from 17 units (`fn_8015f474` to `fn_8015fc90`) on the real `CLinkCause`. No exception. The four property tables are in the source, and five method tables are compared with retail.
  - `ConditionIsTrue`: plain loops over an iterator with small inline functions (`Current`, `Cause`). The old `do { } while (0)` blocks and dead pointers are gone.
  - The bits of a hit are one expression, `(a ? 1 : 2) | (b ? 4 : 8) | (c ? 16 : 32)`. With `kinds |= ...` in steps: 53/156.
  - `HasBit` builds the mask in a variable. `bits & (1 << n)` directly becomes a shift to the right.
  - INFERRED: what the three properties of a hit mean, and the names of the members `m_only` and `m_kinds`.
  - `link_types.hpp`: `CActor` has its level and `dynamic_cast_info` now.
