---
unit: game/fn_8017383c
symbol: fn_8017383C
status: matched
score: 470/470
updated: 2026-12-23
levers: [mps-float, float-literals-own-rodata, setlength-returns-bool, const-local-limit, global-vector-member]
---

# fn_8017383C

## Summary

Moves the player along a wall it sneaks against. The function checks that the wall goes on in the direction of movement. It changes to
state 233 or 234 at an outer corner and to state 230 at an inner corner, and turns the player to the wall. Matched 470/470 by
`verify_unit.py`. The DOL gate was not run in this worktree.

Suggested PS2 name: `CPlayerObject::WallSneakMoveAdvance(CActor&, float)` (0x0016F090, 2068 bytes). The order of calls, the constants and
the branches agree. The matcher list does not have this pair. The same comparison suggests these names (not confirmed further):

| GameCube | PS2 |
|---|---|
| `fn_801733D8` | `WallSneakMode(const CCollision&) const` |
| `fn_80173618` | `WallSneakIdleAdvance(CActor&, float)` |
| `fn_80173F94` | `WallSneakPeekAdvance(CActor&, float)` |
| `fn_80197160` | `WallToSneakAgainst(vector3, const vector3&, CCollision&) const` |
| `fn_8017A820` | `Fall(int)` |

The state numbers on PS2 are one lower (229 for 230, and so on).

## Attempts

- 2026-12-23: rewrote the draft (1684/1880 bytes) from the PS2 structure, with inline vector methods, a by-value `start` argument and float
  literals. `verify_unit.py` → size 1872/1880.
- 2026-12-23: `SetLength` returns `length > 0.0f` and the turn helper copies its limit. → size 1876/1880.
- 2026-12-23: `Yaw(const vector3&)` helper for the `x_atan2` call: fixes the swap of r25 and r26. A reference to `hit.m_normal` and a
  `const float limit` for the pi/4 test: fix the angle test. → 417/470.
- 2026-12-23: `extra_cflags=["-mps-float"]`. Retail has 24 unused bytes for f29-f31. → 429/470. Only one schedule difference was left.
- 2026-12-23: eye height read as `lbl_8031E3C0.y` and not as the scalar `lbl_8031E3C4`. → 436/470; the rest was the missing `.rodata` split.
- 2026-12-23: `.rodata` 0x8027A420-0x8027A440 added to `splits.txt`. → **OK 470/470**. `asmcheck.py` 0, `lint_fakes.py` 0 blocking,
  `.rodata` bytes equal to the retail object (32 bytes).

Failed forms, measured on the final source as instructions that differ (4 of each count are only the spelling `lbl_8031E3C0+4`, which
`verify_unit.py` accepts as the same address):

| Change | Differ | Instructions |
|---|---|---|
| Final source | 4 | 470 |
| `SetLength` returns `void` | 75 | 470 |
| Turn step as `change < 0.0f ? -maxTurn : maxTurn`, or `turn` declared inside the `if` | 25 | 471 |
| `x_atan2__Fff` called directly with the two members | 19 | 470 |
| `m_normal.Dot(hit.m_normal)` without the reference | 11 | 469 |
| `> 0.7853982f` without the `const float` local | 7 | 470 |

An inline `IsAngleLarger(a, b, const float&)` helper is worse: `mfcr`/`rlwinm` appears (472 instructions).

## New levers

- **A global float is loaded too early, before stores to stack vectors, and its `fadds` moves with it.** Retail reads a member of a global
  vector. A scalar `extern float` at a fixed address does not depend on struct stores (`fixed_scalar_and_varying_struct_p` in alias.c),
  so the scheduler moves its load up. A struct member does depend on them. Declare the whole object, also when `symbols.txt` splits it:

  ```cpp
  extern vector3 lbl_8031E3C0;  // symbols.txt also has lbl_8031E3C4, which is its y
  ahead.y += lbl_8031E3C0.y;    // not: extern float lbl_8031E3C4
  ```

  Before: 5 instructions differ. After: 0 (and `verify_unit.py` accepts the different symbol name because the address is the same).
- **`lis rX` of a constant is before a call and its `lfs` after the call.** The playbook has this lever (row "Take the constant's address
  in an earlier block"). Here it also works in the same block: declare `const float limit = K;` just before `if (f(x) > limit)`. In this
  function a `const float` before the enclosing `if` did not work (the `lis` stayed after the call).

## Blockers

- None. The DOL gate is pending.

## Sources

- `python3 tools/names/ps2_disasm.py WallSneakMoveAdvance__13CPlayerObjectFR6CActorf`
- `src/game/fn_8017d100.cpp` (`SetLength`), `src/game/fn_801733d8.cpp` (collision and player layout)
