# Six promotions on December 14, 2026

All six units passed strict verification with relocations and zero assembly instructions. Each promotion rebuilt the GJXP51 DOL and passed the retail SHA-1 check.

| Unit | Instructions | Commit | Source change |
| --- | ---: | --- | --- |
| `fn_801719e0` | 131/131 | `b60ae9c` | Scope the rotation temporary inside the turn helper so the following vectors reuse its stack space. Keep the sign change in the step variable. |
| `fn_80173618` | 137/137 | `06f3cbc` | Use the first hit record’s stack slot for the second position copy. Assign the scale factor back to the length variable to preserve the branch and f1. |
| `fn_801ab75c` | 137/137 | `5e5bbde` | Compare the target type pointer first and return early on a failed hierarchy test. Load all three position words before storing them. |
| `fn_801aea88` | 169/169 | `ee6c297` | Keep the direction on the stack. Pass the original position at self + 72 to the bounds query. Take the threshold address before the call and read its value afterward. |
| `fn_801716a4` | 109/109 | `d8dd69d` | Materialize the boolean for both offsets being zero. Retail skips fn_8016A638 when both are zero. Pass the scaled time directly into the turn helper. |
| `fn_80188da8` | 79/79 | `607aee5` | Capture the three-word source before AddPhysics. Switch on an unsigned value and keep 0x80000 as a separate final case calling fn_800D5944 with 164. |
