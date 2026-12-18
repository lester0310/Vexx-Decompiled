# Top two near-match promotions — 2026-12-07

Both units are now `Object(Matching, ...)` under the stock ProDG 3.9.3 compiler and unchanged flags.

## fn_8016b604

Baseline: 45/47 instructions. The subtraction and multiplication used f1 where retail uses f13 for the intermediate. A shared result variable assigned in both the low-range and normal-range branches restores the retail allocation: 47/47. Keep the multiplication as a single expression; splitting the subtraction into a separate assignment did not match.

## fn_801b1ed8

Baseline: 86/90 instructions. Reusing prevMode for the virtual-call delta assigned it r0 and the callee r9. A separate integer offset restores delta r3 and callee r0, but with the void signature GCC merges this dispatch tail with a later call, shrinking the function by 12 bytes. Declaring the first dispatch as returning an ignored int prevents that merge and matches 90/90. This is an observed source/compiler mechanism; the return value is unused and its semantic meaning is unknown.

## Verification

- `python3 tools/verify_unit.py game/fn_8016b604 --all`: OK fn_8016B604 47/47
- `python3 tools/verify_unit.py game/fn_801b1ed8 --all`: OK fn_801B1ED8 90/90
- Both asmcheck runs: 0 asm instructions.
- `ninja build/GJXP51/main.dol` and `sha1sum -c config/GJXP51/build.sha1`: OK, retail SHA-1 8b48e23a123a4a5509f5ee924bda11bfc780b76e.
- Report and dashboard regenerated.

Isolated experiments are in /tmp/opencode/cands; successful candidates common3_0 and tail0_0 were applied. Existing unrelated working-tree changes were preserved.
