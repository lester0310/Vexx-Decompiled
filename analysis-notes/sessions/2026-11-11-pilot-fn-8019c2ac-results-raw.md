# Pilot result — fn_8019c2ac — 2026-11-11

## Result: MATCHED (71/71 instructions, 284 B)

All three gates green:

1. `python3 tools/verify_unit.py game/fn_8019c2ac --all` → `OK fn_8019C2AC 71/71`
2. `python3 tools/asmcheck.py game/fn_8019c2ac | tail -1` → `TOTAL asm instructions: 0`
3. `ninja build/GJXP51/main.dol` then `sha1sum -c config/GJXP51/build.sha1` → `OK`

## What changed

Starting state: `NONMATCHING: 276/284` (compiled 276 B, retail 284 B, 0/71).

Root cause was a compound of source-shape choices that each nudged ProDG's
register allocation. Final source (src/game/fn_8019c2ac.cpp):

- `container+4` base with `range[2] - range[1]` (inline, no begin/end locals)
  reproduces retail's `addi r9,r9,4; lwz r11,4(r9); lwz r0,8(r9)` and the
  `mullw 0xAAAAAAAB / srawi 3` divide-by-24 idiom.
- `self+0x384` and `container+8` are re-read inside the loop body (retail does
  not hoist the container/vector base).
- `entry = (CarryEntry*)(base + i*sizeof(CarryEntry))` as a **named local**, with
  `entry->actor` re-dereferenced (not cached) — this keeps `actor` volatile
  (reloaded via `lwzx r9,r31,r29`) while `entry` (`r28`) and `base` (`r31`)
  stay callee-saved across the two calls. The named local is what makes ProDG
  emit `lwzx r9,r31,r29` / `add r28,r31,r29` with **base-first** operand order
  instead of `lwzx r9,r29,r31` / `add r28,r29,r31`.
- `slots = (float*)(p + 0x370)` declared inside the loop (just before use) so
  ProDG hoists `addi r6,r3,0x370` into the preheader, after the constant loads,
  and emits `stfsx f12,r6,r0` rather than computing `self+slot*4` inline.

Iteration trail (verify_unit score): 0/71 → 51/71 → 62/71 → 67/71 → 71/71.

## Optimization-flag sanity check

Compiled the same source with `-O1`/`-O2`/`-O3`/`-Os` (ngccc.exe directly,
same include/define set) and scored against the retail object.

| unit | -O1 | -O2 | -O3 | -Os |
| --- | --- | --- | --- | --- |
| fn_8019c2ac | 0/71 (size 280/284) | 71/71 | 71/71 | 36/71 |
| fn_8016f20c | 0/? (size 324/308) | 0/? (size 312/308) | 0/? (size 312/308) | 0/? (size 312/308) |
| fn_8015d128 | 11/79 | 77/79 | 77/79 | 64/79 |

Conclusion: retail matches `-O2` (and `-O3`, which emits identical code for
these units). `-O1` and `-Os` do not reproduce retail. Production `cflags`
(`-O2`) is correct; no config change needed.

## Notes

- No symbol fixups were required: the retail symbol is already `fn_8019C2AC`
  and the unit is single-function, so `verify_unit --all` paired it directly.
- `configure.py` changed `Object(NonMatching, "game/fn_8019c2ac.cpp")` →
  `Object(Matching, ...)`.
- No class-5 symbol renames, no `tools/sym_fixups.json` additions needed.
