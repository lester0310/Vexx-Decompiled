# Option B — Stub-Recovery Progress Report (RESUME HERE)

Date: 2026-12-20 21:17 CST. Mandate: count instruction/byte recovery as real
progress; reconstruct **easy** functions; hard byte-exact matches are reserved
for the user. Chosen option **B**: sweep sub‑10% pending units, find genuine
stubs, reconstruct from retail disasm.

Related: `analysis-notes/sessions/2026-12-20-quick-win-sweep.md` (earlier
sweep), `analysis-notes/units/fn_80175754/index.md`,
`analysis-notes/units/player_glide_velocity/index.md`.

---

## 1. Queue state (`PENDING-UNITS.md`, 166 pending, 0 done)

### 0.0% units (three)
| Unit | Fns | Size | Status |
|---|---|---|---|
| `player_glide_velocity` | 1 | 780 B | **blocked** — rodata-constant-ownership (`lbl_8027A004/_008/_00C/_010` are `U` in every game object, covered by no `.rodata` split). Score 668/780. Note: `analysis-notes/units/player_glide_velocity/index.md` |
| `x_string_ctors` | 8 | 2.9 KB | implemented but **undersized** (`fn_80015058` 144 B vs retail 572 B). Needs deep RE of 8 ctor/dtor fns |
| `AudioInstance` | 35 | 31.0 KB | untouched — large suite |

### Sub‑10% single-function units (option‑B sweep targets)
Scanned sources; classified as **stub/wrong-guess** vs **real reconstruction**:

| Unit | % | Fn | Retail size | Source verdict |
|---|---|---|---|---|
| `player_respawn_point` | 1.6 | `fn_80187A78` | 1.9 KB | wrong guess (7-line float copy; PS2 sugg. `CommonClimbAdvance`, medium) |
| `player_carry_align` | 3.3 | `fn_801847CC` | 956 B | wrong guess (one-line wrapper calling `fn_80183BD8`; PS2 sugg. `InitializeBoneOverrides`, high — confirm) |
| `player_water_submerge` | ~3 | `fn_80178FF0` | 584 B | wrong guess; retail = quaternion build (`__ct__10quaternionFRC7radian3`) + `x_atan2__Fff` + `BuildAngles__15CSchizoRotationFRC10quaternion`; consts `lbl_8027A5E8/_5EC`; 2 args (r3,r4); checks `r4[244]` |
| `player_suit_transform` | ~3 | `fn_80188810` | 740 B | wrong guess; retail calls `fn_801EEE18`, `fn_800D2ACC`, `fn_800D5944`, `fn_80188234` (JinxCanStandHere), `fn_801E9E6C`, … frame −192; consts `lbl_8027C2D8..E4` |
| `player_carry_hold` | 6.5 | `fn_80183BD8` | 516 B | wrong guess; retail = `FindClosestBlockingCollisionFromSphere__6CLevel…` query + flag logic (`this+0x40&128`, `+0x2E`, `+0xA4`, `+0x58`); consts `lbl_8027C1A4/_1A8`, `lbl_802A7A20`, `lbl_8031E3AC` |
| `player_cliff_detection` | 9.4 | `fn_8016859C` | — | plausible reconstruction (calls `fn_80168304`, `fn_8017DF58`, `fn_80178218`); not a stub |
| `player_carry_throw` | 8.4 | `fn_80183DDC` | 704 B | plausible reconstruction; not a stub |
| `player_dive_strike` | 7.6 | `fn_8018228C` | — | plausible reconstruction; not a stub |
| `player_ground_pound` | 6.2 | `fn_80180F88` | — | plausible reconstruction; not a stub |
| `player_portal_cross` | 6.1 | `HandlePortalCrossed__13CPlayerObjectFP7CPortalP6CActor` | — | plausible reconstruction; not a stub |
| `collision_octree_load_nodes` | 9.9 | `fn_8011E8DC` | 964 B | **detailed 44-line reconstruction** (chunkLength/readS32/__nwa/fn_802477E8); refine only |

### Genuine stub collections (best option‑B targets)
| Unit | % | Fns | Size | Notes |
|---|---|---|---|---|
| `x_strings` | 0.3 | 22 | 2.7 KB | mostly empty `{}` stubs; retail sizes from nm offsets (see §3) |
| `snapshot_effect` | 1.1 | 18 | 1.5 KB | mostly empty stubs; **1/18 matched**; fully analyzed (§2) — first target |
| `collision_octree_traverse` | 23.8 | 1 | 740 B | `fn_8011F39C`; PS2 `CCollisionOctree::FindCollisionFromSphere` (high) |

---

## 2. `snapshot_effect` — complete analysis, ready to implement

Retail disasm dump recipe:
`build/binutils/powerpc-eabi-objdump -dr -M broadway build/GJXP51/obj/game/snapshot_effect.o`
(last dump: `$TMPDIR/snapasm/snap_retail.asm`, 532 lines — temp, regenerate).

### Retail function inventory (nm offsets → sizes)
| Symbol | Offset | Size | Semantics (from retail disasm) |
|---|---|---|---|
| `ConstrainXY__15CSnapshotEffectFRiRi` | 0x000 | 4 B | `blr` — empty member fn. **Our object mangles it `…RiT1` (mismatch!) — investigate/rebuild** |
| `fn_800144DC` | 0x004 | 148 B | `switch(mode)`: 0→`fn_8002E9CC(1,1,0,15)`; 1→`(1,2,0,15)`; 2→`(1,2,2,15)`; 3→`(1,4,4,15)`; default no-op. Retail layout tests `==1` first, then `>1 {==2,==3}`, then `<1 {==0}` |
| `fn_80014570` | 0x098 | 96 B | `switch(mode)`: 0/1/2 → `fn_8002AED4(0/1/2)`; default no-op. Same test-1-first layout |
| `fn_800145D0` | 0x0F8 | 24 B | `((int*)lbl_802E7D00)[((int*)lbl_802E7D00)[10]] = arg` (lwz +40, slwi 2, stwx) |
| `fn_800145E8` | 0x110 | 28 B | `lbl_8029CB30 = (arg != 0)` (cmpwi/li/bne/li/stw) |
| `fn_80014604` | 0x12C | 100 B | if `lbl_8029CB30==0`: old=`tbl84[tbl84[10]]`; `tbl84[10]=arg`; call `fn_80013E98` only when `(old!=0) != (arg!=0)` (odd XOR-like guard) |
| `fn_80014668` | 0x190 | 80 B | set-if-changed int on `lbl_802E7DB0`: old=`tbl[tbl[10]]`; `tbl[tbl[10]]=arg`; `if(old!=arg) fn_80013E98()` (cmpw) |
| `fn_800146B8` | 0x1E0 | 140 B | byte-wise compare variant on `lbl_802E7DDC` (srwi old,24 vs byte0; then bytes 1,2); frame −16; arg is a pointer (`lwz r3,0(r3)` first) |
| `fn_80014744` | 0x26C | 80 B | set-if-changed **float** on `lbl_802E7E08` (lfsx/stfsx/fcmpu) |
| `fn_80014794` | 0x2BC | 80 B | same on `lbl_802E7E34` |
| `fn_800147E4` | 0x30C | 124 B | copy 72 B from `lbl_80258CA8` (.rodata, 3×24 B loop) to stack; `fn_8002E268(buf[arg])`; frame −80 |
| `fn_80014860` | 0x388 | 124 B | same copy; `fn_8002E2D4(buf[arg])` |
| `fn_800148DC` | 0x404 | 448 B | reset-all: guard (`arg1!=0 && arg2==0xFFFF`); clears `lbl_802E7C6C` byte, stores −1/0 across ~14 tables (B90,BBC,BE8,C14,C40,C7C,CA8,CD4,D00,D2C,D58,D84,DB0 + float E08/E34/E60 + `lbl_80258D60`), 10-iteration `bdnz` loop; frame −88, `stmw r14`. **Hard — stub for now** |
| `ENG_GetBackfaceWinding__Fv` | 0x5AC | 24 B | `return ((int*)lbl_802E7D00)[((int*)lbl_802E7D00)[10]]`. Ours currently `return 0;` (queue 23.3%) |
| `fn_80014A9C` | 0x5C4 | 24 B | `fn_800148DC(1, 0xFFFF)` — ours calls it with no args |
| `__nw__FUiP23x_std_PlacementNewDummy` | 0x5F0 | 8 B | `mr r3,r4; blr` — placement new; our `operator new(unsigned,x_std_PlacementNewDummy*){return p;}` **should already match** |
| `fn_80014AD0` | 0x5F8 | 12 B | unknown — disasm |
| `fn_80014ADC` | 0x604 | ~8 B | unknown — disasm |

Unit total ≈ 0x60C = 1548 B (queue says 1.5 KB ✓).

### Data symbols (all in `config/GJXP51/symbols.txt`)
- `lbl_8029CB30` = `.data:0x8029CB30`, size 0x4 (int flag; set by `fn_800145E8`, tested by the 4604/4668/46B8/4744/4794 group)
- `.bss` 0x2C records (4-byte data): `lbl_802E7B90, BBC, BE8, C14, C40, C7C, CA8, CD4, D00, D2C, D58, D84, DB0, DDC`; `lbl_802E7C6C` = 0x10 byte-data
- `.bss` 0x2C **float** records (align:4): `lbl_802E7E08, E34, E60`
- `lbl_802E7E8C` = .bss 0x4; `lbl_802E7E90` = .bss 0x80
- `lbl_80258CA8` = **.rodata**:0x80258CA8, size 0x64; `lbl_80258D60` (float const, used by reset fn)
- Pattern inside each 0x2C record: int at offset 40 (= element [10]) acts as an index; payload accessed at `record[record[10]]`.

### Linkage facts (critical)
- Retail `fn_XXXX` symbols are **unmangled** → declare `extern "C"` (convention confirmed in `src/game/fn_8015fd14.cpp`). Our current object wrongly emits `fn_800144DC__Fv` etc. — must fix.
- `extern` `lbl_` refs from source are an established convention: **1234 files**, incl. 639 non-const (`extern int lbl_8031EB14;` in `src/game/fn_801ba304.cpp`, `extern float lbl_8027A208;` etc.).
- `verify_unit.py` reads `symbols.txt` + `ldscript.ld` PROVIDE entries; relocation symbols compared by name → object-level matching is safe.
- **Caveat**: none of these `lbl_`s appear in `ldscript.ld` (26 PROVIDEs, none ours) and no `obj/game/*.o` defines them. Callees `fn_8002E9CC/fn_8002AED4/fn_80013E98/fn_8002E268/fn_8002E2D4` also undefined in `obj/game/*.o`. Object verify unaffected; **check `main.dol` link before any promotion attempt**.
- Our current built object (`build/GJXP51/src/game/snapshot_effect.o`): all fns 4-byte stubs; `ConstrainXY__15CSnapshotEffectRiT1` (suspect stale build — rebuild and re-check vs retail `…FRiRi`).

### Implementation plan (next action)
Rewrite `src/game/snapshot_effect.cpp`:
1. `extern "C"` declarations for every `fn_` symbol; C++ for `ConstrainXY`, `ENG_GetBackfaceWinding`, `operator new` placement.
2. `extern` decls: `int lbl_8029CB30;` `int lbl_802E7D00[];` (+D84/DB0/DDC as int[]) `float lbl_802E7E08[];` (+E34) `const int lbl_80258CA8[];` etc.
3. Reconstruct in this order (matches retail .text order): ConstrainXY, fn_800144DC, fn_80014570, fn_800145D0, fn_800145E8, fn_80014604, fn_80014668, fn_800146B8, fn_80014744, fn_80014794, fn_800147E4, fn_80014860, fn_800148DC (stub w/ `(int,int)` sig), ENG_GetBackfaceWinding, fn_80014A9C, __nw__, fn_80014AD0, fn_80014ADC.
4. `ninja build/GJXP51/src/game/snapshot_effect.o` → `python3 tools/verify_unit.py game/snapshot_effect --all` → iterate per function.
5. Highest-confidence first: `fn_80014A9C`, `fn_800145D0`, `fn_800145E8`, `ENG_GetBackfaceWinding`, `fn_80014668`, `fn_80014744`, `fn_80014794`, `__nw__`. Switch-layout matching (`fn_800144DC/4570`) may need if/else shaping to reproduce the test-1-first branch order.

---

## 3. `x_strings` — retail inventory (second target)

nm offsets → sizes: `fn_80016A84` 4 B, `fn_80016A88` 4 B, `fn_80016A8C` **608 B**,
`fn_80016CEC` 140 B, `fn_80016D78` 156 B (queue nearest, 6.1%), `fn_80016E14` 84 B,
`fn_80016E68` 120 B, `fn_80016EE0` 64 B, `fn_80016F20` 60 B, `fn_80016F5C` 172 B,
`fn_80017008` 220 B, `fn_800170E4` 220 B, `fn_800171C0` 172 B, `fn_8001726C` **664 B**,
tail thunks `fn_80017504..fn_8001752C` (4–8 B each). Callees (U): `fn_80017620,
fn_80017A5C, fn_800185E4, fn_80018944, fn_800190E4, fn_80019B5C, fn_80032A14,
fn_80032A3C, fn_80032A60, fn_80032DDC, fn_80032E64`; data `lbl_8031FE48`,
`lbl_80320280..294`. Current source = 22 mostly-empty stubs + naive
`x_strings{m_Data,m_Size,m_Capacity}` guess. **Action: disasm retail, reconstruct
small ones first (E14/E68/EE0/F20/A84/A88/thunks), then D78/CEC/F5C, last A8C/
8001726C.**

---

## 4. Earlier completed work (this session, uncommitted)

- **`fn_80175754`** (`CPlayerObject::GrabCliff`): stub 4/544 → **552/544 bytes**,
  fuzzy 58.9% → **90.9%**. Residual 4 B = `lbl_8027A4A8` (0.0f) owned mid shared
  pool `auto_03_8027A33C_rodata`; a literal would emit a local `.rodata` reloc and
  break data relocs → kept extern const (DOL-SHA safety). Symfix added:
  `OrientPlayerOnCliff__13CPlayerObjectFv`. Note: `analysis-notes/units/fn_80175754/index.md` (status blocked, 136/138).
- **`collision_subspace` `SetActors`**: callee fixed `fn_80050E60`→`fn_8004FE84`
  (`CLevel::ListCollidingActors`), vector clear added, `const CLevel&` → **12/15
  insns**; residual = scheduler artifact + missing `F` mangling on `CLevel`.
  `fn_80122884` (344 B) still `return true` stub → unit not promotable.
- **`smem`**: naive-stack guess confirmed wrong vs retail (integrates
  `__dt__8CPosTypeFv`, `ENG_BeginRenderMode`, `fn_801386E4`, 12
  `lbl_802588A0..D4` floats, external `_s_ActiveSection/_s_StackTop/_s_TopMarker/
  s_Marker/s_BufferPoint`). Deep RE needed.
- **`text_console`**: `TEXT_PrintStringAt` 97.7% (132 insns); other 3 fns 0%,
  tangled in static-vs-external global split.
- **`fn_80165618`** (PS2 `Generate__10CGeneratorFv`, high): logic correct;
  residual = frame −304 vs retail −232 + FPR/GPR allocation → hard-match
  territory. Retail dump was `$TMPDIR/f165618_retail.asm` (temp).
- **`player_glide_velocity`**: analysis only, no source change (blocked, see §1).
- Reverted an accidental overwrite of `src/game/fn_8016e2c8.cpp` (original
  `refreshFlagged`/`transformPoint` reconstruction restored, 46/149).
- Session note: `analysis-notes/sessions/2026-12-20-quick-win-sweep.md`.

## 5. Hard / deferred to user (do not attempt)

`fn_801733d8` (508/576) · `fn_80165618` (556/620) · `fn_8016e2c8` (46/149) ·
`fn_8019ef88` (404/524, built with `extra_cflags=["-mps-float"]`) ·
`fn_80175754` residual 4 B (rodata pool) · `player_glide_velocity` (rodata
ownership) · `fn_800148DC` 448 B reset · `x_string_ctors` 8 fns · `AudioInstance`
35 fns · wrong-guess player methods (`player_water_submerge`,
`player_suit_transform`, `player_carry_hold`, `player_respawn_point`,
`player_carry_align`) — reconstructable but FP/control-flow heavy.

## 6. Repo state & invariants reminder

Uncommitted (as of 21:17): `PENDING-UNITS.md`, several `analysis-notes/units/*`
notes, `src/game/{collision_subspace,enemies_cghost_cyabuguard_combat,fn_80175754,
fn_8019c594,fog_debug_fonts_spatial_trees_suite,platform_game_main_loop_suite}.cpp`,
`tools/{generate_dashboard.py,sym_fixups.json}`, untracked dashboard artifacts +
new session/unit notes. Latest commit `6ab8f9f3 Promote game/fn_8016d55c`.

Invariants: pure C++98 (no asm pins except `LEGACY_PIN_EXCEPTIONS`); stock ProDG
3.9.3 via `tools/wibo`; never `git checkout/restore/reset/stash` on
`configure.py` or `config/GJXP51/splits.txt` while uncommitted; promotion only
after `verify_unit --all` + `main.dol` SHA `8b48e23a…` + `asmcheck` + dashboard;
scratch in `$TMPDIR`, never repo root.

## 7. Immediate next steps (resume order)

1. **`snapshot_effect`**: implement per §2 plan → compile → `verify_unit --all` →
   log results in `analysis-notes/units/snapshot_effect/index.md` (create from
   `_template.md`) + append dated bullet to the session note.
2. Investigate `ConstrainXY__15CSnapshotEffectRiT1` vs retail `…FRiRi` (stale
   object? rebuild first).
3. **`x_strings`**: disasm retail (§3), reconstruct small fns first.
4. Then sweep remaining sub‑10% single-fn units for stubs
   (`collision_octree_traverse`, `fn_8018f87c` 1.4%/14.3 KB, etc.).
5. Update `PENDING-UNITS.md` markers / `analysis-notes/evidence/blocked-registry.json`
   as units land or get formally blocked.