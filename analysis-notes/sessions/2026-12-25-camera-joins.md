# Step 6: the first joins of camera files (2026-12-25)

Plan: [`2026-12-25-source-file-names.md`](2026-12-25-source-file-names.md), recipe: [`2026-12-25-join-trial-sliph.md`](2026-12-25-join-trial-sliph.md).

| File | Units before | Units now | Functions |
|---|---|---|---|
| `JinxedCamera.cpp` | 50 | 1 | 50 |
| `MiniGameCameraBehavior.cpp` | 18 | 3 | 18 |
| `CameraParms.cpp` | 3 | 1 | 7 |

All functions stay exact. No exception was needed.

- **Open:** the constructor of `CMiniGameCameraBehavior`. It keeps the file in three parts. What was tried is in [its unit note](../units/minigamecamerabehavior/index.md).
- `JinxedCameraParameters.cpp` (`fn_801acd80`, one function) is a file of its own and only needs a rename.
- **Not started:** the renames of plan step 1 (whole units that only have another file name). They touch many files at once, so nobody else should work then.

## What helped

- The PS2 build has small functions as separate code that the GameCube build expanded (`GetDesiredLOSHorz`). Read them there before guessing at control flow.
- A name table with two functions of the same name (`CDebugI::PrintToScreen`) needs the name with the address in `sym_fixups.json`.
- Compile a joined file with the real build as well: a comparison of the code alone does not see two constants in the wrong order.
