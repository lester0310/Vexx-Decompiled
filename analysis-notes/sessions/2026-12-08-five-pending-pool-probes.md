# Pending-Pool Batch Probes — 2026-12-08

Five pending (`NonMatching`) units from `configure.py` were investigated and probed against stock SN ProDG 3.9.3 (`-O2 -G0 -lang=c++`), plus an unblocked scan unit (`fn_8016d41c`). None reached a full 100% instruction match; two units (`correctworldandheartcounters`, `player_shadow_energy`) were materially improved in source/relocations and verified clean with `0 asm instructions` and retail `main.dol` SHA-1 (`build/GJXP51/main.dol: OK`).

## Verified Status Summary

| Unit | Baseline | Final Verified | First Mismatch | Residual Cause |
| --- | --- | --- | --- | --- |
| `game/correctworldandheartcounters` | `117/123` (`+0x24`) | **`121/123`** (`first@0024`) | `0024` | `PairVec::operator[]` + `tools/sym_fixups.json` resolved the 3 indexing insns and `CJinxedGame::HeartsInWorld` reloc; remaining `0024` swaps `cmpwi r11,0; li r31,0` vs `li r31,0; cmpwi r11,0` (`sched1` issues `jump`-hoisted `li r31,0` before `lwz r11,524(r29)` load latency resolves). |
| `game/player_shadow_energy` | `82/89` (`+0x78`) | **`83/89`** (`first@0080`) | `0080` | Caching `int idx = *(int*)(self + 0xA64);` creates a pre-reload `mr r5, r83` spacer between `stfs x` and `lfs y` in `local-alloc` (coalesced out at reload), aligning `loc.v8.x *= scale` in `f0` and eliminating the schedule mismatch; residual is `f0`/`f13` swap on `y`/`z` (`0080..0094`). |
| `game/fn_801b49c8` | `56/58` (`+0x3c`) | **`56/58`** (`first@003c`) | `003c` | Retail emits `li r4,6; mr r5,r31`; compiled `sched1` promotes `mr r5,r31` before `li r4,6` because `li r4,6` carries `REG_DEP_OUTPUT` from `Player__6CLevelCFi(level, 0)`. |
| `game/player_angle_smoothing` | `24/24`, `31/38` | `OK fn_80117414 24/24`, **`31/38`** (`first@0088`) | `0088` | `fn_80117474` prologue swaps `f28, r30, f30, f31` order and `global_alloc` (`global.c`) ranks `lbl_8026D7A0` (`3` refs / `9` insns) ahead of `fraction` (`3` refs / `15` insns), swapping `f29`/`f30`. |
| `game/fn_801ae710` | `144/150` (`+0x1a8`) | **`144/150`** (`first@01a8`) | `01a8` | Open `sched1`/`local-alloc` span blocker documented in `analysis-notes/units/fn_801ae710/2026-12-07-handoff.md`. |
| `game/fn_8016d41c` (bonus scan) | `74/80` (`+0x6c`) | `74/80` (`first@006c`) | `006c` | `sched2` schedules `addi r7,r31,284` ahead of `lis r6,lbl_802A7A3C@ha` because `v11c->x` (`284(r31)`) adds a `REG_DEP_OUTPUT` store chain after `4(r7)`/`8(r7)`, causing 3 adjacent instruction shifts (`lis r6`, `lfs f1`, `fmr f2,f1`). |

## Changes Applied
- `src/game/correctworldandheartcounters.cpp`: Added `PairVec::operator[]` and indexed `(*worldsVec)[w - 1].key == 0`.
- `tools/sym_fixups.json`: Added `"correctworldandheartcounters.o": [["HeartsInWorld__11CJinxedGamei", "CJinxedGame::HeartsInWorld"]]`.
- `src/game/player_shadow_energy.cpp`: Cached `int idx = *(int*)(self + 0xA64);` and used direct member scaling `loc.v8.x *= scale; pv8->y *= scale; pv8->z *= scale;`.
- Rebuilt `build/GJXP51/main.dol`, verified `sha1sum -c config/GJXP51/build.sha1` (`OK`), verified `asmcheck.py` (`0 asm instructions`), and regenerated `build/GJXP51/report.json` + dashboard.
