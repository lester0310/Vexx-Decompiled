# Blocked-registry audit and pending-pool retry — 2026-12-08

No production source, `configure.py`, toolchain file or verifier tolerance was
changed. This note records registry reconciliation and isolated probes only.

## 1. Stale registry rows

Every unresolved row in the `blocked-registry.md` table was re-verified
with `tools/verify_unit.py game/<unit> --all`. Each was also recompiled from
the current `src/game/<unit>.cpp`. **31 rows were stale.** 29 are committed
`Matching` units that verify N/N. Two match only through uncommitted
working-tree edits.

Compilers used:

* **Stock SN ProDG 3.9.3** (`ngccc.exe`, cc1plus "SN BUILD v1.76"), run
  under `wibo`. This build reproduces every baseline and is the
  authoritative check.
* **Build objects** in `build/GJXP51/src/game/*.o`.
* The **native `3.9.3-v1.79-off` cc1plus**. It agrees with stock on almost
  every unit. See §3 for the exceptions.

### Committed and Matching (rows marked resolved)

| Unit | Strict result |
| --- | --- |
| `fn_8017a784` | OK 39/39 |
| `fn_801956ec` | OK 40/40 |
| `fn_80197160` | OK 46/46 |
| `fn_8015a830` | OK 48/48 |
| `fn_8016f20c` | OK 77/77 |
| `player_water_current` | OK 103/103 (build object + native) |
| `player_glide_landing` | OK 105/105 (build object + native) |
| `player_target_search` | OK 94/94 |
| `fn_80189048` | OK 82/82 |
| `fn_80177690` | OK 80/80 |
| `player_carry_throw_angle` | OK 79/79 |
| `fn_8016c84c` | OK 73/73 |
| `fn_801722f0` | OK 63/63 |
| `useunderwaterswimcam_13cjinxedcamerafi` | OK 53/53 |
| `fn_801671cc` | OK 47/47 |
| `player_carry_pickup` | OK 47/47 |
| `fn_80194dd8` | OK 46/46 |
| `fn_801ac4d0` | OK 44/44 |
| `cskycolorsphere_setup` | OK 42/42 |
| `fn_801b30c4` | OK 80/80 |
| `fn_801a9e70`, `fn_801a9efc`, `fn_801aa060`, `fn_801aa0ec` | OK 35/35 each |
| `fn_801b3d4c` | OK 34/34 |
| `fn_80198f18` | OK 33/33 (build object + native) |
| `fn_801b42ac` | OK 29/29 |
| `fn_80166104` | OK 83/83 |
| `fn_8019ba54` | OK 44/44 (build object + native) |

### Working-tree only (not committed)

| Unit | Working tree | `HEAD` source |
| --- | --- | --- |
| `fn_801acf0c` | OK 75/75, `configure.py` edited to Matching | FAIL size 296/300 |
| `fn_8017d548` | OK 77/77, `configure.py` edited to Matching | FAIL 25/77 |

Their rows stay open and carry a note until someone commits the edits.

### `blocked-registry.json`

The JSON had 164 entries. 94 of them name units whose `configure.py` entry
is `Matching`. All 94 verify OK against the build objects.

* **84** are committed `Matching` units. They were removed from the JSON,
  following the same convention the old local agent (since removed) used on
  promotion.
* **10** are `Matching` only in the uncommitted working tree. They were
  kept, and `"working_tree_match": true` was added with a note:
  `fn_801acf0c`, `fn_8017d548`, `fn_8019863c`, `fn_801b630c`,
  `fn_801715cc`, `apply_30clinkeventtodisplayjinxmessagecfp6cactorp6cactorp6cactor`,
  `player_claw_damage`, `fn_8016cfd8`, `player_portal_check` and
  `fn_8017722c`.

## 2. Pending-pool units — retry results (stock ProDG)

None of the six reached N/N. Stock baselines matched the 12-08 note exactly:
121/123, 83/89, 56/58, 24/24 + 31/38, 144/150 and 74/80.

| Unit | Probes | Best | Finding |
| --- | ---: | --- | --- |
| `correctworldandheartcounters` | 28 (15 native, 13 stock) | **122/123** (diagnostic shape only) | Stock `-dj` dumps show `jump1` hoists `listObj = 0` into block 0. `sched1` then issues it at t=3, before `cmpwi` (t=4), because it has no input dependence. If the zero arm *depends on the loaded pointer*, e.g. `listObj = (char*)((int)p20C >> 2)`, it becomes ready with `cmpwi` and lands after it, so the schedule matches. The operand is then `srawi` instead of `li`. So in retail, the zero becomes ready no earlier than the `lwz r11` result. It must not be folded to a constant before `sched1`. if/else, ternary, goto, init-then-if, and copy-of-`p20C` arms all stay at 121 or regress. |
| `player_shadow_energy` | 17 | 83/89 | In the stock `.lreg` dump, the y and z quantities (regs 100/101 and 102/103) tie at 4 refs across equal spans. Allocation order then gives y `f0`. Named temps, reordered loads and stores, the `Vec3::operator*=` path and scale-first products all leave the tie unchanged. Mixing frame-based `loc.v8.y` with `pv8` breaks the earlier zero stores (61–65/89). |
| `fn_8016d41c` | 9 | 74/80 | Moving the `f1` constant load, reordering the `v11c` stores, a direct `self+0x11C` float store and copy-through-temp all fail. Direct offsets and `vector3 tmp` change size (316/340 vs 320). |
| `fn_801b49c8` | 0 new | 56/58 | Not retried: the 81 prior probes are in `candidates/five-focus-2026-11-23/`. The stock sched dump there shows `sched1` hoisting `mr r5` right after the `Player` call. `li r4,6` keeps its `REG_DEP_OUTPUT` on `li r4,0`, so the final order is decided in `sched2`. |
| `player_angle_smoothing`, `fn_801ae710` | 0 new | unchanged | See the 12-08 pending-pool note and the `fn_801ae710` handoff. |

Probe sources: session scratch only; nothing was written to `src/`.

## 3. Native cc1plus is not authoritative

`build/compilers/ProDG/3.9.3-v1.79-off/cc1plus` is a v1.79 build. The stock
`cc1plus.exe` reports **v1.76**. The native build mis-compiles
float-constant pools in at least `fn_801a9e70`, `fn_801a9efc`,
`fn_801aa060`, `fn_801aa0ec` (size 132/140 vs stock 35/35) and
`cskycolorsphere_setup` (40/42 vs stock 42/42). It also disagrees on
`fn_801a6930`, `player_actor_query` and `view_math_suite`. Those three are
OK as built objects. `tools/search/probe_shapes.py` uses the native compiler, so a
promising native probe must be rechecked with stock `ngccc.exe`, and a
native "near miss" can be stock-exact.

## 4. Other open rows — current measurements

Several unresolved rows carry old numbers. Current `verify_unit` results
against build objects:
`fn_801a3a8c` size 312/304, `cspawnonlevelreloadlinkevent_apply` 416/408,
`player_death_trigger` size 204/208, `player_portal_enter` 284/280,
`fn_801bc018` 288/284, `text_iterator_cause` 892/896,
`player_cliff_climb_up` 300/304, `player_swim_surface` 292/296,
`csun_setup` 284/288, `player_swim_drift` 268/272, `fn_801607fc` 256/260,
`player_swim_input` 252/256, `fn_80189790` 248/252, `fn_801a3bbc` 20/63,
`fn_801a389c` 16/62, `fn_801a3994` 27/62, `fn_8019cdcc` 240/244,
`fn_801af0f4` 232/236, `fn_8019ac68` 216/220, `fn_8019b570` 212/216,
`fn_8019af9c` 45/53, `fn_80170598` 304/312, `fn_80193624` 18/36,
`fn_8015c578` 292/304, `fn_8017dfc0` 304/320, `fn_8016e194` 288/308,
`fn_80161c30` 292/320, `fn_80188da8` 288/316, `fn_8019a564` 284/316,
`fn_8017a3e4` 284/320, `text_iterator_format` 41/77,
`text_iterator_advance` 41/78, `fn_801b7c10` 30/79, `fn_801ade40` 19/28.

By `report.json` fuzzy score, the closest NonMatching functions outside this
table are in `engine_actor_list_clear_bridge`, `fn_8017c76c` and
`fn_801abc10`. Each has uncommitted working-tree edits, so they were left
alone.
