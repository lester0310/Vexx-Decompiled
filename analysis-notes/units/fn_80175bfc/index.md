---
unit: game/fn_80175bfc
symbol: fn_80175BFC
status: near-match (needs -mps-float + .rodata ownership split)
score: 392/394
updated: 2026-12-18
levers: [mps-float, function-scope-tmp-else-arm, rodata-ownership, store-order-permutation]
---

# fn_80175bfc

## Summary

`CPlayerObject::HandleDamage(CDamageInfo&, int)` (PS2 name match, high; confirmed by
shape: ceil of damage amount, damage-type switch to hit-animation id, knockback,
invulnerability checks, camera-follow redirect, `ApplyDamage` (`fn_800CB9A0`),
dynamic cast of the source to the player class, `SetHealthInHistory`).
Text is instruction-identical to retail; the only two differing words are the
`lis`/`lfd` of the int->float bias constant at 0x4c/0x54, which our object
references as its own `.rodata` while retail references `lbl_8027A4D8`.

## Attempts

- 2026-12-18: full rewrite (old source was 1432/1576 bytes, ~364/394 wrong).
  `verify_unit.py game/fn_80175bfc --all` → `FAIL fn_80175BFC 392/394 first@004c`
  when compiled with `-mps-float` (370/394 without: frame 56 vs retail 72, two saved
  FPRs → +16 = paired-single save area). `objdiff_side.py` shows 0 mismatches.
  Levers that mattered:
  - every switch case assigns both `anim` and `knock` (no pre-init); case 7 has its
    own body identical to default, and cases 8 and 9 have separate identical bodies
    (a shared `case 8: case 9:` builds a range node, retail tree tests 8 and 9 separately
    and emits the dead `cmpwi r0,7; b default`).
  - `((flags ^ 8192) & 8192) == 0` reproduces retail `xori`/`andi.`.
  - zero for the knockback block held in a local (`float zero = lbl;`) so it is loaded
    into f31 before the `fn_800D231C` call.
  - shield ternary `h ? h->f24 : 0` > 0: retail keeps a real else arm (`fmr f13,f31`)
    and reloads zero at the join. Fixed with the playbook "function-scope `tmp`" lever:
    `if (h) { tmp = h->f24; sh = tmp; } else sh = lbl;` plus a second `tmp = lbl;`
    use later (`fn_800D231C(self)[6] = tmp;`). Without the second assignment, no effect.
  - second type dispatch written as `switch { case 6: case 7: ...; case 10: ... }`
    (an `if (t >= 6)` chain compiled to `cmpwi 5; ble`).
  - store order 640/632/636: source order `632, 636, 640` schedules as retail.
  - `IsDead()` inline (`h == 0 || h->f4 <= 0`) gives the retail `li r0,0 ... cror ... li r0,1`
    bool idiom at all four sites; dynamic cast uses the `fn_8016043c` `DynamicCastPlayer` shape.

## Blockers

- `.rodata` ownership (playbook §3.3, row "A local `.rodata` bias/magic constant ..."):
  add `.rodata start:0x8027A4D8 end:0x8027A4E0` to `game/fn_80175bfc.cpp` in
  `config/GJXP51/splits.txt` (only this function references `lbl_8027A4D8`), plus
  `extra_cflags=["-mps-float"]` in `configure.py`, then verify with
  `--allow-section-symbols` and the DOL SHA gate. Not done here (splits/configure are
  owned by the coordinator).

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md` (rows: then-arm `fmr`/function-scope
  `tmp`; `-mps-float` frame; `.rodata` ownership §3.3).
- `src/game/fn_8016043c.cpp` (dynamic-cast inline), `src/game/fn_801b3dd4.cpp` (`tmp` lever).
