# Wave 7 candidate queue — 2026-11-11

Selection rule: `NonMatching`, one function, `total_code <= 200`, fuzzy < 20%,
excluding every class closed in Waves 1–6.

Pool size: **170 single-function units** at or below 200 bytes (172 including
two multi-function units). Wave 7 takes the 30 smallest in five batches.

| Batch | Units |
| --- | --- |
| W7-A | `fn_801b38b8`, `fn_801b42ac`, `cgamematerial_apply2`, `fn_801630b4`, `fn_80197ef4`, `fn_801a76c8` |
| W7-B | `fn_801a9250`, `fn_801a9510`, `fn_801b4ed4`, `bosses_csumo2`, `fn_8015edb0`, `fn_801940c4` |
| W7-C | `fn_80196b8c`, `fn_80197a34`, `fn_801a51d8`, `fn_801a63a4`, `fn_801a6e4c`, `fn_801a8544` |
| W7-D | `fn_801a96e8`, `fn_801a9764`, `fn_801b0b90`, `fn_801b3564`, `fn_801b3a50`, `followmaintainrelativevectortofocusactor_13cjinxedcameraf7vector3fff` |
| W7-E | `fn_8015ce34`, `fn_8015cf2c`, `fn_8015d024`, `fn_801946d8`, `fn_8019c854`, `fn_801a7f18` |

All 30 are 116–140 bytes.

## Permanently excluded classes

| Class | Scope | Evidence |
| --- | --- | --- |
| Redundant `mr` after a bool test | all units | `compiler-blockers-2026-11-11.md` |
| Named-constant / constant pool | 11 units | Wave 5 follow-up probe, same file |
| **Frame size (body identical, +8 frame)** | **13 units** | Pre-Wave 7 probe, same file |
| ProDG silent exit on `<` in asm labels | `fn_80197574` | Wave 6-E |
| Loop-body placement | `player_action_value` | two attempts, W4-E and W6-D |
| Register matrix, store order, block placement | per unit, closed on sight | Waves 4–6 |

The frame-size probe closed the last cluster large enough to justify aggregate
work: 106 `Matching` units already use 24-byte frames, so the +8 is a
per-function compiler allocation artifact, not a source idiom.

## Remaining reserve

The pool is deep (170 units), so Wave 7 has no reserve constraint. Later waves
can widen to `total_code <= 300` without exhausting it.
