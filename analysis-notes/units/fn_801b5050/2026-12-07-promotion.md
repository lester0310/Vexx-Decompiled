# fn_801b5050 promotion — 2026-12-07

Promoted game/fn_801b5050.cpp to Matching with pure C++98 and unchanged stock ProDG 3.9.3 flags.

## Defined pointer guard and shared float temporary

The starting working-tree source tested an uninitialized phys pointer while loading the actual physics pointer into new_var. This was undefined behavior and its fuzzy score was misleading. The corrected guard tests new_var; phys is assigned before its guarded use.

With that correction alone GCC collapses the float diamond, reuses the physics null test, and caches the zero constant. Reuse one function-scope float tmp for the guarded load (`tmp = phys[1]; mass = tmp`) and again for the later zero constant passed to SetMass. Its late redefinition preserves the two-instruction arm until combine, restoring the retail conditional diamond and reloads. All body instructions then match, but the frame is 24 rather than 32 bytes. An unused volatile float stack local restores the 32-byte frame. This local is never read, and adds no instructions.

Do not remove the shared tmp assignment in the guarded branch: it is load-bearing compiler input even though the final code has no extra copy.

## Verification

- Stock ninja compile: `OK fn_801B5050 43/43` from relocation-aware verify_unit --all.
- asmcheck: 0 asm instructions.
- DOL build and SHA check: OK, 8b48e23a123a4a5509f5ee924bda11bfc780b76e.
- report.json and dashboard regenerated.

Successful isolated candidate: $TMPDIR/vexx/cands/fn_801b5050_pad0_0.cpp. The pre-edit source is preserved in /tmp/fn_801b5050.before.cpp. Unrelated working-tree changes were preserved.
