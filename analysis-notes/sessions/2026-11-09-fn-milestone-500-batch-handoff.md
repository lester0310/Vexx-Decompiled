# Milestone 500 Promotion Evidence & Handoff (2026-11-09)

## 1. Executive Summary
- **Milestone Reached**: **500 / 1,936** configured matching game units (**500 / 1,972 total files** in `configure.py`), crossing Milestone 500.
- **Linked Code**: **72,764 / 2,440,192 bytes** (**1,049 / 10,715 functions**).
- **Session Yield**: **+50 game units** promoted from `NonMatching` to `Matching` with 100% bit-for-bit retail match.
- **Match Status**: 100% byte and relocation match against retail GameCube `GJXP51` DOL (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Inline Assembly**: 0 instructions across all 50 promoted units (`tools/asmcheck.py` clean).
- **Regression Suite**: `verify-empty-leaf-units.py` passed 73/73; `ninja -j 1` clean.

---

## 2. Promoted Units Breakdown (+50 Units)

### A. Cluster 1: Subsystem Forwarders (12 Units, 32 B each, 8 insns)
All functions implement standard PowerPC single-argument forwarding trampolines:
1. `src/game/fn_801afe48.cpp` (`fn_801AFE48` -> `fn_801B0594`)
2. `src/game/fn_801afe68.cpp` (`fn_801AFE68` -> `fn_801AE520`)
3. `src/game/fn_801afe88.cpp` (`fn_801AFE88` -> `fn_801B0598`)
4. `src/game/fn_801afea8.cpp` (`fn_801AFEA8` -> `fn_801B059C`)
5. `src/game/fn_801afec8.cpp` (`fn_801AFEC8` -> `fn_801B05A0`)
6. `src/game/fn_801afee8.cpp` (`fn_801AFEE8` -> `fn_801B0678`)
7. `src/game/fn_801aff08.cpp` (`fn_801AFF08` -> `fn_801B067C`)
8. `src/game/fn_801aff28.cpp` (`fn_801AFF28` -> `fn_801AE710`)
9. `src/game/fn_801aff48.cpp` (`fn_801AFF48` -> `fn_801B06C4`)
10. `src/game/fn_801aff68.cpp` (`fn_801AFF68` -> `fn_801B06DC`)
11. `src/game/fn_801aff88.cpp` (`fn_801AFF88` -> `fn_801B0720`)
12. `src/game/fn_801affa8.cpp` (`fn_801AFFA8` -> `fn_801B07BC`)

### B. Cluster 2: Subsystem Forwarders (5 Units, 32 B each, 8 insns)
13. `src/game/fn_801b07c0.cpp` (`fn_801B07C0` -> `fn_801AF708`)
14. `src/game/fn_801b0800.cpp` (`fn_801B0800` -> `fn_801B0B90`)
15. `src/game/fn_801b0820.cpp` (`fn_801B0820` -> `fn_801AF40C`)
16. `src/game/fn_801b0840.cpp` (`fn_801B0840` -> `fn_801AF5FC`)
17. `src/game/fn_801b0860.cpp` (`fn_801B0860` -> `fn_801B0B8C`)

### C. Cluster 3: Combat / AI Subsystem Forwarders (19 Units, 32 B each, 8 insns)
18. `src/game/fn_801b3268.cpp` (`fn_801B3268` -> `fn_801B40CC`)
19. `src/game/fn_801b3288.cpp` (`fn_801B3288` -> `fn_801B40EC`)
20. `src/game/fn_801b32a8.cpp` (`fn_801B32A8` -> `fn_801B4134`)
21. `src/game/fn_801b32c8.cpp` (`fn_801B32C8` -> `fn_801B4138`)
22. `src/game/fn_801b32e8.cpp` (`fn_801B32E8` -> `fn_801B41A4`)
23. `src/game/fn_801b3308.cpp` (`fn_801B3308` -> `fn_801B4240`)
24. `src/game/fn_801b3328.cpp` (`fn_801B3328` -> `fn_801B4244`)
25. `src/game/fn_801b3348.cpp` (`fn_801B3348` -> `fn_801B4264`)
26. `src/game/fn_801b3368.cpp` (`fn_801B3368` -> `fn_801B42AC`)
27. `src/game/fn_801b33a8.cpp` (`fn_801B33A8` -> `fn_801B3C8C`)
28. `src/game/fn_801b33c8.cpp` (`fn_801B33C8` -> `fn_801B3CF8`)
29. `src/game/fn_801b33e8.cpp` (`fn_801B33E8` -> `fn_801B3DD4`)
30. `src/game/fn_801b3408.cpp` (`fn_801B3408` -> `fn_801B3E9C`)
31. `src/game/fn_801b3428.cpp` (`fn_801B3428` -> `fn_801B3F04`)
32. `src/game/fn_801b3448.cpp` (`fn_801B3448` -> `fn_801B4428`)
33. `src/game/fn_801b3468.cpp` (`fn_801B3468` -> `fn_801B4474`)
34. `src/game/fn_801b3488.cpp` (`fn_801B3488` -> `fn_801B44C8`)
35. `src/game/fn_801b34c8.cpp` (`fn_801B34C8` -> `fn_801B43A8`)
36. `src/game/fn_801b34e8.cpp` (`fn_801B34E8` -> `fn_801B4424`)

### D. Isolated Subsystem Forwarders (8 Units, 32 B each, 8 insns)
37. `src/game/fn_8015a9f4.cpp` (`fn_8015A9F4` -> `fn_8015AA78`)
38. `src/game/fn_8015d004.cpp` (`fn_8015D004` -> `fn_8015CB8C`)
39. `src/game/fn_80164148.cpp` (`fn_80164148` -> `fn_800C0D70`)
40. `src/game/fn_80194e90.cpp` (`fn_80194E90` -> `fn_8017E934`)
41. `src/game/fn_80196040.cpp` (`fn_80196040` -> `fn_80197A34`)
42. `src/game/fn_80196060.cpp` (`fn_80196060` -> `fn_801815D8`)
43. `src/game/fn_801ac580.cpp` (`fn_801AC580` -> `fn_800C2B9C`)
44. `src/game/fn_801b3680.cpp` (`fn_801B3680` -> `fn_800D412C`)

### E. Parameterized Forwarders & Field Getters (6 Units)
45. `src/game/fn_801943bc.cpp` (36 B, 9 insns): Param forwarder calling `fn_80197400(self, 4)`.
46. `src/game/fn_8019696c.cpp` (36 B, 9 insns): Param forwarder calling `fn_801978E4(self, 13)`.
47. `src/game/fn_801adfd0.cpp` (36 B, 9 insns): Offset forwarder calling `fn_8025462C(self + 0x2F8)`.
48. `src/game/hud_fade_alpha.cpp` (12 B, 3 insns): Address getter returning `&lbl_802A79E8`.
49. `src/game/hud_icon_render.cpp` (12 B, 3 insns): Address getter returning `&lbl_802A79F0`.
50. `src/game/fn_8019a138.cpp` (20 B, 5 insns): Chained pointer setter `*dst = lbl_8027D328; return dst;` using `mr r11, r3` register preservation.

---

## 3. Verification Log
- `configure.py`: 500 units marked as `Matching`.
- `ninja -j 1`: Clean build (`build/GJXP51/main.dol: OK`).
- `sha1sum -c config/GJXP51/build.sha1`: `OK` (exact bit-for-bit retail match `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: 73/73 passed.
- `python3 tools/asmcheck.py`: 0 inline assembly instructions across all 50 units.
- `analysis-notes/decomp_progress_dashboard.html`: Regenerated and up to date.
