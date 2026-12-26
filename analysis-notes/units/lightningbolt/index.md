---
unit: game/lightning
symbol: lightning
status: matched
score: 19/19
updated: 2026-12-23
levers: []
---

# lightning

## Summary

`CLightning`: a main branch of nodes between two actors, with side branches, drawn as swooshes. 0x800E0D24-0x800E2014, `-mps-float`.
All 19 functions match and the unit is promoted.

## Attempts

- 2026-12-23: written from an empty file. `range_check.py`: 13 EXACT, 6 CONST, 0 FAIL. `verify_unit.py --all`: 13/19. No DOL build.
  - `UpdateBranch` 433 words, equal except for constant addresses. What it needed: components as `float`, not `vector3`; `x, y, z` shared by the random target
    and the new offset; one `distance` set to 0 before the loop; `static const float turn`; the division in an inline function with reference parameters (`most / turn`
    in place: 411/433). A plain `static float turn` loads its address after the call to `x_sin`, retail before it.
  - Static initializer: `link() : next(0), previous(0)` and `next` assigned before `previous`. The other order: 2 or 3 lines differ.
  - `fn_800E1CD0`: `if / else if` that sets `found`. `||` in one `if`, or a direct `return`: 17/26.
  - `SwooshifyBranch`: `angle = 0` is set before the time is read (96/112 in the other order).
- 2026-12-26: CLightning is a real class on the shared CActor (lightning.hpp); the compiler writes its method table (0x802AB6D8 block, 792 bytes, unit LightningBolt_table). All functions stay exact.

## Blockers

- Retail `.rodata` has one unread zero word at 0x80268B7C, between the constants of the static initializer (0x80268B74, 0x80268B78) and that of the
  `CBranchNode` constructor (0x80268B80). Ours has the constructor's zero at 0x80268B7C. All other `.rodata` bytes are equal.
  - INFERRED cause: an inline function that the original linker removed, for example the separate copy of the `CBranch` constructor, which also uses 0.0.
  - Not tested. A named constant is probably written too early (before the static initializer). If only a stand-in function works, that needs approval as for `GC_Engine`.
- For a promotion: add `.bss` 0x8030A058-0x8030A098 to `splits.txt`. The names `turn.99` and `_.tmp_0.100` in `sym_fixups.json` change when declarations are added.
- 2026-12-23: promoted, 19/19. The unread zero at 0x80268B7C is the first word of a static `sNodeZero[2]`; the `CBranchNode` constructor reads the second.
  A static array is written after the constants of the static initializer, an `extern const` before them. A member initializer list or `vector3(zero, zero, zero)` does not match with it;
  `Set` calls with one local `zero` do. INFERRED: the array; retail shows only the two words. `.bss` 0x8030A058-0x8030A098 added.
  The nine default values at 0x80268ACC need their own symbols, because `link_events_part2` reads them. DOL SHA-1 OK.

The source file was `lightning.cpp` until 2026-12-26; it is `LightningBolt.cpp` now.
