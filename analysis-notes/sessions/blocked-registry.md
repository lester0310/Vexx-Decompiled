# Functionally complete, toolchain-blocked units

## fn_80166250: 28-byte frame gap (2026-12-18)

`fn_80166250` (`CRecentPlayerAttacks::Update`) has exact size, with
**301/315** instructions equal. Only the frame differs: retail reserves 28
more bytes of locals above the purge-time `victim` and debug-colour slots. See
[fn_80166250](../units/fn_80166250/index.md).

## player_interact_switch: .rodata alignment across a TU boundary (2026-12-18)

`player_interact_switch` (`fn_80184CA8`) has exact size, with **970/1111**
instructions equal. Its doubles are 4 bytes early. Retail pads the pool at
0x8027C22C because the original TU's `.rodata` began 8-aligned at
`player_carry_align`'s floats. Merge `player_carry_align`,
`player_interact_push` and `player_interact_switch` into one TU once
`player_carry_align` is recovered. See
[player_interact_switch](../units/player_interact_switch/index.md).

## Easiest-unit search: fn_8018f2d0, fn_8018afb4, fn_8018c828 (2026-12-17)

`fn_8018f2d0` is still `NonMatching`; see
[easiest-unit-search-2026-12-17.md](2026-12-17-easiest-unit-search.md).

* `fn_8018f2d0` is at **163/165**, and every register matches retail. One adjacent pair is swapped
  (`fmuls c0` and the M[1][2] load). sched2 priority puts the load first (12 vs 10). Retail
  needs a loop-note barrier on `c0`, but combine's fold order keeps the M[1][0]-row load ahead of it.
  See [fn_8018f2d0-near-match-2026-12-17.md](../units/fn_8018F2D0/2026-12-17-near-match.md).
* `fn_8018afb4` and its twin `fn_8018c828` are **resolved** at 125/125 and promoted in `45d35bf`. The
  three FPR swaps were local-alloc near-ties; forwarding the unused fourth parameter adds one copy in sched1
  that vanishes after allocation. See [fn_8018afb4-match-2026-12-17.md](../units/fn_8018AFB4/2026-12-17-match.md).

## Actor selection and horizontal distance — 2026-12-12

Both `fn_80167510` and `fn_8017ac60` are [resolved](2026-12-12-actor-selection-distance.md).
They match 65/65 and 56/56 instructions respectively.

## Scene particle and link-event suite — 2026-12-17

`scene_particles_link_events_suite` remains `NonMatching`. It is a large unit
that still needs function-by-function recovery, not a toolchain block. Strict
verification covers **304/467** functions and **21,464/104,744** code bytes.
The shared event parser is 180/184, with four differences in its repeat-count
register allocation. See
[scene-particles-link-events-recovery-2026-12-17.md](2026-12-17-scene-particles-link-events-recovery.md)
and the earlier
[scene-particles-link-events-recovery-2026-12-11.md](2026-12-11-scene-particles-link-events-recovery.md).

## Composite-unit checkpoint — view_math_suite, 2026-11-23

The current `view_math_suite` split was promoted to Matching after
`fn_8000EAD0` passed relocation-aware verification at 420/420. Other view
functions reside in separate split units and have their own statuses.

## Top two promotions — 2026-12-07

`fn_8016b604` (**47/47**) and `fn_801b1ed8` (**90/90**) are resolved and promoted. See [top-two-promotions-2026-12-07.md](2026-12-07-top-two-promotions.md).

## Physics mass promotion — 2026-12-07

`fn_801b5050` is resolved and promoted at **43/43**. See [fn_801b5050-promotion-2026-12-07.md](../units/fn_801B5050/2026-12-07-promotion.md).

## Timer float allocation promotion — 2026-12-07

`fn_801667e0` is resolved and promoted at **88/88**. See [fn_801667e0-promotion-2026-12-07.md](../units/fn_801667E0/2026-12-07-promotion.md).

## Pending turn promotion — 2026-12-07

`fn_80171858` is resolved and promoted at **98/98**. See [fn_80171858-promotion-2026-12-07.md](../units/fn_80171858/2026-12-07-promotion.md).

## Three near-match promotions — 2026-12-08

`fn_801934fc` (**62/62**), `fn_801abaa0` (**92/92**), and `fn_8017d990` (**57/57**) are resolved and promoted. See [fn_801934fc-fn_801abaa0-fn_8017d990-promotions-2026-12-08.md](../units/fn_801934FC/2026-12-08-fn-801abaa0-fn-8017d990-promotions.md).

## Near-match queue promotions — 2026-12-08

Eleven units from the stock-sweep ranked queue are resolved and promoted: `fn_801b263c` (**51/51**), `fn_8019aa64` (**129/129**), `fn_801abc10` (**85/85**), `fn_8017c76c` (**128/128**), `fn_8016d41c` (**80/80**), `fn_801b49c8` (**58/58**), `player_angle_smoothing` (**38/38**), `fn_8015ce34` (**32/32**), `fn_8015cf2c` (**32/32**), `fn_8015d024` (**32/32**), `fn_8019af9c` (**53/53**). See [near-match-queue-promotions-2026-12-08.md](2026-12-08-near-match-queue-promotions.md).

## fn_801ade40 promotion — 2026-12-09

`fn_801ade40` is resolved and promoted at **28/28**. See [near-match-queue-promotions-2026-12-08.md](2026-12-08-near-match-queue-promotions.md).

## Near-match batch 5 promotions — 2026-12-09

14 of 15 units resolved and promoted: `fn_801ae520` (7161673), `fn_8016de90` (97f6595), `fn_8019ac68` (ae141f7), `fn_8019b570` (b715daa), `fn_801bc8a8` (9951f0d), `bosses_cnormalyabu1_801b7fc0` (161b020), `fn_80170598` (fa7833c), `fn_801607fc` (9ec4b09), `player_portal_enter` (ed0491c), `player_swim_drift` (1dcc275), `text_iterator_advance` (3a31422), `fn_801ba744` (5baaae0), `fn_801ab980` (e92c882), `fn_801b2040` (3131a3b). Batch 5 left `fn_801ae968` at **55/72** with a float-load scheduling difference. See [near-match-batch5-promotions-2026-12-09.md](2026-12-09-near-match-batch5-promotions.md).

## Near-match batch 4 promotions — 2026-12-09

All 15 units resolved and promoted: `fn_801b2574` (551451b), `fn_8016e194` (a787f2b), `fn_8017c5cc` (4f3f92e), `player_attack_recovery` (fe7d29a), `fn_8017dfc0` (e818efd), `fn_80165fb0` (7328eaa), `fn_80189790` (26c9a33), `fn_8017f8d8` (b81cc01), `conditionistrue_19chitbycreaturecausecfpc6cactorpc6cactorpcv` (2e5c882), `csun_setup` (b5b348c), `player_swim_idle` (f106dc6), `player_heart_absorb` (11751a3), `fn_801609dc` (06ef07d), `player_swim_input` (c6b7360), `text_iterator_format` (18c072c). See [near-match-batch4-promotions-2026-12-09.md](2026-12-09-near-match-batch4-promotions.md).

## Near-match batch 3 promotions — 2026-12-09

All 15 units resolved and promoted, plus 2 backups: `fn_8016e51c` (9921057), `fn_80196c74` (bd1062e), `fn_801aed2c` (4c725ef), `fn_80170358` (cc4910a), `fn_801aef60` (2a2a124), `cspawnonlevelreloadlinkevent_apply` (d3c26dc), `fn_8016062c` (fc25f07), `fn_801a330c` + `fn_801a33e8` (823f0b3), `player_swim_surface` (5c0d198), `fn_8019ad44` (ec6324f), `fn_8016eac8` (1aa2900), `fn_8017ad40` (5ab537b), `fn_8015c578` (c855de4), `fn_80179970` (fe5b1ed), `fn_8019e5bc` (c4490e1), `chudlinkevent_apply` (6ad5502). See [near-match-batch3-promotions-2026-12-09.md](2026-12-09-near-match-batch3-promotions.md).

## Near-match batch 2 promotions — 2026-12-09

All 15 units resolved and promoted: `fn_801bc54c` (43ea5db), `fn_801a3a8c` (3aba094), `player_death_trigger` (99c976c), `fn_801b13b0` (e9b4d9b), `fn_80189be4` (3b36b6a), `player_cliff_climb_up` (16ce104), `fn_801b3dd4` (0446878), `fn_801ba86c` (b4f26f8), `fn_801b2cf4` (109599e), `fn_8019c3c8` (fa38b20), `fn_801b0edc` (2ab87a4), `fn_8017e384` (c8e904a), `fn_801af0f4` (6af18f1), `fn_80179810` (d026191), `fn_801895c8` (65702d3). See [near-match-batch2-promotions-2026-12-09.md](2026-12-09-near-match-batch2-promotions.md).

## player_shadow_energy promotion — 2026-12-09

`player_shadow_energy` (`fn_80188468`) is resolved and promoted at **89/89** (`09908d5`). The fix combines two levers: a hoisted `&lbl_8027C2C4` for the FPRs, and an `idx0` deleted-copy spacer for r30/r31. See [near-match-queue-promotions-2026-12-08.md](2026-12-08-near-match-queue-promotions.md).

## fn_801ae710 promotion — 2026-12-09

`fn_801ae710` is resolved and promoted at **150/150** (`eafc4ff`). The lever: take `&lbl_80281364` early, so sched1 does not see the `lis`. See [near-match-queue-promotions-2026-12-08.md](2026-12-08-near-match-queue-promotions.md).

## String assignment recovery — 2026-12-09

`x_string_assign` is resolved and promoted: **240/240 instructions across three functions**. See [x-string-assign-promotion-2026-12-09.md](2026-12-09-x-string-assign-promotion.md).

## DVD bridge recovery — 2026-12-09

`platform_dvd_memory_bridge` is resolved and promoted: **401/401 instructions across fifteen functions**. See [platform-dvd-memory-bridge-promotion-2026-12-09.md](2026-12-09-platform-dvd-memory-bridge-promotion.md).

## Engine state recovery — 2026-12-09

`engine_states` is resolved and promoted: **492/492 instructions in eleven routines**. See [engine-states-promotion-2026-12-09.md](2026-12-09-engine-states-promotion.md).

## Horizontal look recovery — 2026-12-09

`view_horizontal_look` is resolved and promoted at **199/199**, with its configured flags preserved. See [view-horizontal-look-promotion-2026-12-09.md](2026-12-09-view-horizontal-look-promotion.md).

## Near-match promotions — 2026-12-10

`fn_80173f94` (**118/118**, `5fe0368`) and `fn_801af1e0` (**139/139**, `34c58c4`) are resolved and promoted. See [promotion evidence](2026-12-10-near-match-promotions.md).

## Near-match follow-up — 2026-12-10

`fn_801ae968` reached **60/72** in the December 10 pass, with its first mismatch at `0x44`. See [initialization scheduling evidence](../units/fn_801AE968/2026-12-10-scheduling-follow-up.md).

`fn_801bac3c` is resolved and promoted at **139/139** (`4ca039e`). See [promotion evidence](../units/fn_801BAC3C/2026-12-10-promotion.md).

`fn_8015f0bc` is resolved and promoted at **95/95** (`9bd5a98`). See [promotion evidence](../units/fn_8015F0BC/2026-12-10-promotion.md).

## Existing unit registry

Unresolved units below are reconstructed and compile, but stay `NonMatching`:
the residual difference is a documented compiler/codegen class or an open,
testable compiler hypothesis. Rows marked **resolved** are historical entries
that have passed matching verification. Sources are integrated in
`src/game/` with a matching `// NONMATCHING:` header.

> **Before working a unit below, read
> [`compiler-lever-playbook.md`](../evidence/compiler-lever-playbook.md).** It maps the
> recurring symptom classes (diamond collapse, prologue `mr` order, frame
> size, `cror` guards, FPR allocation, `.rodata` ownership) to verified
> source levers and links the full evidence notes. If a unit matches one of
> those classes, start there instead of re-deriving the compiler behaviour.

| # | Unit | Matched | Delta | Blocker | Notes |
| ---: | --- | ---: | ---: | --- | --- |
| 1 | `fn_80194668` | **27/27** | 0 | **resolved** | MATCHED 2026-11-16 — [promotion evidence](../units/fn_80197A34/2026-11-16-fn-80194668-matches.md) |
| 2 | `fn_80197a34` | **31/31** | 0 | **resolved** | MATCHED 2026-11-16 — [promotion evidence](../units/fn_80197A34/2026-11-16-fn-80194668-matches.md) |
| 3 | `fn_801981dc` | **36/36** | 0 | **resolved** | MATCHED 2026-11-19 — correct call signatures and a shared exit; [promotion evidence](../units/fn_801981DC/2026-11-19-matching.md) |
| 4 | `fn_801a3a8c` | 78/76 | -8 | register-matrix | retail saves f28+r28 |
| 5 | `fn_8017a784` | **39/39** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 39/39) — [audit](2026-12-08-blocked-registry-audit.md) |
| 6 | `fn_801956ec` | **40/40** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 40/40) — [audit](2026-12-08-blocked-registry-audit.md) |
| 7 | `fn_80197160` | **46/46** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 46/46) — [audit](2026-12-08-blocked-registry-audit.md) |
| 8 | `fn_8015a830` | **48/48** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 48/48) — [audit](2026-12-08-blocked-registry-audit.md) |
| 10 | `cspawnonlevelreloadlinkevent_apply` | 416/408 | -32 | codegen | cspawnonlevelreloadlinkevent_apply | FAIL size 416/408 | 0 | retail emits `mr r3 |
| 11 | `player_death_trigger` | 212/208 | -16 | codegen | ### player_death_trigger (fn_80188234) — body 52 insns, compiled 53 |
| 12 | `fn_801934fc` | **62/62** | 0 | **resolved** | MATCHED 2026-12-08 — [promotion evidence](../units/fn_801934FC/2026-12-08-fn-801abaa0-fn-8017d990-promotions.md) |
| 13 | `player_portal_enter` | 284/280 | -16 | register-matrix | player_portal_enter | 0/71 | 280/284 | frame 64 vs 56; retail reloads forward.y (lfs 4(r30)), source constant-folds it; fn_80195150 avoids the local copy |
| 14 | `fn_801bc018` | 288/284 | -16 | register-matrix | fn_801bc018 | 0/71 | 284/288 | store order/r27-r28 swap; empty loop: retail bdnz self, ProDG forward bdnz (class of fn_801b7c10) |
| 15 | `fn_8016f20c` | **77/77** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 77/77) — [audit](2026-12-08-blocked-registry-audit.md) |
| 16 | `player_water_current` | **103/103** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 103/103) — [audit](2026-12-08-blocked-registry-audit.md) |
| 17 | `text_iterator_cause` | 892/896 | +16 | register-matrix | text_iterator_cause | FAIL size 892/896 | 0 | global register rotation self/acto |
| 18 | `player_glide_landing` | **105/105** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 105/105) — [audit](2026-12-08-blocked-registry-audit.md) |
| 19 | `player_target_search` | **94/94** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 94/94) — [audit](2026-12-08-blocked-registry-audit.md) |
| 20 | `fn_80189048` | **82/82** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 82/82) — [audit](2026-12-08-blocked-registry-audit.md) |
| 21 | `fn_80177690` | **80/80** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 80/80) — [audit](2026-12-08-blocked-registry-audit.md) |
| 22 | `player_carry_throw_angle` | **79/79** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 79/79) — [audit](2026-12-08-blocked-registry-audit.md) |
| 23 | `player_cliff_climb_up` | 300/304 | +16 | register-matrix | ## player_cliff_climb_up (`fn_80169B70`) |
| 24 | `fn_801acf0c` | 296/300 | +16 | register-matrix | fn_801acf0c | — | 296/300 | `Vec3` source→temp→dest copy: retail re-reads two te — 2026-12-08: OK 75/75 only in uncommitted working tree (HEAD source: 296/300); [audit](2026-12-08-blocked-registry-audit.md) |
| 25 | `player_swim_surface` | 292/296 | +16 | register-matrix | ## player_swim_surface (`fn_80177D00`) |
| 26 | `fn_8016c84c` | **73/73** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 73/73) — [audit](2026-12-08-blocked-registry-audit.md) |
| 27 | `csun_setup` | 284/288 | +16 | frame-size | csun_setup | 71/72 (284/288 B) | class 3: retail frame 64 vs compiled 56, identi |
| 29 | `player_swim_drift` | 268/272 | +16 | codegen | ### player_swim_drift (fn_80178B20) — BLOCKED (size 268/272 B) |
| 32 | `fn_801607fc` | 256/260 | +16 | codegen | ### fn_801607fc — BLOCKED |
| 33 | `player_swim_input` | 252/256 | +16 | bool-idiom | ## player_swim_input (`fn_80178A20`) |
| 34 | `fn_801722f0` | **63/63** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 63/63) — [audit](2026-12-08-blocked-registry-audit.md) |
| 35 | `fn_80189790` | 248/252 | +16 | codegen | ## fn_80189790 |
| 36 | `fn_801a37a0` | **63/63** | 0 | **resolved** | MATCHED 2026-11-16 — [promotion evidence](2026-11-16-actor-damaged-fn-801a37a0-promotions.md) |
| 37 | `fn_801a3bbc` | 252/252 | 0 | resolved | Matched 2026-12-12 in 9f7ffd5 (63/63, retail DOL verified). |
| 38 | `fn_80199780` | **62/62** | 0 | **resolved** | MATCHED 2026-11-19 — pointer-return signature; [promotion evidence](../units/fn_80199674/2026-11-19-fn-80199780-pointer-return.md) |
| 39 | `fn_801a389c` | 248/248 | 0 | resolved | [62/62 verified](2026-12-12-particle-formulas.md) |
| 40 | `fn_801a3994` | 248/248 | 0 | resolved | [62/62 verified](2026-12-12-particle-formulas.md) |
| 41 | `fn_8019cdcc` | 240/244 | +16 | codegen | fn_8019cdcc | 240 B vs 244 B | one missing `addi` pointer materialisation; compi |
| 42 | `fn_801af0f4` | 232/236 | +16 | register-matrix | `game/fn_801af0f4` | 58/59 (size 232/236) | Class 4 block placement: retail test |
| 43 | `fn_8019a1c0` | **56/56** | 0 | **resolved** | MATCHED 2026-11-19 — [local-alloc re-read lever](../units/fn_8019A1C0/2026-11-19-match.md) |
| 44 | `fn_8019ac68` | 216/220 | +16 | frame-size | fn_8019ac68 | BLOCKED | size 216/220 (one instruction short) |
| 45 | `fn_8019b570` | 212/216 | +16 | codegen | Units: fn_8015ecd8, fn_801715cc, fn_8019b570, fn_801a34c4, fn_801a359c, fn_801b0 |
| 46 | `fn_8019af9c` | **53/53** | 0 | **resolved** | MATCHED 2026-12-08 — [promotion evidence](2026-12-08-near-match-queue-promotions.md) |
| 47 | `useunderwaterswimcam_13cjinxedcamerafi` | **53/53** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 53/53) — [audit](2026-12-08-blocked-registry-audit.md) |
| 48 | `fn_80194424` | **50/50** | 0 | **resolved** | MATCHED 2026-11-19 — [address-taken reload evidence](../units/fn_80194424/2026-11-19-address-taken-reload.md) |
| 49 | `fn_801671cc` | **47/47** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 47/47) — [audit](2026-12-08-blocked-registry-audit.md) |
| 50 | `player_carry_pickup` | **47/47** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 47/47) — [audit](2026-12-08-blocked-registry-audit.md) |
| 51 | `fn_8019bb04` | **47/47** | 0 | **resolved** | MATCHED 2026-11-21 — [FrameStorage and void* fn_8023F044](../units/fn_8019BB04/2026-11-21-match.md) |
| 52 | `fn_80194dd8` | **46/46** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 46/46) — [audit](2026-12-08-blocked-registry-audit.md) |
| 53 | `fn_801970a8` | **46/46** | 0 | **resolved** | MATCHED 2026-11-19 — [shared return-1 block evidence](../units/fn_801970A8/2026-11-19-shared-return-block.md) |
| 54 | `fn_80198f9c` | **46/46** | 0 | **resolved** | MATCHED 2026-11-19 — [int-word copy / volatile pad evidence](../units/fn_80198F9C/2026-11-19-int-copy-volatile-pad.md) |
| 55 | `fn_80199f04` | **46/46** | 0 | **resolved** | MATCHED 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |
| 56 | `fn_8019479c` | **44/44** | 0 | **resolved** | MATCHED 2026-11-16 — [cluster experiment results](2026-11-16-cluster-sweep.md) |
| 57 | `fn_801ac4d0` | **44/44** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 44/44) — [audit](2026-12-08-blocked-registry-audit.md) |
| 58 | `cskycolorsphere_setup` | **42/42** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 42/42) — [audit](2026-12-08-blocked-registry-audit.md) |
| 59 | `fn_801b30c4` | **80/80** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 80/80) — [audit](2026-12-08-blocked-registry-audit.md) |
| 60 | `fn_80170598` | 76/78 | +8 | register-matrix | retail keeps this+0x3880 in r30; ours addresses from r31 |
| 61 | `player_angle_smoothing` | **38/38** | 0 | **resolved** | MATCHED 2026-12-08 — [promotion evidence](2026-12-08-near-match-queue-promotions.md) |
| 62 | `fn_80189668` | **74/74** | 0 | **resolved** | REVERIFIED Matching 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |
| 63 | `fn_801b128c` | **73/73** | 0 | **resolved** | MATCHED 2026-11-20 — promotion restored after configure.py checkout regression; [incident note](2026-11-20-matching-regression-configure-checkout.md) |
| 64 | `fn_80193624` | 144/144 | 0 | resolved | [36/36 verified](2026-12-12-camera-timer-promotions.md) |
| 65 | `fn_80199fbc` | **35/35** | 0 | **resolved** | MATCHED 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |
| 66 | `fn_801a9e70` | **35/35** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 35/35) — [audit](2026-12-08-blocked-registry-audit.md) |
| 67 | `fn_801a9efc` | **35/35** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 35/35) — [audit](2026-12-08-blocked-registry-audit.md) |
| 68 | `fn_801aa060` | **35/35** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 35/35) — [audit](2026-12-08-blocked-registry-audit.md) |
| 69 | `fn_801aa0ec` | **35/35** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 35/35) — [audit](2026-12-08-blocked-registry-audit.md) |
| 70 | `fn_80196dec` | **35/35** | 0 | **resolved** | MATCHED 2026-11-20 — [alias preservation evidence](../units/fn_80196DEC/2026-11-20-match.md) |
| 71 | `fn_80198a50` | **35/35** | 0 | **resolved** | MATCHED 2026-11-20 — promotion restored after configure.py checkout regression; [incident note](2026-11-20-matching-regression-configure-checkout.md) |
| 72 | `fn_80199e7c` | **34/34** | 0 | **resolved** | MATCHED 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |
| 73 | `fn_801b3d4c` | **34/34** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 34/34) — [audit](2026-12-08-blocked-registry-audit.md) |
| 74 | `fn_80198f18` | **33/33** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 33/33) — [audit](2026-12-08-blocked-registry-audit.md) |
| 75 | `fn_801b42ac` | **29/29** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 29/29) — [audit](2026-12-08-blocked-registry-audit.md) |
| 76 | `fn_801ba230` | **53/53** | 0 | **resolved** | MATCHED 2026-11-20 — promotion restored after configure.py checkout regression; [incident note](2026-11-20-matching-regression-configure-checkout.md) |
| 77 | `fn_80194550` | **26/26** | 0 | **resolved** | REVERIFIED Matching 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |
| 78 | `fn_8015c578` | 73/76 | +12 | register-matrix | store order + missing lbl_80275450 constant load |
| 79 | `fn_8017dfc0` | 76/80 | +16 | bool-idiom | li/bne/li/cmpwi bool temp; frame 56 vs 48 |
| 80 | `actor_damaged` | **17/17** | 0 | **resolved** | MATCHED 2026-11-16 — [promotion evidence](2026-11-16-actor-damaged-fn-801a37a0-promotions.md) |
| 81 | `fn_8016e194` | 72/77 | +20 | frame-size | frame 64 vs 56, same saved set; mfcr/rlwinm bool idiom |
| 82 | `fn_80166104` | **83/83** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 83/83) — [audit](2026-12-08-blocked-registry-audit.md) |
| 84 | `fn_80161c30` | 73/80 | +28 | register-matrix | register matrix + merged bool mask (andi. 1 / andi. 256) |
| 85 | `fn_80188da8` | 79/79 | 0 | resolved | [Unsigned switch](2026-12-14-turns-vectors-and-switch.md) |
| 88 | `text_iterator_format` | 41/77 | +144 | register-matrix | 12-float initialiser store order |
| 89 | `text_iterator_advance` | 41/78 | +148 | register-matrix | 12-float initialiser store order |
| 90 | `fn_801b7c10` | 30/79 | +196 | frame-size | frame 0x38 vs 0x30; bdnz schedules forward |
| 91 | `fn_8017d548` | 25/77 | +208 | register-matrix | extra address base; retail loads 264(r31) direct — 2026-12-08: OK 77/77 only in uncommitted working tree (HEAD source: 25/77); [audit](2026-12-08-blocked-registry-audit.md) |
| 92 | `fn_8019ba54` | **44/44** | 0 | **resolved** | REVERIFIED Matching 2026-12-08 (stale row; strict 44/44) — [audit](2026-12-08-blocked-registry-audit.md) |
| 93 | `fn_80196f8c` | **41/41** | 0 | **resolved** | MATCHED 2026-11-13 — see [`fn_80196f8c-match-2026-11-13.md`](../units/fn_80196F8C/2026-11-13-match.md) (shared `tmp`, `container3`, two-arg call, frame pad) |
| 94 | `fn_8019b7d4` | **26/26** | 0 | **resolved** | MATCHED 2026-11-20 — promotion restored after configure.py checkout regression; [incident note](2026-11-20-matching-regression-configure-checkout.md) |
| 95 | `fn_80196b10` | **31/31** | 0 | **resolved** | REVERIFIED Matching 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |
| 96 | `fn_801ade40` | **28/28** | 0 | **resolved** | MATCHED 2026-12-09 — [promotion evidence](2026-12-08-near-match-queue-promotions.md) |
| 97 | `fn_801a7a48` | **35/35** | 0 | **resolved** | REVERIFIED Matching 2026-11-19 — [register blocker evidence](2026-11-19-register-initializer-return-matches.md) |

Entries 101–106 are documented in
`near-match-triage-2026-11-12.md`, including the permuter C-mode requirement
(sessions must compile with `-x c` and a C89 `base.c`, or mangled symbols
destroy the score) and the concrete next steps for each unit. Entry 102 is
resolved; its mechanism is now in
[`compiler-lever-playbook.md`](../evidence/compiler-lever-playbook.md).

## Register-copy cluster resolved — 2026-11-19

`fn_80199df8` (33/33), `fn_80199e7c` (34/34), `fn_80199f04` (46/46),
and `fn_80199fbc` (35/35) now return their input pointer and use sequential
field assignments. All four are Matching and pass the combined retail DOL
hash and zero-assembly checks. This resolves the missing `mr r9,r3`
initializer family. See [the controlled experiments and evidence](2026-11-19-register-initializer-return-matches.md).

Four stale register-matrix entries were also reverified and marked resolved:
`fn_80189668`, `fn_80194550`, `fn_80196b10`, and `fn_801a7a48`.
The other register-matrix families remain open; this is not a blanket closure.

## Resolution 2026-11-23 — astani_decode_char

Promoted after strict 63/63 verification. The final `fn_800D6AB4` call takes the current float at `self + 0x348`; passing zero had introduced an extra saved register and reload. All build gates pass; see [evidence](2026-11-23-five-selected-promotions.md).

## Resolution 2026-11-23 — fn_801b60e4

Promoted after strict 84/84 verification, zero asm instructions, retail SHA-1, and report/dashboard generation. Preserving the scalar across the virtual call and constructing the reference argument in the retail temporary layout resolves the FPR and frame differences. See [evidence](2026-11-23-five-selected-promotions.md).

## Resolution 2026-11-23 — text_iterator_step

Promoted after strict 74/74 verification and all build gates. Normalize the loaded unsigned short inside its zero branch and assign the normalized value to `start` on both branches; see [evidence](2026-11-23-five-selected-promotions.md).

## Resolution 2026-11-23 — collision_octree_load_face_lists

Promoted after strict 129/129 verification and all build gates. A two-word zero aggregate copy reproduces the distinct zero registers and prologue ordering; see [evidence](2026-11-23-five-selected-promotions.md).

## Remaining selected unit 2026-11-23 — fn_801b49c8

Fresh strict result is **56/58**, not the historical 57/58. Two instruction positions differ: retail emits `li r4,6; mr r5,r31` at +0x3c/+0x40; current source emits them in reverse. All other instructions and relocations match. Remains `NonMatching`, with production source unchanged. 81 isolated source probes did not resolve it; this is an open scheduling blocker, not a demonstrated compiler impossibility. See [review evidence](2026-11-23-five-selected-promotions.md).

## Resolved 2026-11-23 — player_attack_end and fn_80166104

Both promoted after strict instruction/relocation verification and all build gates. See [evidence](2026-11-23-big-five-promotions.md).

## Resolved 2026-11-23 — player_water_current

Strict stock verification 103/103 and all retail build gates pass. See [field aliasing and constant-lifetime evidence](2026-11-23-big-five-promotions.md).

## Resolved 2026-11-23 — fn_801b30c4

Strict stock verification 80/80 and all build gates pass. Branch layout and high-state field stores now match; see [evidence](2026-11-23-big-five-promotions.md).

## Reviewed 2026-11-23 — fn_80170598 remains blocked

Production is 304/312 bytes. Same-sized candidates retain vector pointer and FPR allocation differences; no exact candidate was found. See [probe evidence](2026-11-23-big-five-promotions.md).

## Review 2026-11-23 — remaining five near 70%

`fn_80197160` (46/46) and `fn_8019ba54` (44/44) are promoted with all gates passed. `player_death_trigger` now correctly tests the helper result for zero and reaches 47/52, but stays NonMatching. Constructor units `fn_8019b570` and `fn_80189790` remain blocked. See [full evidence](2026-11-23-other-five-promotions.md).

## New candidate review 2026-11-23

Promoted `player_carry_pickup` (47/47), `player_jump_transitions` (all five functions), and `player_glide_landing` (105/105). Six other candidates remain unresolved. Constructor loop offset and particle timing guards were corrected in NonMatching source. See [full results and remaining work](2026-11-23-new-nine-promotions.md).

## Retry 2026-11-23 — six remaining candidates

`player_air_scale` now has one exact 63/63 helper and an 81/84 companion, at 99.93% report similarity. `fn_80196a84` reaches 31/35 at 99.43% after restoring its inner OR flag and pointer copy. Both remain NonMatching. Four other structural retries found no exact candidate. No full-unit promotions claimed; see [stock evidence and residuals](2026-11-23-retry-six.md).

## Pending-pool probes — 2026-12-08

`correctworldandheartcounters` improved to **121/123** (`first@0024`) via `PairVec::operator[]` and `tools/sym_fixups.json` (`CJinxedGame::HeartsInWorld`); only `cmpwi r11,0; li r31,0` ordering remains (`sched1` places `jump`-hoisted `li r31,0` ahead of load-delayed `cmpwi`). `player_shadow_energy` improved to **83/89** (`first@0080`) via `int idx = *(int*)(self + 0xA64);` ghost `mr r5` spacer in `local-alloc`, leaving only `f0`/`f13` swap on `y`/`z`. `fn_801b49c8` (**56/58**), `player_angle_smoothing` (`24/24` + **31/38**), `fn_801ae710` (**144/150**), and scanned unit `fn_8016d41c` (**74/80**) remain NonMatching. See [five-pending-pool-probes-2026-12-08.md](2026-12-08-five-pending-pool-probes.md).

## Registry audit and pending-pool retry — 2026-12-08

31 unresolved rows were stale. 29 committed `Matching` units were re-verified strict N/N and are now marked resolved. `fn_801acf0c` (75/75) and `fn_8017d548` (77/77) match only through uncommitted working-tree edits; their `HEAD` sources still fail, so they stay open. `blocked-registry.json` dropped 84 committed-Matching entries. The 10 working-tree-only matches are flagged with `working_tree_match`.

A retry of the pending-pool units under stock ProDG (v1.76, via `wibo`) produced no new full match. `correctworldandheartcounters` reaches 122/123 only with a diagnostic shape. It shows that retail's zero must become ready no earlier than the `lwz r11` result. The native `3.9.3-v1.79-off` cc1plus mis-scores float-constant units, so probes from `tools/search/probe_shapes.py` need stock confirmation. See [blocked-registry-audit-2026-12-08.md](2026-12-08-blocked-registry-audit.md).

## Stock-compiler sweep — 2026-12-08

All 399 `NonMatching` units were compiled with stock ProDG and verified. None match. Not one unit had been mis-scored by the native compiler. Seventeen uncommitted working-tree promotions all verify N/N on stock. They still need the full DOL gates on the build machine before commit. `tools/search/probe_shapes.py` now uses the stock compiler. The ranked queue is in [stock-sweep-2026-12-08.md](2026-12-08-stock-sweep.md): 47 same-size single-function units and 276 size-differing ones, 35 of them one instruction off.

## Resolution 2026-12-09 — correctworldandheartcounters

`game/correctworldandheartcounters` is promoted to `Object(Matching, ...)` (`123/123`). Reusing a function-scope `char* tmp` between the guarded `listObj` load (`if (p20C != 0) { tmp = ...; listObj = tmp; } else { listObj = 0; }`) and the trailing vtable load (`tmp = *(char**)(actor + 0x260); char* vt = tmp;`) blocks `cse` dead-copy folding and pre-`combine` `jump` hoisting, keeping `li r31, 0` in its `else` block across `sched1` and `sched2` so `jump2` inserts it directly after `cmpwi r11, 0` and before `beq`. See [correctworldandheartcounters-match-2026-12-09.md](2026-12-09-correctworldandheartcounters-match.md).

`fn_8016673c` is [resolved](../units/fn_8016673C/2026-12-12-notes.md).

[StartTimer](2026-12-13-starttimer.md) is resolved at 88/88.

[Actor vector and initializer](2026-12-13-actor-vector-and-initializer.md) records fn_801b63fc at 141/141 and fn_801ae968 at 61/72.

[`fn_8019a564`](../units/fn_8019A564/2026-12-13-notes.md) is resolved at 79/79.

[`fn_8017a3e4`](../units/fn_8017A3E4/2026-12-13-notes.md) is resolved at 80/80.

[`player_combo_counter`](2026-12-14-player-combo-counter.md) is resolved at 57/57.

[`fn_801ae968`](../units/fn_801AE968/2026-12-14-notes.md) is resolved at 72/72. All 15 batch 5 units have now been promoted.

[`fn_801b0d64`](2026-12-14-timers-and-candidates.md) is resolved at 94/94.

[`fn_8019fe00`](2026-12-14-timers-and-candidates.md) is resolved at 97/97.

[`fn_8019d5dc`](2026-12-14-player-slots-and-vector-test.md) is resolved at 134/134.

[`fn_801b1a48`](2026-12-14-player-slots-and-vector-test.md) is resolved at 116/116.

[`fn_801719e0`](2026-12-14-turns-vectors-and-switch.md) is resolved at 131/131.

[`fn_80173618`](2026-12-14-turns-vectors-and-switch.md) is resolved at 137/137.

[`fn_801ab75c`](2026-12-14-turns-vectors-and-switch.md) is resolved at 137/137.

[`fn_801aea88`](2026-12-14-turns-vectors-and-switch.md) is resolved at 169/169.

[`fn_801716a4`](2026-12-14-turns-vectors-and-switch.md) is resolved at 109/109.

[`fn_80172944`](2026-12-16-velocity-and-rotation.md) is resolved at 147/147.

[`fn_8016c970`](2026-12-16-velocity-and-rotation.md) is resolved at 83/83.

[`fn_801bae68`](2026-12-16-xz-normalization.md) is resolved at 159/159.

[`fn_801af40c`](2026-12-16-xz-normalization.md) is resolved at 124/124.

[`fn_801b7978`](2026-12-16-xz-normalization.md) is resolved at 166/166.

[`fn_801b9e0c`](2026-12-16-xz-normalization.md) is resolved at 265/265.

[`fn_801ba544`](2026-12-16-vector-scale.md) is resolved at 128/128.

[`fn_801b6630`](2026-12-16-vector-scale.md) is resolved at 115/115.

[`fn_801b8a18`](2026-12-16-timers-collision.md) is resolved at 103/103.

[`player_spin_cutoff`](2026-12-16-timers-collision.md) is resolved at 76/76.

[`player_suit_revert`](2026-12-16-timers-collision.md) is resolved at 106/106.

[`fn_8017e50c`](2026-12-16-turn-and-movement.md) is resolved at 117/117.

[`fn_8016f5fc`](2026-12-16-turn-and-movement.md) is resolved at 155/155.

[`fn_8017a108`](2026-12-16-turn-and-movement.md) is resolved at 121/121.

[`player_glide_turning`](2026-12-16-turn-and-movement.md) is resolved at 114/114.

[`player_cliff_reach`](2026-12-16-turn-and-movement.md) is resolved at 106/106.

[`player_swim_dive`](2026-12-16-turn-and-movement.md) is resolved at 87/87.

[`player_death_sequence`](2026-12-16-turn-and-movement.md) is resolved at 89/89.

[`fn_8016043c`](2026-12-16-vector-and-iterator.md) is resolved at 124/124.

[`player_ledge_hop`](2026-12-16-vector-and-iterator.md) is resolved at 106/106.

[`fn_801aaf68`](2026-12-16-vector-and-iterator.md) is resolved at 142/142.

[`fn_8018f14c`](2026-12-16-vector-and-iterator.md) is resolved at 97/97.

[`fn_8015f474`](2026-12-16-vector-and-iterator.md) is resolved at 156/156.

[`fn_80179684`](2026-12-16-vector-and-iterator.md) is resolved at 99/99.

[`fn_80161c30`](2026-12-16-actor-list-loops.md) is resolved at 80/80.

[`player_swim_boost`](2026-12-16-actor-list-loops.md) is resolved at 124/124.

[`player_health_heal`](2026-12-16-player-mode-and-cliff.md) is resolved at 91/91.

[`player_swim_paddle`](2026-12-16-player-mode-and-cliff.md) is resolved at 116/116.

[`player_cliff_recovery`](2026-12-16-player-recovery-and-distance.md) is resolved at 131/131.

[`fn_801adac0`](2026-12-16-player-recovery-and-distance.md) is resolved at 103/103.

[`fn_801ad570`](2026-12-16-player-recovery-and-distance.md) is resolved at 121/121.

[`fn_8018a40c`](../units/fn_8018A40C/2026-12-17-match.md) is resolved at 746/746.

[`player_cliff_swing`](2026-12-17-player-cliff-swing.md) is resolved at 138/138.

[`fn_8017a524`](2026-12-17-guarded-mode-reads.md) is resolved at 152/152.

[`fn_8018f658`](2026-12-17-guarded-mode-reads.md) is resolved at 137/137.

[`fn_8017738c`](2026-12-17-guarded-mode-reads.md) is resolved at 193/193.

[`fn_801b8bb4`](2026-12-17-guarded-mode-reads.md) is resolved at 264/264.

[`fn_8016f868`](2026-12-17-pitch-and-turn.md) is resolved at 279/279.

[`fn_8016d960`](2026-12-17-climbing-vectors.md) is resolved at 258/258.

[`fn_801752f4`](2026-12-17-climbing-vectors.md) is resolved at 139/139.

[`fn_801744cc`](2026-12-17-climbing-vectors.md) is resolved at 117/117.

[`fn_801ad754`](2026-12-17-direction-copy.md) is resolved at 219/219.
