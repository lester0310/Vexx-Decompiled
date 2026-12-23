---
unit: game/fn_801b8430
symbol: fn_801B8430
status: matching (DOL gate pending)
score: 378/378
updated: 2026-12-23
levers: [real-constructor, integer-mode-pair-return, mps-float, rodata-ownership]
---

# fn_801b8430

## Summary

`Bosses::CMonsterYabu::CMonsterYabu(const char*, const char*, const char*)`, the constructor of the Yabu boss in its monster form. It calls the
creature constructor, sets up the inlined `CBaseYabu` part, the head turning limits, four random timers and a target pointer, and fills two
tables of five (value, variation) pairs. The class and constructor names come from the PS2 build (`__ct__Q26Bosses12CMonsterYabuFPCcPCcPCc`,
0x110700). Member names are offsets, because their meaning is not confirmed.

## Attempts

- 2026-12-23: start, C-style draft with casts. `verify_unit.py` -> `FAIL size 1408/1512`.
- 2026-12-23: rewritten as real classes (`CActor` > `CCreature` > `CBaseYabu` > `CMonsterYabu`) with an initializer list. The vtable stores come from
  the compiler; `tools/sym_fixups.json` maps the vtables and constructors to the retail labels. Size 1432/1512, because `pair` had its own copy constructor.
- 2026-12-23: copy constructor of `pair` removed, and the head limits put in a class whose constructor takes two `const vector3&`.
  Size 1512/1512, `292/378`. Only the frame size (384, retail 424) and the constant offsets differed.
- 2026-12-23: `-mps-float` (frame 424 = 5 saved FPRs x 8 more bytes) and ownership of `.rodata` 0x802828B8-0x80282928. `308/378`.
- 2026-12-23: angles written in degrees times `0.0174532924f`; the decimal values of the draft were wrong in the last bits. `378/378`,
  `.rodata` 0x70 bytes, equal to retail. `asmcheck.py`: 0. `lint_fakes.py`: no blocking finding for this file.

## Blockers

- None known. The full DOL gate was not run in this worktree.

## New levers

| Symptom | Mechanism | Template | Measured |
|---|---|---|---|
| `crclr 4*cr1+eq` before a call that returns a small object through a pointer in `r3`; the result is copied with `lwz`/`lwz`, `stw`/`stw`, and each temporary has its own 8-byte aligned slot | An 8-byte class without its own copy constructor keeps the 64-bit integer mode. It is still returned through a hidden pointer, which the argument count misses, so the call looks variadic. No `(T* out, ...)` declaration is needed | `template <class A, class B> struct pair { A first; B second; pair(); pair(const A&, const B&); };` and `table[i] = make_pair(3.0f, 1.0f);` | With a copy constructor: 1432 bytes, no `crclr`, one shared temporary. Without: 1512 bytes, all opcodes and registers right (both changes of that step together) |
| Two vector temporaries are built on the stack and copied with integer loads, while later vectors of the same object are stored directly | The member object takes the first two as `const vector3&` and builds the others itself | `HeadTurn(const vector3& low, const vector3& high) : m_low(low), m_high(high), m_24(0.0f, 0.0f, 0.0f) {}` | Same step as above |
| An empty `bdnz` loop of 6 after the first vtable store, in all Yabu constructors | `vector3 m_1408[6];` in `CBaseYabu`: `vector3() {}` is empty, the loop stays | Declare the base class with an inline constructor and the array member | Exact here. `fn_801b7c10` has the same loop as an empty `for` |
| Unused bytes above the spill slots, 8 for each saved FPR, although the saves are plain `stfd` | `-mps-float` | Per-unit flag | Frame 384 -> 424 |

The first row explains the `crclr` in `bosses_cnormalyabu1_801b7fc0` and in other units that use `(T* out, ...)`: they may be written with a real return type.
That is not tested.

## Sources

- PS2 disassembly: `python3 tools/names/ps2_disasm.py __ct__Q26Bosses12CMonsterYabu`
- Related: `src/game/fn_801b7c10.cpp` (`CNormalYabu1` constructor, same inlined base part), playbook "Named constants, inline members and masks".
