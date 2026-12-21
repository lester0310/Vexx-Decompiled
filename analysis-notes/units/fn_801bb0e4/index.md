---
unit: game/fn_801bb0e4
symbol: fn_801BB0E4
status: matched
score: 237/237
updated: 2026-12-21
levers: [mps-float, own-rodata-literals, isnull-member-reread, state-call-returns-int, early-return-per-attempt]
---

# fn_801BB0E4

## Attempts

- 2026-12-21: **MATCHED 237/237**, DOL SHA-1 OK, 0 asm. Rewritten (was 828/948 bytes):
  1. `-mps-float`: retail's frame has 8 extra bytes for the one saved FPR.
  2. Float constants are literals, with the split `.rodata 0x80282A6C-0x80282A80`.
  3. `Target()` is `HasNoTarget() ? 0 : m_targetRef->m_target`, and `HasNoTarget()` reads the
     member itself. That second read is retail's `subfic/adde/mr r11,r9`. Passing the pointer to a
     helper loses the `mr` (236/237).
  4. The attack attempts are inlines returning the state call's `int` result (or 0), and each
     caller uses `if (Try()) return;`. A shared `started` variable lets jump.c merge the two close
     attacks completely (210/237).
  5. The distance is `dx*dx + dz*dz` with `dx` first, and the zero-velocity stores go z, y, x.

## Blockers

- None (resolved 2026-12-21).
