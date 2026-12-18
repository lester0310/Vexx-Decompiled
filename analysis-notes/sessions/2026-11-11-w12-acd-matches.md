# W12-A, C, D matches

- Date: 2026-11-11
- Units: `fn_801b5234`, `fn_801b5380`, `fn_801bcea8` (A), `fn_801b4d1c` (C),
  `fn_80166fb8` (D)

| Unit | Instructions | Bytes |
| --- | ---: | ---: |
| `fn_801b5234` | 43/43 | 172 |
| `fn_801b5380` | 43/43 | 172 |
| `fn_801bcea8` | 43/43 | 172 |
| `fn_801b4d1c` | 45/45 | 180 |
| `fn_80166fb8` | 47/47 | 188 |

All five were fresh stubs. They pass `verify_unit.py --all`, `asmcheck` is 0,
and the linked DOL SHA-1 verifies. No symbol changes needed.

Note `fn_801b5234` and `fn_801b5380` both reference pool symbols
(`lbl_8027A5xx` family) yet matched, which confirms the class-2 pre-filter
cannot be based on "references a named float constant" — that pattern is
matchable whenever our source declares the `extern`.

## Blocked

W12-A: `fn_8019479c` (radian3 copy, missing base `addi`), `fn_80197b68`
(register matrix + scheduling), `player_pound_impact` (switch lowering two
instructions short + constant copy).

W12-C: `slidesonsurface_13cplayerobjectcfrc10ccollision` (block placement),
`fn_80194dd8` (register matrix), `fn_80197160` (`stmw` vs FPR save set),
`fn_801970a8` and `fn_801975e8` (frame class).

W12-D: `fn_8019912c` (store hoist), `fn_80199f04` (constant-pool `lis`
reorder), `fn_801afd88` and `fn_80198f9c` (frame class), `fn_801b043c` (bool
materialisation).
