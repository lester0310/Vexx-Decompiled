# Milestone 528 Promotion Evidence & Handoff (2026-11-09)

## 1. Executive Summary
- **Milestone Reached**: **528 / 1,936** configured matching game units (**528 / 1,972 total files** in `configure.py`).
- **Cumulative Session Yield**: Advanced from **450** to **528** configured matching units (**+78 matching units** added in this session).
- **Linked Code**: Reached **74,064 / 2,440,192 bytes** (**1,078 / 10,715 functions**).
- **Project Progress**: **3.04% overall matched / 3.13% game code matched**.
- **Match Status**: 100% byte and relocation match against retail GameCube `GJXP51` DOL (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Inline Assembly**: 0 instructions across all 78 newly promoted units (`tools/asmcheck.py` clean).
- **Regression Suite**: `verify-empty-leaf-units.py` passed 73/73; `ninja -j 1` clean.

---

## 2. Milestone 528 Batch Breakdown (+16 Units)
All 16 units belong to the `fn_80196F8C` parameter dispatch family (48 B each, 12 insns) passing `(self, flag, lbl_802A7A3C, lbl_802A7A3C)`:
1. `src/game/fn_801939a0.cpp` (flag = 0)
2. `src/game/fn_80193aa4.cpp` (flag = 1)
3. `src/game/fn_80194318.cpp` (flag = 0)
4. `src/game/fn_8019438c.cpp` (flag = 0)
5. `src/game/fn_8019534c.cpp` (flag = 0)
6. `src/game/fn_8019537c.cpp` (flag = 1)
7. `src/game/fn_801953ac.cpp` (flag = 0)
8. `src/game/fn_80195664.cpp` (flag = 0)
9. `src/game/fn_80195b30.cpp` (flag = 0)
10. `src/game/fn_801962c4.cpp` (flag = 0)
11. `src/game/fn_8019632c.cpp` (flag = 0)
12. `src/game/fn_801963c8.cpp` (flag = 0)
13. `src/game/fn_801963f8.cpp` (flag = 1)
14. `src/game/fn_80196428.cpp` (flag = 0)
15. `src/game/fn_801964c4.cpp` (flag = 0)
16. `src/game/fn_80196688.cpp` (flag = 0)

### Reconstructed ISO C++98 Code Pattern:
```cpp
extern "C" {
extern const float lbl_802A7A3C;
void fn_80196F8C(void* self, int flag, float a, float b);

void fn_8019XXXX(void* self) {
    fn_80196F8C(self, FLAG, lbl_802A7A3C, lbl_802A7A3C);
}
}
```

---

## 3. Verification Log
- `configure.py`: **528 matching units** configured.
- `ninja -j 1`: Clean build (`build/GJXP51/main.dol: OK`).
- `sha1sum -c config/GJXP51/build.sha1`: `OK` (exact bit-for-bit retail match `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: 73/73 passed.
- `python3 tools/asmcheck.py`: 0 inline assembly instructions across all 16 units.
- `analysis-notes/decomp_progress_dashboard.html`: Regenerated and up to date.
