---
unit: game/fn_80170d80
symbol: fn_80170D80
status: near-match (needs build config)
score: 206/220
updated: 2026-12-18
levers: [mps-float, rodata-ownership, struct-return-arg-order, hoisted-operand-loads]
---

# fn_80170d80

## Summary

Pole-climb advance (suggested PS2 name `CPlayerObject::PoleClimbAdvance`, medium):
rotates around the pole by `rate(1444) * (lbl_802A7B04 * DEG2RAD) * dt`, re-snaps
to the pole with `Move`, then climbs (`1448 < -0.3`) via `fn_801710F0` with an
undo on a blocked move. Text is instruction-identical to retail; the only
remaining differences are the six `.rodata` float relocations (section symbol
vs. retail `lbl_8027A2B4..C8`).

## Attempts

- 2026-12-18: full rewrite. `verify_unit.py` → `206/220` with `-mps-float`
  (size 880/880; was 840/880). `objdiff_side` → 5 mismatches, all
  `lfs fX,N(rY)` rodata offsets; all named relocations identical; our `.rodata`
  bytes `00000000 3c23d70a 3e99999a 3c8efa35 be99999a 40490fdb` equal retail
  `0x8027A2B4..0x8027A2CC`. Levers learned:
  - Frame 112 with `stmw r27,84` / `stfd f31,104` (locals end at 68) needs
    `-mps-float`; without it the frame is 104.
  - `fn_80179508` returns `vector3` by value (`vector3 v = fn_80179508(self)`).
    Declaring it as `void(vector3*, void*)` emits `mr r4,r31` before
    `addi r3,r1,N`; the struct-return form gives retail's r3-first order.
  - `360°→rad` is `lbl_802A7B04 (extern float, .data) * 0.017453292f`, not a
    folded literal; PI is `3.1415927f` (0x40490FDB), not `3.14159f`.
  - First `v -= pos` (after a struct copy `v9 = v8`) needs the pos components
    loaded into locals first (`float px = p.x, ...; v9.x -= px; ...`); with the
    plain inline `operator-=` the loads of `pos.y/z` are scheduled after the
    `stfs` to `v9.x` (possible alias). The second `v29 -= pos` (no struct copy)
    matches with the plain `operator-=`.
  - Ternary `code = c ? 77 : 78; Dispatch(code)` → wrong; retail has
    `if (c) Dispatch(77); else Dispatch(78);` (cross-jumped).

## Blockers

- Build config (not source): add `-mps-float` for this unit in `configure.py`
  and a split `.rodata start:0x8027A2B4 end:0x8027A2CC` under
  `game/fn_80170d80.cpp` in `config/GJXP51/splits.txt`; then expect
  `OK fn_80170D80 220/220` (verify with `--allow-section-symbols` if needed) and
  run the DOL SHA gate. Playbook: `.rodata` ownership (§3.3).

## Sources

- `src/game/fn_8017c5cc.cpp` (matched; vector idioms).
- `analysis-notes/evidence/compiler-lever-playbook.md` rodata ownership rows.
