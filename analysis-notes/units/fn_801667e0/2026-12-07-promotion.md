# fn_801667e0 promotion — 2026-12-07

Promoted `game/fn_801667e0.cpp` to Matching with pure C++98 and unchanged
stock ProDG 3.9.3 flags (`-O2 -G0 -lang=c++`).

## Symptom

With `float zero = lbl_80276FE0;` the unit matched 83/88. The only diff was an
FPR allocation swap in the first block: retail kept the current value
(`self+8`) in `f13` and the zero constant in `f12`, while stock emitted the
reverse. `global.c:allocno_compare` allocates the pseudo with the larger
post-sched1 live range first; the named-extern zero load and the current-value
load tied on references, and the schedule gave the zero pseudo one extra live
instruction, so it took `f13`.

## Fix

1. **Literal for the zero constant.** `float zero = 0.0f;` makes the constant
   pseudo a different allocation shape: the current value then wins `f13` and
   the literal takes `f12`, matching retail's `lfs f13,8(r29)` /
   `lfs f12,lbl_80276FE0` order and all five dependent instructions.
2. **Own the 4-byte rodata constant.** The literal emits a local `.rodata`
   relocation. Split the retail constant into this unit so the section symbol
   resolves to `lbl_80276FE0`:

   ```
   game/fn_801667e0.cpp:
       .text       start:0x801667E0 end:0x80166940
       .rodata     start:0x80276FE0 end:0x80276FE4
   ```

   `verify_unit.py --all` then accepts the section symbol against the named
   retail symbol and reports `OK 88/88` (both strict and
   `--allow-section-symbols`).

No named-extern load is used for the zero value; the remaining named constants
(`lbl_80276FE4`, `lbl_80276FE8`, `lbl_80276FEC`) are unchanged.

## Verification

- `python3 tools/verify_unit.py game/fn_801667e0 --all` → `OK fn_801667E0 88/88`
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → OK,
  `8b48e23a123a4a5509f5ee924bda11bfc780b76e`
- `python3 tools/asmcheck.py game/fn_801667e0` → 0 asm instructions
- `report.json`: `complete: true`, fuzzy 100.0%, 352/352 code bytes, 4/4 data
  bytes; dashboard regenerated.
