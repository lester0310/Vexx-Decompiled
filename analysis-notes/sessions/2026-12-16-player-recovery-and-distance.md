# Player recovery and distance calculations, 2026-12-16

Each unit passed verify_unit --all, asmcheck with zero assembly instructions, and the retail GJXP51 SHA-1 check after linking.

- `player_cliff_recovery` (9e54c49, 131/131) declares the position and direction pointers after normalizing the forward vector. This preserves separate addresses for the two sphere queries. The literals 0.5, 0 and -1.5 occupy 0x80279F14 through 0x80279F1F.
- `fn_801adac0` (172897f, 103/103) computes horizontal distance using a stack copy of the target position. Initializing the distance variable with the lower bound before the square-root call eliminated an extra fmr and left the return value in f1. The debug print uses the existing CDebugI symbol spelling through a per-object fixup.
- `fn_801ad570` (e4d1c44, 121/121) uses the same stack copy before normalizing the direction. Declaring the epsilon symbol without const kept the load after the vector stores. The scaled fallback shares the reciprocal square root temporary.
