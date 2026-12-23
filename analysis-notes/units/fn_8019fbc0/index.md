---
unit: game/fn_8019fbc0
symbol: fn_8019FBC0
status: matched
score: 144/144
updated: 2026-12-23
levers: [-mps-float, duplicated-tail-for-ref-count]
---

# fn_8019fbc0

## Summary

PS2 name `MiniGame::CRingsGameReferee::CalculateRingsClosestToPlayers`. Finds the closest free ring
for each player. Exact with `verify_unit.py`; the DOL gate had not been run when this was written.

## Attempts

- 2026-12-21: 114/144 in a scratch build (`-mps-float`), saved in
  [`2026-12-21-draft.md`](2026-12-21-draft.md). About 4,000 shapes tried. What helped:
  - The inner loop asks for `Player(i)`, not `Player(j)`. Retail really does this.
  - The inner test is an inline that sets `free = false` and breaks.
  - The distance is an inline with a named `vector3 delta`.
- 2026-12-23: 114 -> 118 -> 140 -> **144/144**, from the `-dg -dl` dumps (priority =
  `floor_log2(refs) * refs / live_length * 10000`, refs weighted by loop depth):
  - 118: the height test reads `ring->Position().y`, so its address is shared (`addi r30,r31,72`).
    Now the address has priority 15000 (12 refs / 24) and the ring 14090 (31 refs / 88), so they swap `r30`/`r31`.
  - 140: `closest = ring; best = distance;` is written in both branches of `if (player->IsPlaying())`.
    Cross-jumping merges the copies after allocation, so the code is the same, but the ring gets 34 refs
    (19101, `r31`) and `closest` 10 refs (1339 against 1224 and 1000 for the two hoisted values: `r24`, `r23`, `r22`).
    Both old blockers had this one cause.
  - 144: the floats 5000.0 and 3.0 are `extern const` (`lbl_8027DBBC`, `lbl_8027DBC0`), as in the
    matched neighbour `fn_8019f37c`. Only the relocation names were different before.
  - Failed: `if (!player->IsPlaying()) { update } else if (IsFree(...)) { update }` gives 580 bytes (4 too many).
    Ablations of the final source: `m_position.y` instead of `Position().y` 125/144; no `-mps-float` 130/144.
- Names: virtual slot +792 is `HasActorFallenOutOfArena` by inference (`CheckOutOfBoundRings` calls the same
  slot in both builds). `m_wraithheart` at 1032 comes from the string that `fn_8019f194` compares.

## New levers

- **Symptom:** the code is identical, but callee-saved registers are permuted, and the dumps show that two
  values which meet in one assignment (`closest = ring`) each lack a few references.
  **Mechanism:** `REG_N_REFS` is counted before `jump2` merges equal tails. An assignment that the original wrote in two
  branches counts twice for `global.c`, and leaves only one copy in the final code.
  **Look for:** a branch that jumps straight to a short tail which another path falls into (here `beq 1cc`).
  **Template:** replace `if (!a || b()) { x = y; }` by

  ```cpp
  if (a) {
      if (b()) {
          x = y;
      }
  } else {
      x = y;
  }
  ```

  **Measured:** 118 -> 140/144 here. The order of the branches matters: the `if (!a) ... else if (b())` form was 4 bytes longer.

## Blockers

- None in the unit. Open choice: the two floats are used only by this function, so the unit could own
  `.rodata` 0x8027DBBC-0x8027DBC4 through `splits.txt` and use literals. Not tested; it needs a DOL build.
