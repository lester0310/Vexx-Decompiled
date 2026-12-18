# W6-A and W6-C matches

- Date: 2026-11-11
- Units: `fn_801a7740`, `fn_801b3b6c` (W6-A), `fn_801b4138` (W6-C)

| Unit | Instructions | Bytes |
| --- | ---: | ---: |
| `fn_801a7740` | 26/26 | 104 |
| `fn_801b3b6c` | 26/26 | 104 |
| `fn_801b4138` | 27/27 | 108 |

All pass `verify_unit.py --all`, have 0 asm instructions, and keep the linked
DOL SHA-1 unchanged.

## Blocked

W6-A:

- `fn_801a91d0`: frame-size tie (retail 32-byte frame vs 24, same saved regs).
- `fn_801ac468`: store-order scheduling (`li r0,1` / first constant load).
- `fn_801b0ab8`, `fn_801b0b20`: register-matrix tie — `lfsx f1,r8,r11` vs
  `lfsx f1,r11,r8`; cluster stopped after the shared cause.

W6-C:

- `fn_801a9328`, `fn_801a4300`: frame-size tie (target 32, compiled 24,
  identical body); cluster rule applied.
- `fn_801b01d0`: pointer-select/bool materialization block placement.
- `fn_80195a54`: store/load scheduling at `+0x34`.
- `fn_801995ac`: condition-code tie at `+0x34` (`cror eq,gt` vs `eq,lt`).
