# Player cliff swing, 2026-12-17

Commit `f8a217e` matches `fn_8016A638` at 138/138. The unit verifier passed with `--all`, asmcheck counted zero instructions and the rebuilt DOL passed the retail SHA-1 check.

The in-function copy and normalization matched 133/138. ProDG loaded the high half of `lbl_80279FAC` into r7 while r11 still held the source pointer. A single-pass loop before the Y store recovered r11 but delayed the pointer copy.

Moving both operations into `CopyNormalizedDirection(&dir, parent)` kept the stack destination as a pointer parameter. The compiled code now copies r9 to r30 before loading Z and Y, then reuses r11 for the constant after storing X. The helper inlines without a call. Both paths still use the same yaw extraction helper.
