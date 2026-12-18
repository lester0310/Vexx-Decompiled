# Round 17A — 300–336 B single-function units — 2026-11-11

25 fresh units, 5 subagents × 5 units, 2 experiments per unit.

## Yield: 0 / 25

Every attempted unit reached a closed compiler class. No source was promoted;
the DOL is unchanged.

| Unit | Matched | Class | Detail |
| --- | ---: | --- | --- |
| `fn_8015c578` | 73/76 | store order / constant pool | missing `lbl_80275450` load |
| `fn_801a3a8c` | 77/76 | register matrix | retail saves `f28`+`r28` |
| `player_spin_cutoff` | 76/76 | frame + bool | 176 vs 160, `subfic/adde` |
| `fn_8016e194` | 72/77 | frame + bool | 64 vs 56, `mfcr/rlwinm` |
| `fn_8016f20c` | 78/77 | frame | 48 vs 40, same saved set |
| `fn_8017d548` | 77 | register matrix | extra address base, `264(r31)` direct |
| `text_iterator_format` | 77 | register matrix | 12-float initialiser store order |
| `fn_80170598` | 78 | register matrix | `this+0x3880` in `r30` |
| `fn_80172058` | 78 | frame | 48 vs 32, 16 B unreferenced |
| `text_iterator_advance` | 78 | register matrix | 12-float initialiser store order |
| `fn_8015d128` | 74 exact | constant pool | int→float magic relocates to local `.rodata`; retail `lbl_80275578` |
| `fn_80188da8` | 72/79 | block placement | switch tree loses `cmpw`+`cmplw` pairs |
| `fn_8019a564` | 71/79 | register matrix/frame | `self`/list regs swapped, frame 0x18 vs 0x20 |
| `fn_801b7c10` | 30/79 | frame + register matrix | 0x38 vs 0x30, `bdnz` direction |
| `player_carry_throw_angle` | 78/79 | frame + store order | 0xa0 vs 0xa8 |
| `fn_80161c30` | 73/80 | register matrix + bool | `andi. 1` / `andi. 256` mask |
| `fn_80177690` | 79/80 | block placement | branch offsets +0x80/+0x74/+0xb8 |
| `fn_8017a3e4` | 71/80 | block placement | branch targets shift from 0x18 |
| `fn_8017dfc0` | 76/80 | bool + frame | `li/bne/li/cmpwi`, 56 vs 48 |
| `fn_801b30c4` | 78/80 | block placement | switch on second call |
| `fn_80189048` | 81/82 | frame + bool | 64 vs 48, `cror so,eq,lt` |
| `fn_80166104` | 77/83 | store order + register matrix | `stmw r27` vs `r29`, 64 vs 56 |

## Unattempted (budget, not blocked)

`fn_8016c50c`, `fn_8016d41c`, `fn_80172d98` — R17A-4 spent its 10-call budget
on the two hard units and never started these three. They remain fresh stubs
(`4/320` bytes matched) and must be carried into the next round; they are not
classified.

## Process note

The 10-shell-call cap is too tight for a 5-unit agent when two units need a
build each. Next round: 5 agents × 4 units, or 6 agents × 4 units.
