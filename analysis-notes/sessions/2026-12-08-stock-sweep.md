# Stock-compiler sweep of NonMatching units — 2026-12-08

All 399 `NonMatching` game units in the working-tree `configure.py` were compiled with stock SN ProDG 3.9.3 (`ngccc.exe` under `wibo`, the ninja flags plus any `extra_cflags`). Each was then checked with `tools/verify_unit.py <target> <compiled> --all`. No source was changed.

**Result: 0 of 399 match.** None of the `NonMatching` units were mis-scored by the old native compiler. Every one has a real residual.

* 47 units have one failing function of the **same size** as retail (instruction-position mismatches only).
* 276 units have one failing function whose **size differs**; 35 are exactly one instruction off.
* 68 units have several failing functions.
* 8 units fail the symbol-count check before any function is compared.

Frame-only check: after normalising every `N(r1)` offset and the `stwu`/`addi r1` frame size, **no** same-size unit becomes exact. So the frame-padding lever alone does not promote anything; each residual also involves scheduling or allocation.

## Working-tree promotions (uncommitted)

These 17 units are flipped to `Matching` in the uncommitted `configure.py`, with edited sources. All 17 verify N/N under stock ProDG. A grep finds no `asm` in any of them:

| Unit | Stock result |
| --- | --- |
| `fn_801acf0c` | OK 75/75 |
| `fn_8017d548` | OK 77/77 |
| `fn_8019863c` | OK 39/39 |
| `fn_801b630c` | OK 60/60 |
| `fn_801715cc` | OK 54/54 |
| `apply_30clinkeventtodisplayjinxmessagecfp6cactorp6cactorp6cactor` | OK 55/55 |
| `player_claw_damage` | OK 66/66 |
| `fn_8016cfd8` | OK 72/72 |
| `player_portal_check` | OK 64/64 |
| `fn_8017722c` | OK 88/88 |
| `player_attack_combo1` | OK 135/135 |
| `player_carry_weight` | OK 106/106 |
| `fn_8017e210` | OK 93/93 |
| `fn_8019de8c` | OK 89/89 |
| `bosses_cmummyball` | OK 89/89 |
| `fn_801b1644` | OK 162/162 |
| `bosses_cnormalyabu1` | OK 84/84 |

The full gates (`ninja`, `sha1sum -c config/GJXP51/build.sha1`, `tools/asmcheck.py`) could not run here: the linked shell has no `ninja` and cannot run `wibo`. They must run on the build machine before commit. `bosses_cnormalyabu1` may also need the uncommitted `HandleHey` entry in `tools/sym_fixups.json`.

## Ranked queue — same size, one failing function

| Mismatched insns | Unit | Function | Matched | Functions in unit |
| ---: | --- | --- | --- | ---: |
| 2 | `correctworldandheartcounters` | `CorrectWorldAndHeartCounters` | 121/123 | 1 |
| 2 | `fn_801b49c8` | `fn_801B49C8` | 56/58 | 1 |
| 6 | `fn_8016d41c` | `fn_8016D41C` | 74/80 | 1 |
| 6 | `fn_801ae710` | `fn_801AE710` | 144/150 | 1 |
| 6 | `player_shadow_energy` | `fn_80188468` | 83/89 | 1 |
| 7 | `player_angle_smoothing` | `fn_80117474` | 31/38 | 2 |
| 8 | `fn_8019af9c` | `fn_8019AF9C` | 45/53 | 1 |
| 9 | `fn_801ade40` | `fn_801ADE40` | 19/28 | 1 |
| 10 | `fn_801abc10` | `fn_801ABC10` | 75/85 | 1 |
| 11 | `fn_8015ce34` | `fn_8015CE34` | 21/32 | 1 |
| 11 | `fn_8015cf2c` | `fn_8015CF2C` | 21/32 | 1 |
| 11 | `fn_8015d024` | `fn_8015D024` | 21/32 | 1 |
| 11 | `fn_8017c76c` | `fn_8017C76C` | 117/128 | 1 |
| 14 | `fn_801b263c` | `fn_801B263C` | 37/51 | 1 |
| 17 | `fn_8019aa64` | `fn_8019AA64` | 112/129 | 1 |
| 18 | `fn_80193624` | `fn_80193624` | 18/36 | 1 |
| 24 | `fn_801ba744` | `fn_801BA744` | 50/74 | 1 |
| 24 | `view_horizontal_look` | `HorizLookAt__4viewFQ24view6systemRC7vector3` | 175/199 | 1 |
| 26 | `player_attack_recovery` | `fn_80180E90` | 36/62 | 1 |
| 30 | `fn_801af1e0` | `fn_801AF1E0` | 109/139 | 1 |
| 32 | `fn_801609dc` | `fn_801609DC` | 67/99 | 1 |
| 33 | `fn_8015efa4` | `fn_8015EFA4` | 37/70 | 1 |
| 34 | `fn_8017ad40` | `fn_8017AD40` | 64/98 | 1 |
| 35 | `fn_801a3994` | `fn_801A3994` | 27/62 | 1 |
| 36 | `fn_80179970` | `fn_80179970` | 22/58 | 1 |
| 36 | `text_iterator_format` | `fn_801A0E30` | 41/77 | 1 |
| 37 | `fn_801b2574` | `fn_801B2574` | 13/50 | 1 |
| 37 | `text_iterator_advance` | `fn_801A0C3C` | 41/78 | 1 |
| 38 | `chudlinkevent_apply` | `Apply__13CHudLinkEventPvN21` | 80/118 | 1 |
| 43 | `fn_801a3bbc` | `fn_801A3BBC` | 20/63 | 1 |
| 45 | `fn_8017019c` | `fn_8017019C` | 66/111 | 1 |
| 45 | `fn_801a330c` | `fn_801A330C` | 10/55 | 1 |
| 45 | `fn_801a33e8` | `fn_801A33E8` | 10/55 | 1 |
| 46 | `fn_801a389c` | `fn_801A389C` | 16/62 | 1 |
| 48 | `fn_801bac3c` | `fn_801BAC3C` | 91/139 | 1 |
| 49 | `fn_8016ec40` | `fn_8016EC40` | 65/114 | 1 |
| 49 | `fn_801ab980` | `fn_801AB980` | 23/72 | 1 |
| 49 | `fn_801b7c10` | `fn_801B7C10` | 30/79 | 1 |
| 50 | `fn_801b0d64` | `fn_801B0D64` | 44/94 | 1 |
| 53 | `player_suit_revert` | `fn_80188AF4` | 53/106 | 1 |
| 54 | `fn_8015ddf8` | `fn_8015DDF8` | 65/119 | 1 |
| 77 | `fn_80173f94` | `fn_80173F94` | 41/118 | 1 |
| 81 | `fn_801ab75c` | `fn_801AB75C` | 56/137 | 1 |
| 87 | `fn_80175a7c` | `fn_80175A7C` | 9/96 | 1 |
| 103 | `fn_801ab574` | `fn_801AB574` | 19/122 | 1 |
| 132 | `fn_801aed2c` | `fn_801AED2C` | 9/141 | 1 |
| 183 | `fn_80199978` | `fn_80199978` | 21/204 | 1 |

## Ranked queue — size differs, one failing function

| Insn delta | Unit | Function | Compiled/retail insns | Functions in unit |
| ---: | --- | --- | --- | ---: |
| 1 | `csun_setup` | `CSun::Setup` | 71/72 | 1 |
| 1 | `fn_8015d670` | `fn_8015D670` | 135/134 | 1 |
| 1 | `fn_801607fc` | `fn_801607FC` | 64/65 | 1 |
| 1 | `fn_80167288` | `fn_80167288` | 67/68 | 1 |
| 1 | `fn_80167990` | `fn_80167990` | 235/234 | 1 |
| 1 | `fn_8016ef28` | `fn_8016EF28` | 184/185 | 1 |
| 1 | `fn_80179684` | `fn_80179684` | 98/99 | 1 |
| 1 | `fn_8017e384` | `fn_8017E384` | 97/98 | 1 |
| 1 | `fn_8017e934` | `fn_8017E934` | 278/277 | 1 |
| 1 | `fn_8017f8d8` | `fn_8017F8D8` | 102/101 | 1 |
| 1 | `fn_80189790` | `fn_80189790` | 62/63 | 1 |
| 1 | `fn_80189be4` | `fn_80189BE4` | 86/85 | 1 |
| 1 | `fn_8019ac68` | `fn_8019AC68` | 54/55 | 1 |
| 1 | `fn_8019ad44` | `fn_8019AD44` | 149/150 | 1 |
| 1 | `fn_8019b570` | `fn_8019B570` | 53/54 | 1 |
| 1 | `fn_8019cdcc` | `fn_8019CDCC` | 60/61 | 1 |
| 1 | `fn_8019d5dc` | `fn_8019D5DC` | 135/134 | 1 |
| 1 | `fn_8019dff0` | `fn_8019DFF0` | 130/131 | 1 |
| 1 | `fn_8019e5bc` | `fn_8019E5BC` | 84/85 | 1 |
| 1 | `fn_8019f818` | `fn_8019F818` | 145/146 | 1 |
| 1 | `fn_801ae520` | `fn_801AE520` | 125/124 | 1 |
| 1 | `fn_801ae968` | `fn_801AE968` | 73/72 | 1 |
| 1 | `fn_801af0f4` | `fn_801AF0F4` | 58/59 | 1 |
| 1 | `fn_801b13b0` | `fn_801B13B0` | 164/165 | 1 |
| 1 | `fn_801b1a48` | `fn_801B1A48` | 115/116 | 1 |
| 1 | `fn_801b2040` | `fn_801B2040` | 103/104 | 1 |
| 1 | `fn_801bc018` | `fn_801BC018` | 72/71 | 1 |
| 1 | `player_cliff_climb_up` | `fn_80169B70` | 75/76 | 1 |
| 1 | `player_death_trigger` | `fn_80188234` | 51/52 | 1 |
| 1 | `player_portal_enter` | `fn_80182870` | 71/70 | 1 |
| 1 | `player_swim_drift` | `fn_80178B20` | 67/68 | 1 |
| 1 | `player_swim_idle` | `fn_80177EDC` | 73/72 | 1 |
| 1 | `player_swim_input` | `fn_80178A20` | 63/64 | 1 |
| 1 | `player_swim_surface` | `fn_80177D00` | 73/74 | 1 |
| 1 | `text_iterator_cause` | `HandleCause__13CTextIteratoriPvPCc` | 223/224 | 1 |
| 2 | `conditionistrue_19chitbycreaturecausecfpc6cactorpc6cactorpcv` | `ConditionIsTrue__19CHitByCreatureCauseCFPC6CActorPC6CActorPCv` | 95/93 | 1 |
| 2 | `cspawnonlevelreloadlinkevent_apply` | `Apply__C28CSpawnOnLevelReloadLinkEventP6CActorN21` | 104/102 | 1 |
| 2 | `fn_8015bc3c` | `fn_8015BC3C` | 124/126 | 1 |
| 2 | `fn_8015dfd4` | `fn_8015DFD4` | 280/282 | 1 |
| 2 | `fn_8016062c` | `fn_8016062C` | 118/116 | 1 |
| 2 | `fn_80167510` | `fn_80167510` | 67/65 | 1 |
| 2 | `fn_8016bfb4` | `fn_8016BFB4` | 151/153 | 1 |
| 2 | `fn_8016c218` | `fn_8016C218` | 191/189 | 1 |
| 2 | `fn_8016de90` | `fn_8016DE90` | 60/58 | 1 |
| 2 | `fn_8016e51c` | `fn_8016E51C` | 101/103 | 1 |
| 2 | `fn_80170358` | `fn_80170358` | 89/87 | 1 |
| 2 | `fn_80170598` | `fn_80170598` | 76/78 | 1 |
| 2 | `fn_801723ec` | `fn_801723EC` | 274/276 | 1 |
| 2 | `fn_80173618` | `fn_80173618` | 139/137 | 1 |
| 2 | `fn_80179810` | `fn_80179810` | 86/88 | 1 |
| 2 | `fn_8017c5cc` | `fn_8017C5CC` | 102/104 | 1 |
| 2 | `fn_801895c8` | `fn_801895C8` | 38/40 | 1 |
| 2 | `fn_80196c74` | `fn_80196C74` | 29/27 | 1 |
| 2 | `fn_8019c3c8` | `fn_8019C3C8` | 113/115 | 1 |
| 2 | `fn_8019fe00` | `fn_8019FE00` | 95/97 | 1 |
| 2 | `fn_801a3a8c` | `fn_801A3A8C` | 78/76 | 1 |
| 2 | `fn_801aef60` | `fn_801AEF60` | 103/101 | 1 |
| 2 | `fn_801b63fc` | `fn_801B63FC` | 139/141 | 1 |
| 2 | `player_combo_counter` | `fn_80181F74` | 55/57 | 1 |
| 2 | `spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color` | `Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color` | 89/91 | 1 |
| 2 | `wallinfrontofplayer_13cplayerobjectcfrc10ccollision` | `WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision` | 86/88 | 1 |
| 3 | `bosses_cnormalyabu1_801b7fc0` | `Bosses::CNormalYabu1::HandleHey` | 121/124 | 1 |
| 3 | `cvexxcountdownlinkevent_starttimer` | `CVexxCountdownLinkEvent::StartTimer` | 85/88 | 1 |
| 3 | `fn_8015abe8` | `fn_8015ABE8` | 147/144 | 1 |
| 3 | `fn_8015af68` | `fn_8015AF68` | 438/435 | 1 |
| 3 | `fn_8015c578` | `fn_8015C578` | 73/76 | 1 |
| 3 | `fn_8016cabc` | `fn_8016CABC` | 150/153 | 1 |
| 3 | `fn_8016eac8` | `fn_8016EAC8` | 91/94 | 1 |
| 3 | `fn_801719e0` | `fn_801719E0` | 128/131 | 1 |
| 3 | `fn_8017e6e0` | `fn_8017E6E0` | 96/93 | 1 |
| 3 | `fn_8017f34c` | `fn_8017F34C` | 275/272 | 1 |
| 3 | `fn_801adac0` | `fn_801ADAC0` | 100/103 | 1 |
| 3 | `fn_801b0edc` | `fn_801B0EDC` | 169/172 | 1 |
| 3 | `fn_801b2cf4` | `fn_801B2CF4` | 87/90 | 1 |
| 3 | `fn_801b3dd4` | `fn_801B3DD4` | 47/50 | 1 |
| 3 | `fn_801ba86c` | `fn_801BA86C` | 95/98 | 1 |
| 3 | `fn_801bc54c` | `fn_801BC54C` | 112/115 | 1 |
| 3 | `fn_801bc8a8` | `fn_801BC8A8` | 109/106 | 1 |
| 3 | `hud_meter_ticks` | `fn_8015A394` | 83/86 | 1 |
| 3 | `setup_13cplayerobjectfv` | `Setup__13CPlayerObjectFv` | 368/371 | 1 |
| 4 | `cvexxtextmessage_ct` | `CVexxTextMessage::__ct` | 107/111 | 1 |
| 4 | `fn_8015f474` | `fn_8015F474` | 152/156 | 1 |
| 4 | `fn_80167640` | `fn_80167640` | 124/128 | 1 |
| 4 | `fn_8016f868` | `fn_8016F868` | 283/279 | 1 |
| 4 | `fn_8017dfc0` | `fn_8017DFC0` | 76/80 | 1 |
| 4 | `fn_8017e50c` | `fn_8017E50C` | 121/117 | 1 |
| 4 | `fn_801a3674` | `fn_801A3674` | 79/75 | 1 |
| 4 | `fn_801aea88` | `fn_801AEA88` | 165/169 | 1 |
| 4 | `fn_801b7978` | `fn_801B7978` | 162/166 | 1 |
| 4 | `fn_801b81b0` | `fn_801B81B0` | 101/105 | 1 |
| 4 | `fn_801b8a18` | `fn_801B8A18` | 99/103 | 1 |
| 4 | `fn_801ba544` | `fn_801BA544` | 124/128 | 1 |
| 4 | `player_heart_absorb` | `fn_801885CC` | 102/106 | 1 |
| 5 | `fn_8015be34` | `fn_8015BE34` | 176/181 | 1 |
| 5 | `fn_8015c108` | `fn_8015C108` | 154/159 | 1 |
| 5 | `fn_8015d264` | `fn_8015D264` | 137/142 | 1 |
| 5 | `fn_80164168` | `fn_80164168` | 1098/1093 | 1 |
| 5 | `fn_8016e194` | `fn_8016E194` | 72/77 | 1 |
| 5 | `fn_8016e808` | `fn_8016E808` | 171/176 | 1 |
| 5 | `fn_8016fcc4` | `fn_8016FCC4` | 305/310 | 1 |
| 5 | `fn_80172944` | `fn_80172944` | 142/147 | 1 |
| 5 | `fn_8017a108` | `fn_8017A108` | 126/121 | 1 |
| 5 | `fn_8017a918` | `fn_8017A918` | 205/210 | 1 |
| 5 | `fn_8018f2d0` | `fn_8018F2D0` | 160/165 | 1 |
| 5 | `fn_8018f658` | `fn_8018F658` | 132/137 | 1 |
| 5 | `fn_801ad570` | `fn_801AD570` | 126/121 | 1 |
| 5 | `fn_801b6f00` | `fn_801B6F00` | 170/175 | 1 |
| 5 | `player_carry_walk` | `fn_80184194` | 158/163 | 1 |
| 6 | `cvexxtextmessage_assignandformattext` | `CVexxTextMessage::AssignAndFormatText` | 288/294 | 1 |
| 6 | `fn_8015f0bc` | `fn_8015F0BC` | 89/95 | 1 |
| 6 | `fn_80162cdc` | `fn_80162CDC` | 147/153 | 1 |
| 6 | `fn_80165fb0` | `fn_80165FB0` | 79/85 | 1 |
| 6 | `fn_801716a4` | `fn_801716A4` | 103/109 | 1 |
| 6 | `fn_80171cb0` | `fn_80171CB0` | 228/234 | 1 |
| 6 | `fn_8019c594` | `fn_8019C594` | 114/120 | 1 |
| 6 | `fn_801b6630` | `fn_801B6630` | 109/115 | 1 |
| 7 | `fn_8016043c` | `fn_8016043C` | 117/124 | 1 |
| 7 | `fn_80161c30` | `fn_80161C30` | 73/80 | 1 |
| 7 | `fn_801624f8` | `fn_801624F8` | 292/285 | 1 |
| 7 | `fn_801706d0` | `fn_801706D0` | 167/174 | 1 |
| 7 | `fn_80175754` | `fn_80175754` | 143/136 | 1 |
| 7 | `fn_80188da8` | `fn_80188DA8` | 72/79 | 1 |
| 7 | `fn_801892ec` | `fn_801892EC` | 176/183 | 1 |
| 7 | `fn_8018f14c` | `fn_8018F14C` | 104/97 | 1 |
| 7 | `fn_8019fa60` | `fn_8019FA60` | 81/88 | 1 |
| 7 | `fn_801bb498` | `fn_801BB498` | 219/226 | 1 |
| 7 | `player_shore_reach` | `fn_80179508` | 88/95 | 1 |
| 8 | `calculateredirectedstepparalleltowall_13cplayerobjectcfrc10ccollisionf` | `CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf` | 285/293 | 1 |
| 8 | `fn_8015e43c` | `fn_8015E43C` | 332/340 | 1 |
| 8 | `fn_8016673c` | `fn_8016673C` | 33/41 | 1 |
| 8 | `fn_8019a564` | `fn_8019A564` | 71/79 | 1 |
| 8 | `fn_801b2708` | `fn_801B2708` | 343/351 | 1 |
| 9 | `fn_8015cb8c` | `fn_8015CB8C` | 141/132 | 1 |
| 9 | `fn_8016c970` | `fn_8016C970` | 92/83 | 1 |
| 9 | `fn_8017a3e4` | `fn_8017A3E4` | 71/80 | 1 |
| 9 | `fn_8017a524` | `fn_8017A524` | 161/152 | 1 |
| 9 | `fn_801b67fc` | `fn_801B67FC` | 86/95 | 1 |
| 10 | `fn_80166250` | `fn_80166250` | 305/315 | 1 |
| 10 | `fn_80170d80` | `fn_80170D80` | 210/220 | 1 |
| 10 | `fn_8017ed88` | `fn_8017ED88` | 244/254 | 1 |
| 10 | `fn_8019a790` | `fn_8019A790` | 171/181 | 1 |
| 10 | `fn_801aaf68` | `fn_801AAF68` | 132/142 | 1 |
| 10 | `fn_801ad234` | `fn_801AD234` | 197/207 | 1 |
| 10 | `fn_801af708` | `fn_801AF708` | 225/235 | 1 |
| 11 | `fn_80162088` | `fn_80162088` | 185/196 | 1 |
| 11 | `fn_8017ac60` | `fn_8017AC60` | 45/56 | 1 |
| 11 | `fn_801bae68` | `fn_801BAE68` | 148/159 | 1 |
| 12 | `fn_8015b634` | `fn_8015B634` | 374/386 | 1 |
| 12 | `fn_8015c890` | `fn_8015C890` | 179/191 | 1 |
| 12 | `fn_8016f340` | `fn_8016F340` | 163/175 | 1 |
| 12 | `fn_80174920` | `fn_80174920` | 176/164 | 1 |
| 12 | `fn_8017f180` | `fn_8017F180` | 103/115 | 1 |
| 12 | `fn_801aa780` | `fn_801AA780` | 126/138 | 1 |
| 13 | `fn_8016f5fc` | `fn_8016F5FC` | 142/155 | 1 |
| 13 | `fn_801746a0` | `fn_801746A0` | 147/160 | 1 |
| 13 | `fn_801af40c` | `fn_801AF40C` | 111/124 | 1 |
| 13 | `fn_801b99a4` | `fn_801B99A4` | 220/233 | 1 |
| 13 | `spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3` | `SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3` | 194/207 | 1 |
| 14 | `fn_801752f4` | `fn_801752F4` | 125/139 | 1 |
| 14 | `fn_80175520` | `fn_80175520` | 155/141 | 1 |
| 14 | `fn_8019e2fc` | `fn_8019E2FC` | 162/176 | 1 |
| 15 | `bosses_csumo` | `Bosses::CSumo::EnterStunnedMode` | 151/166 | 1 |
| 15 | `fn_8016b124` | `fn_8016B124` | 297/312 | 1 |
| 15 | `fn_8016b6c0` | `fn_8016B6C0` | 390/375 | 1 |
| 15 | `fn_8016c64c` | `fn_8016C64C` | 143/128 | 1 |
| 15 | `fn_801744cc` | `fn_801744CC` | 102/117 | 1 |
| 15 | `fn_8017d67c` | `fn_8017D67C` | 182/197 | 1 |
| 15 | `fn_8018988c` | `fn_8018988C` | 199/214 | 1 |
| 15 | `fn_8019c024` | `fn_8019C024` | 147/162 | 1 |
| 15 | `fn_8019f37c` | `fn_8019F37C` | 219/234 | 1 |
| 16 | `cspecialcaselinkevent_determinepausemenuhinttext` | `CSpecialCaseLinkEvent::DeterminePauseMenuHintText` | 286/302 | 1 |
| 16 | `fn_80165618` | `fn_80165618` | 139/155 | 1 |
| 16 | `fn_8019cec0` | `fn_8019CEC0` | 340/356 | 1 |
| 16 | `fn_801aac70` | `fn_801AAC70` | 174/190 | 1 |
| 16 | `handlefootspherecollision_13cplayerobjectfrc10ccollisionf` | `HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf` | 721/737 | 1 |
| 16 | `setglobalfingertoselectedheartactor` | `SetGlobalFingerToSelectedHeartActor` | 218/234 | 1 |
| 17 | `fn_8015e98c` | `fn_8015E98C` | 157/174 | 1 |
| 17 | `fn_80160b68` | `fn_80160B68` | 297/314 | 1 |
| 17 | `fn_801733d8` | `fn_801733D8` | 127/144 | 1 |
| 18 | `fn_80170988` | `fn_80170988` | 236/254 | 1 |
| 18 | `fn_8017da74` | `fn_8017DA74` | 295/313 | 1 |
| 18 | `spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3` | `SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3` | 152/170 | 1 |
| 19 | `fn_8016d0f8` | `fn_8016D0F8` | 182/201 | 1 |
| 20 | `fn_80166940` | `fn_80166940` | 354/374 | 1 |
| 20 | `fn_8017738c` | `fn_8017738C` | 173/193 | 1 |
| 21 | `cvexxtextmessage_render` | `CVexxTextMessage::Render` | 388/409 | 1 |
| 21 | `fn_8015fd14` | `fn_8015FD14` | 174/195 | 1 |
| 21 | `fn_80179ca8` | `fn_80179CA8` | 259/280 | 1 |
| 21 | `fn_8017fa6c` | `fn_8017FA6C` | 171/192 | 1 |
| 22 | `fn_80176394` | `fn_80176394` | 181/203 | 1 |
| 22 | `fn_80179a58` | `fn_80179A58` | 126/148 | 1 |
| 23 | `fn_8016d960` | `fn_8016D960` | 235/258 | 1 |
| 24 | `fn_8016527c` | `fn_8016527C` | 207/231 | 1 |
| 24 | `fn_80165884` | `fn_80165884` | 435/459 | 1 |
| 24 | `fn_8017416c` | `fn_8017416C` | 192/216 | 1 |
| 24 | `fn_80174ca4` | `fn_80174CA4` | 380/404 | 1 |
| 24 | `fn_8017c96c` | `fn_8017C96C` | 163/187 | 1 |
| 24 | `fn_8019b070` | `fn_8019B070` | 296/320 | 1 |
| 25 | `fn_8016d55c` | `fn_8016D55C` | 232/257 | 1 |
| 25 | `fn_801ad754` | `fn_801AD754` | 194/219 | 1 |
| 26 | `fn_8018ca1c` | `fn_8018CA1C` | 782/756 | 1 |
| 26 | `fn_8019da14` | `fn_8019DA14` | 260/286 | 1 |
| 26 | `fn_801b8430` | `fn_801B8430` | 352/378 | 1 |
| 26 | `fn_801b9e0c` | `fn_801B9E0C` | 239/265 | 1 |
| 28 | `checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision` | `CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision` | 327/355 | 1 |
| 28 | `player_glide_velocity` | `CPlayerObject::CalculateGlidingVelocity` | 167/195 | 1 |
| 30 | `fn_8019ef88` | `fn_8019EF88` | 101/131 | 1 |
| 30 | `fn_801bb0e4` | `fn_801BB0E4` | 207/237 | 1 |
| 34 | `fn_8017124c` | `fn_8017124C` | 190/224 | 1 |
| 34 | `fn_801a1028` | `fn_801A1028` | 519/553 | 1 |
| 35 | `fn_80189d38` | `fn_80189D38` | 305/340 | 1 |
| 36 | `fn_80175bfc` | `fn_80175BFC` | 358/394 | 1 |
| 36 | `fn_801777d0` | `fn_801777D0` | 296/332 | 1 |
| 36 | `fn_8017cc58` | `fn_8017CC58` | 262/298 | 1 |
| 38 | `fn_8018b1a8` | `fn_8018B1A8` | 1478/1440 | 1 |
| 45 | `fn_8015d888` | `fn_8015D888` | 249/294 | 1 |
| 48 | `fn_801bb990` | `fn_801BB990` | 370/418 | 1 |
| 49 | `fn_8017383c` | `fn_8017383C` | 421/470 | 1 |
| 52 | `fn_801b8bb4` | `fn_801B8BB4` | 212/264 | 1 |
| 56 | `fn_801a18cc` | `fn_801A18CC` | 453/509 | 1 |
| 60 | `player_spin_cutoff` | `fn_80181D9C` | 16/76 | 1 |
| 63 | `player_swim_dive` | `fn_80177FFC` | 24/87 | 1 |
| 64 | `fn_801b8fd4` | `fn_801B8FD4` | 564/628 | 1 |
| 73 | `collision_octree_unload` | `unload__16CCollisionOctree` | 44/117 | 1 |
| 73 | `fn_801766c0` | `fn_801766C0` | 516/589 | 1 |
| 76 | `player_death_sequence` | `fn_80188304` | 13/89 | 1 |
| 78 | `fn_8017d100` | `fn_8017D100` | 196/274 | 1 |
| 79 | `fn_8018a40c` | `fn_8018A40C` | 667/746 | 1 |
| 83 | `player_health_heal` | `fn_80187820` | 8/91 | 1 |
| 90 | `player_ledge_hop` | `fn_8016A2E8` | 16/106 | 1 |
| 90 | `player_swim_paddle` | `fn_80178C30` | 26/116 | 1 |
| 93 | `collision_part_info_new` | `New__Q214CCollisionPart9CPartInfoCFv` | 32/125 | 1 |
| 95 | `player_swim_boost` | `fn_80178E00` | 29/124 | 1 |
| 96 | `player_cliff_reach` | `fn_8016A490` | 10/106 | 1 |
| 99 | `player_cliff_recovery` | `fn_80168E9C` | 32/131 | 1 |
| 113 | `player_cliff_swing` | `fn_8016A638` | 25/138 | 1 |
| 115 | `player_uppercut` | `fn_80182058` | 26/141 | 1 |
| 116 | `fn_8016e2c8` | `fn_8016E2C8` | 33/149 | 1 |
| 116 | `fn_8018afb4` | `fn_8018AFB4` | 9/125 | 1 |
| 116 | `fn_8018c828` | `fn_8018C828` | 9/125 | 1 |
| 116 | `player_carry_hold` | `fn_80183BD8` | 13/129 | 1 |
| 118 | `fn_8019fbc0` | `fn_8019FBC0` | 26/144 | 1 |
| 119 | `fn_801b5d88` | `fn_801B5D88` | 31/150 | 1 |
| 124 | `collision_octree_traverse` | `fn_8011F39C` | 61/185 | 1 |
| 129 | `player_water_buoyancy` | `fn_80178534` | 30/159 | 1 |
| 130 | `collision_octree_part_info` | `ParseProperty__Q214CCollisionPart9CPartInfoFR15CTextFileParser` | 2/132 | 1 |
| 133 | `player_cliff_jump` | `fn_8016A064` | 28/161 | 1 |
| 138 | `player_cliff_shimmy` | `fn_80168B1C` | 29/167 | 1 |
| 140 | `player_water_submerge` | `fn_80178FF0` | 6/146 | 1 |
| 143 | `player_carry_throw` | `fn_80183DDC` | 33/176 | 1 |
| 144 | `player_cliff_drop` | `fn_80169CA0` | 30/174 | 1 |
| 155 | `player_water_leap` | `fn_80179238` | 25/180 | 1 |
| 161 | `fn_8018d5ec` | `fn_8018D5EC` | 1420/1581 | 1 |
| 168 | `player_damage_burn` | `fn_80186248` | 5/173 | 1 |
| 169 | `player_damage_electric` | `fn_801864FC` | 4/173 | 1 |
| 177 | `player_suit_transform` | `fn_80188810` | 8/185 | 1 |
| 189 | `collision_octree_load_nodes` | `fn_8011E8DC` | 52/241 | 1 |
| 231 | `player_carry_align` | `fn_801847CC` | 8/239 | 1 |
| 234 | `player_damage_flinch` | `fn_80185E04` | 39/273 | 1 |
| 252 | `bosses_cbasenormalyabu` | `Bosses::CBaseNormalYabu::Update` | 1/253 | 1 |
| 256 | `player_cliff_detection` | `fn_8016859C` | 34/290 | 1 |
| 278 | `player_dive_strike` | `fn_8018228C` | 28/306 | 1 |
| 306 | `collision_octree_load` | `CCollisionOctree::Load` | 24/330 | 1 |
| 334 | `player_portal_cross` | `HandlePortalCrossed__13CPlayerObjectFP7CPortalP6CActor` | 25/359 | 1 |
| 346 | `player_health_drain` | `fn_80187280` | 14/360 | 1 |
| 373 | `player_ground_pound` | `fn_80180F88` | 31/404 | 1 |
| 388 | `player_claw_spin` | `fn_8018173C` | 20/408 | 1 |
| 486 | `player_respawn_point` | `fn_80187A78` | 9/495 | 1 |
| 493 | `player_claw_slash` | `fn_80180660` | 31/524 | 1 |
| 575 | `collision_octree_sphere_collision` | `fn_801213C0` | 55/630 | 1 |
| 610 | `player_portal_teleport` | `fn_80182988` | 31/641 | 1 |
| 652 | `player_ledge_grab` | `fn_801690A8` | 38/690 | 1 |
| 660 | `player_damage_hazard` | `fn_801867B0` | 32/692 | 1 |
| 1031 | `collision_octree_ray_collision` | `fn_80120284` | 72/1103 | 1 |
| 1101 | `player_interact_switch` | `fn_80184CA8` | 10/1111 | 1 |
| 3595 | `fn_8018f87c` | `fn_8018F87C` | 58/3653 | 1 |

## Several failing functions

`collision_subspace` (2/2), `x_string_assign` (3/3), `collision_part_ctor` (4/4), `engine_actor_list_clear_bridge` (4/10), `engine_safe_ptr_bridge` (4/4), `smem` (7/7), `cylinder_collision_part` (7/8), `fullscreen_effects` (8/8), `x_string_ctors` (8/8), `engine_states` (10/11), `platform_gc_dvd_subsystem_suite` (11/20), `platform_dvd_memory_bridge` (15/15), `snapshot_effect` (16/18), `x_strings` (16/22), `level_fragments_suite` (17/32), `collision_cylinder_damage_bridge` (22/22), `enemies_cshadowminion` (23/33), `enemies_csnuffle` (23/23), `enemies_ctiktok` (23/23), `enemies_cwhisper_snicker` (27/27), `enemies_cghost` (28/28), `particle_effects_simulation` (28/29), `enemies_cyabuguarddog` (29/29), `post_processing_effects` (33/42), `enemies_path_navigation` (36/36), `engine_actors_animations` (39/40), `enemies_cyabuguard` (40/40), `enemies_cgoobeast` (42/44), `enemies_wallclimber_dialog_countdown` (42/42), `hud_ui_overlay_suite` (43/43), `enemies_brutes_hobbletrod_hulk` (44/45), `resource_pak_manager` (46/46), `enemies_mascot_player_climb` (49/50), `camera_behavior_follow` (50/51), `lightning_navlink_quaternion` (51/52), `enemies_minigame_ai_camera` (55/64), `water_mesh_simulation` (59/59), `engine_bucket_allocator_bridge` (59/60), `enemies_csliph_ctiktok_combat` (60/85), `enemies_world_creatures_predators` (67/82), `enemies_crex_apex` (71/80), `enemies_ccreature_core` (72/84), `enemies_respawner_tracker_proxy` (72/73), `spatial_partition_trees` (73/73), `enemies_csliph` (77/92), `enemies_cflymbee` (86/89), `enemies_cghost_cyabuguard_combat` (88/96), `collision_spatial_traversal_suite` (102/106), `platform_audio_hardware_driver_suite` (105/112), `stl_containers_debug_tail` (110/115), `enemies_subterranean_stalkers` (120/125), `bosses_yabu_final_encounter` (153/184), `engine_level_runtime_tail` (154/158), `engine_camera_mesh_transform_suite` (198/198), `scene_level_management_suite` (220/227), `enemies_world_combat_tail` (220/240), `actor_skeletal_anim_tail_suite` (264/286), `collision_channels_actor_physics_suite` (264/267), `engine_audio_render_context_suite` (272/294), `actor_spatial_grid_morph_suite` (273/286), `engine_quaternion_spline_trees` (289/298), `platform_game_main_loop_suite` (338/359), `actor_hierarchy_behavior_suite` (341/355), `audio_driver_spu_hal_suite` (345/361), `fog_debug_fonts_spatial_trees_suite` (347/350), `platform_gx_pipeline_hal_suite` (358/359), `scene_materials_navigation_suite` (445/467), `scene_particles_link_events_suite` (462/467)

## Symbol-count failures

`platform_boot_hardware_init_suite` (symbol count target=122 compiled=118), `platform_gc_video_vram_suite` (symbol count target=31 compiled=32), `text_console` (symbol count target=4 compiled=5), `player_glide_turning` (symbol count target=1 compiled=2), `player_glide_movement` (symbol count target=1 compiled=2), `scene_effects_swoosh_runtime_suite` (symbol count target=287 compiled=301), `resource_manager_entries` (symbol count target=53 compiled=54), `nav_data_traversal` (symbol count target=56 compiled=57)

## Class-lever probes this session (stock)

* `fn_8015ce34` (same shape as `fn_8015cf2c` and `fn_8015d024`, 21/32 each): retail allocates `a`→`f0`, `b`→`f13` and interleaves `stfs a; mr r3; stfs b; fmr f1; stw vtable; fmr f2`. 12 compiled variants stay at 20–21/32 (two more hit `wibo` hangs): store order, vtable-first, chained assignment, field reloads as arguments, array stores, inline setter, and callee return type `int`/`void*`/`float`. One fix would promote all three.
* The six pending-pool units are in `blocked-registry-audit-2026-12-08.md`.

## Tooling

`tools/search/probe_shapes.py` now compiles with stock `ngccc.exe` through `tools/wibo`. It uses the same invocation and `SN_NGC_PATH` as the ninja rule, and writes `<unit>.o` per candidate so `sym_fixups.json` applies. It previously used the native `3.9.3-v1.79-off` front end. Checked: `fn_801a9e70` now scores 35/35 (native: size 132/140); `correctworldandheartcounters` 121/123 and `fn_801b49c8` 56/58 match the build.

Known issue: stock `ngccc.exe` under `wibo` occasionally hangs. This session saw 3 hangs in about 430 compiles; a timeout and retry handles them.

