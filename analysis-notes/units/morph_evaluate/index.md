---
unit: game/morph_evaluate
symbol: fn_800FC780
status: matched
score: 6/6
updated: 2026-12-22
levers: [-mps-float]
---

# morph_evaluate

Layer fading, target teardown, table reset, key selection and evaluation. The two evaluation methods each save f31 and have the extra eight bytes described in the 2026-12-18 actor_gravity sweep. Used the same -mps-float setting. The compiler owns its conversion bias at 0x8026B010.

## Attempts

- 2026-12-22: verify_unit.py --all 6/6. Reverified animation_frame_blocks 5/5 with the shared header. Zero assembly and lint findings, DOL SHA-1 OK. Generated report, dashboard and pending list.
