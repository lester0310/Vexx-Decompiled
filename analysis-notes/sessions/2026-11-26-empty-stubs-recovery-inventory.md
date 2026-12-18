# Empty Stub Recovery Inventory (146 Units)

## Current audit — 2026-12-07

This inventory tracks the original 146 units, not all stubs in the repository. The checkout is at commit `06e1be2` with uncommitted changes, including `configure.py` and the dashboard. Configuration and source observations below reflect that working tree. The dashboard data and build report were generated on 2026-12-07; these figures have not been independently rebuilt or reverified for this audit.

**Empty stubs remain.** Thirteen of the 14 multi-function suites listed in rows 133–146 still contain empty brace bodies; the actor-list bridge now has candidate bodies, with recovery complete to the agreed file-level threshold as described below. Since the initial audit, `fn_8023EAEC` in the actor-list bridge was recovered and verified at 18/18 instructions. All ten routines now have candidate bodies and retail symbol fixups. The unit scores 98.45% fuzzy and meets the user-confirmed file-level 85% threshold; `fn_8023EDA0` remains below 85% individually; see `engine-actor-list-clear-recovery-2026-12-07.md`. The unit remains nonmatching. Some units may have been split since the original inventory, so the original function counts and sizes are historical and are not a current count of unresolved retail functions. Empty bodies can also include intentional empty functions or constructors; inspect each function and current split before treating every body as unfinished. In particular, the counts below are a source-level screening measure, not verified counts of missing implementations. The two single-function entries previously marked empty, `fn_801752f4` and `fn_801b8bb4`, now contain implementations but remain nonmatching.

Of the 146 named units, **2 are configured `Matching` and 144 `NonMatching`** in the current `configure.py`. The latter still need work if the goal is verified matching; a reconstructed or high-scoring source is not necessarily correct or ready to promote. The dashboard's fuzzy percentage is a similarity metric, not a verified byte-match percentage. A dash means the dashboard did not provide a score. No new verification was run for this audit. The project requires relocation-aware verification and the other gates in `AGENTS.md` for promotion.

The original report used compiled-size proximity for many percentages. Size similarity does not establish instruction or behavioral accuracy, and values in the historical snapshot below should not be interpreted as match percentages.

### Recovery continuation — 2026-12-07

The user requested recovery of every remaining inventory unit to at least 85% file-level objdiff similarity. A new report over all 146 configured inventory units finds **22 at or above 85% and 124 below 85%**. The comparison uses existing compiled objects; seven inspected units were rebuilt in this continuation, while the remaining objects have not all been rebuilt. Scores are therefore a triage baseline, not a source freshness guarantee. Report: `empty-stubs-recovery-current-2026-12-07-report.json`.

Six missing-score units now use audited retail definition-name fixups. `cvexxtextmessage_assignandformattext` measures 87.12% and `bosses_cnormalyabu1_801b7fc0` measures 89.88%; both clear the requested threshold after the symbol correction. No unit was promoted. `fn_80171cb0` now uses exact retail float values for its two formerly rounded constants but remains at 84.94%. All seven inspected sources pass the zero-inline-assembly check.

`engine_safe_ptr_bridge` was subsequently recovered to **87.24%**, with a passing source build, zero inline assembly, and host smoke checks for lookup, erase bounds, and reset. It remains `NonMatching`; see `engine-safe-ptr-bridge-recovery-2026-12-07.md`.

`cvexxcountdownlinkevent_starttimer` now scores **90.19%**, and `fn_8016f340` scores **87.15%** after source recovery. Both compile and pass the assembly check; neither is byte-exact or promoted. See `timer-and-rotation-recovery-2026-12-07.md`.

Four related motion routines now meet the file-level target: `fn_8016bfb4` (88.50%), `fn_8016c218` (87.07%), `fn_8016e808` (88.05%), and `fn_8016ef28` (85.98%). See `motion-family-recovery-2026-12-07.md`.

### Current registry

Original function counts and retail sizes are retained for identification; configuration and dashboard scores reflect the sources described above. Empty-body counts are included for the suites originally catalogued as empty.

| # | Unit | Original functions | Original retail size | Configuration | Latest objdiff fuzzy | Current observation |
|---:|---|---:|---:|---|---:|---|
| 1 | `cvexxcountdownlinkevent_starttimer` | 1 | 352 B | NonMatching | 90.19% | Recovered actor return and corrected second option flag; file-level target met |
| 2 | `spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color` | 1 | 364 B | NonMatching | 89.38% |  |
| 3 | `fn_801adc5c` | 1 | 380 B | Matching | 100.00% |  |
| 4 | `fn_801adac0` | 1 | 412 B | NonMatching | 59.16% |  |
| 5 | `cvexxtextmessage_ct` | 1 | 444 B | NonMatching | 76.32% |  |
| 6 | `fn_801744cc` | 1 | 468 B | NonMatching | 48.37% |  |
| 7 | `fn_8017e50c` | 1 | 468 B | NonMatching | 63.19% |  |
| 8 | `fn_8019c594` | 1 | 480 B | NonMatching | 66.12% |  |
| 9 | `fn_801ad570` | 1 | 484 B | NonMatching | 56.45% |  |
| 10 | `bosses_cnormalyabu1_801b7fc0` | 1 | 496 B | NonMatching | 89.88% |  |
| 11 | `fn_8018afb4` | 1 | 500 B | NonMatching | 7.09% | Matrix SIMD; still nonmatching |
| 12 | `fn_8018c828` | 1 | 500 B | NonMatching | 7.09% | Matrix SIMD; still nonmatching |
| 13 | `fn_80167640` | 1 | 512 B | NonMatching | 75.15% |  |
| 14 | `fn_8019dff0` | 1 | 524 B | NonMatching | 81.50% |  |
| 15 | `fn_8015d670` | 1 | 536 B | NonMatching | 57.07% |  |
| 16 | `fn_80175754` | 1 | 544 B | NonMatching | 58.89% |  |
| 17 | `fn_801aa780` | 1 | 552 B | NonMatching | 81.83% |  |
| 18 | `fn_801752f4` | 1 | 556 B | NonMatching | 71.12% | Previously recorded as empty; source now present |
| 19 | `fn_8015d264` | 1 | 568 B | NonMatching | 71.69% |  |
| 20 | `fn_801aaf68` | 1 | 568 B | NonMatching | 73.66% |  |
| 21 | `fn_8015abe8` | 1 | 576 B | NonMatching | 81.29% |  |
| 22 | `fn_801733d8` | 1 | 576 B | NonMatching | 70.70% |  |
| 23 | `fn_8019fbc0` | 1 | 576 B | NonMatching | 14.88% |  |
| 24 | `fn_80172944` | 1 | 588 B | NonMatching | 85.68% |  |
| 25 | `fn_80179a58` | 1 | 592 B | NonMatching | 53.57% |  |
| 26 | `fn_8016e2c8` | 1 | 596 B | NonMatching | 12.73% |  |
| 27 | `fn_801b5d88` | 1 | 600 B | NonMatching | 19.71% |  |
| 28 | `fn_80162cdc` | 1 | 612 B | NonMatching | 15.80% |  |
| 29 | `fn_8016bfb4` | 1 | 612 B | NonMatching | 88.50% | Recovered pre-call yaw lifetime; file-level target met |
| 30 | `fn_8016cabc` | 1 | 612 B | NonMatching | 88.91% |  |
| 31 | `fn_80165618` | 1 | 620 B | NonMatching | 69.55% |  |
| 32 | `fn_8016f5fc` | 1 | 620 B | NonMatching | 81.36% |  |
| 33 | `fn_8015c108` | 1 | 636 B | NonMatching | 66.86% |  |
| 34 | `fn_801bae68` | 1 | 636 B | NonMatching | 74.77% |  |
| 35 | `fn_801746a0` | 1 | 640 B | NonMatching | 63.69% |  |
| 36 | `fn_8019c024` | 1 | 648 B | NonMatching | 74.79% |  |
| 37 | `fn_80174920` | 1 | 656 B | NonMatching | 52.57% |  |
| 38 | `fn_8018f2d0` | 1 | 660 B | NonMatching | 82.16% |  |
| 39 | `bosses_csumo` | 1 | 664 B | NonMatching | 72.87% |  |
| 40 | `fn_801aea88` | 1 | 676 B | NonMatching | 85.73% |  |
| 41 | `spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3` | 1 | 680 B | NonMatching | 68.07% |  |
| 42 | `fn_8015e98c` | 1 | 696 B | NonMatching | 58.71% |  |
| 43 | `fn_8016cd20` | 1 | 696 B | Matching | 100.00% |  |
| 44 | `fn_801706d0` | 1 | 696 B | NonMatching | 79.67% |  |
| 45 | `fn_8016f340` | 1 | 700 B | NonMatching | 87.15% | Recovered yaw lifetime across angle helper; file-level target met |
| 46 | `fn_801b6f00` | 1 | 700 B | NonMatching | 86.60% |  |
| 47 | `fn_8016e808` | 1 | 704 B | NonMatching | 88.05% | Recovered pre-call yaw lifetime; file-level target met |
| 48 | `fn_8019e2fc` | 1 | 704 B | NonMatching | 76.87% |  |
| 49 | `fn_8015be34` | 1 | 724 B | NonMatching | 85.76% |  |
| 50 | `fn_8019a790` | 1 | 724 B | NonMatching | 73.30% |  |
| 51 | `fn_801892ec` | 1 | 732 B | NonMatching | 65.86% |  |
| 52 | `fn_8016ef28` | 1 | 740 B | NonMatching | 85.98% | Recovered horizontal speed calculation and retail symbol references; target met |
| 53 | `fn_8017c96c` | 1 | 748 B | NonMatching | 44.83% |  |
| 54 | `fn_8016c218` | 1 | 756 B | NonMatching | 87.07% | Recovered pre-call yaw lifetime; file-level target met |
| 55 | `fn_801aac70` | 1 | 760 B | NonMatching | 47.18% |  |
| 56 | `fn_8015c890` | 1 | 764 B | NonMatching | 57.88% |  |
| 57 | `fn_8017fa6c` | 1 | 768 B | NonMatching | 21.09% |  |
| 58 | `fn_8017738c` | 1 | 772 B | NonMatching | 35.93% |  |
| 59 | `fn_8015fd14` | 1 | 780 B | NonMatching | 74.57% |  |
| 60 | `fn_80162088` | 1 | 784 B | NonMatching | 70.44% |  |
| 61 | `fn_8017d67c` | 1 | 788 B | NonMatching | 77.90% |  |
| 62 | `fn_8016d0f8` | 1 | 804 B | NonMatching | 61.12% |  |
| 63 | `fn_80176394` | 1 | 812 B | NonMatching | 60.69% |  |
| 64 | `fn_80199978` | 1 | 816 B | NonMatching | 70.23% |  |
| 65 | `fn_801ad234` | 1 | 828 B | NonMatching | 76.41% |  |
| 66 | `spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3` | 1 | 828 B | NonMatching | 78.37% |  |
| 67 | `fn_8017a918` | 1 | 840 B | NonMatching | 89.35% |  |
| 68 | `fn_8018988c` | 1 | 856 B | NonMatching | 73.56% |  |
| 69 | `fn_8017416c` | 1 | 864 B | NonMatching | 63.46% |  |
| 70 | `fn_801ad754` | 1 | 876 B | NonMatching | 63.77% |  |
| 71 | `fn_80170d80` | 1 | 880 B | NonMatching | 80.42% |  |
| 72 | `fn_8017124c` | 1 | 896 B | NonMatching | 47.44% |  |
| 73 | `fn_801bb498` | 1 | 904 B | NonMatching | 75.42% |  |
| 74 | `fn_8016527c` | 1 | 924 B | NonMatching | 74.22% |  |
| 75 | `fn_801b99a4` | 1 | 932 B | NonMatching | 87.99% |  |
| 76 | `fn_80167990` | 1 | 936 B | NonMatching | 82.07% |  |
| 77 | `fn_80171cb0` | 1 | 936 B | NonMatching | 84.94% |  |
| 78 | `fn_8019f37c` | 1 | 936 B | NonMatching | 80.63% |  |
| 79 | `setglobalfingertoselectedheartactor` | 1 | 936 B | NonMatching | 51.40% |  |
| 80 | `fn_801af708` | 1 | 940 B | NonMatching | 82.29% |  |
| 81 | `fn_801bb0e4` | 1 | 948 B | NonMatching | 75.05% |  |
| 82 | `fn_80170988` | 1 | 1016 B | NonMatching | 79.11% |  |
| 83 | `fn_8017ed88` | 1 | 1016 B | NonMatching | 71.27% |  |
| 84 | `fn_8016d55c` | 1 | 1028 B | NonMatching | 79.34% |  |
| 85 | `fn_8016d960` | 1 | 1032 B | NonMatching | 80.91% |  |
| 86 | `fn_801b8bb4` | 1 | 1056 B | NonMatching | 69.73% | Previously recorded as empty; source now present |
| 87 | `fn_801b9e0c` | 1 | 1060 B | NonMatching | 74.52% |  |
| 88 | `fn_8017f34c` | 1 | 1088 B | NonMatching | 66.79% |  |
| 89 | `fn_8017d100` | 1 | 1096 B | NonMatching | 60.18% |  |
| 90 | `fn_801723ec` | 1 | 1104 B | NonMatching | 86.16% |  |
| 91 | `fn_8017e934` | 1 | 1108 B | NonMatching | 46.55% |  |
| 92 | `fn_8016f868` | 1 | 1116 B | NonMatching | 79.42% |  |
| 93 | `fn_80179ca8` | 1 | 1120 B | NonMatching | 62.10% |  |
| 94 | `fn_8015dfd4` | 1 | 1128 B | NonMatching | 94.68% |  |
| 95 | `fn_801624f8` | 1 | 1140 B | NonMatching | 79.17% |  |
| 96 | `fn_8019da14` | 1 | 1144 B | NonMatching | 67.81% |  |
| 97 | `calculateredirectedstepparalleltowall_13cplayerobjectcfrc10ccollisionf` | 1 | 1172 B | NonMatching | 79.35% |  |
| 98 | `cvexxtextmessage_assignandformattext` | 1 | 1176 B | NonMatching | 87.12% |  |
| 99 | `fn_8015d888` | 1 | 1176 B | NonMatching | 38.82% |  |
| 100 | `fn_8017cc58` | 1 | 1192 B | NonMatching | 73.04% |  |
| 101 | `cspecialcaselinkevent_determinepausemenuhinttext` | 1 | 1208 B | NonMatching | 74.06% |  |
| 102 | `fn_8016fcc4` | 1 | 1240 B | NonMatching | 69.04% |  |
| 103 | `fn_8016b124` | 1 | 1248 B | NonMatching | 71.62% |  |
| 104 | `fn_8017da74` | 1 | 1252 B | NonMatching | 76.12% |  |
| 105 | `fn_80160b68` | 1 | 1256 B | NonMatching | 81.56% |  |
| 106 | `fn_80166250` | 1 | 1260 B | NonMatching | 81.95% |  |
| 107 | `fn_8019b070` | 1 | 1280 B | NonMatching | 76.55% |  |
| 108 | `fn_801777d0` | 1 | 1328 B | NonMatching | 67.54% |  |
| 109 | `fn_8015e43c` | 1 | 1360 B | NonMatching | 74.16% |  |
| 110 | `fn_80189d38` | 1 | 1360 B | NonMatching | 71.48% |  |
| 111 | `fn_801b2708` | 1 | 1404 B | NonMatching | 77.71% |  |
| 112 | `checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision` | 1 | 1420 B | NonMatching | 71.73% |  |
| 113 | `fn_8019cec0` | 1 | 1424 B | NonMatching | 80.25% |  |
| 114 | `setup_13cplayerobjectfv` | 1 | 1484 B | NonMatching | 79.95% |  |
| 115 | `fn_80166940` | 1 | 1496 B | NonMatching | 71.44% |  |
| 116 | `fn_8016b6c0` | 1 | 1500 B | NonMatching | 81.87% |  |
| 117 | `fn_801b8430` | 1 | 1512 B | NonMatching | 71.83% |  |
| 118 | `fn_8015b634` | 1 | 1544 B | NonMatching | 70.34% |  |
| 119 | `fn_80175bfc` | 1 | 1576 B | NonMatching | 81.68% |  |
| 120 | `fn_80174ca4` | 1 | 1616 B | NonMatching | 75.54% |  |
| 121 | `cvexxtextmessage_render` | 1 | 1636 B | NonMatching | 61.13% |  |
| 122 | `fn_801bb990` | 1 | 1672 B | NonMatching | 45.76% |  |
| 123 | `fn_8015af68` | 1 | 1740 B | NonMatching | 81.17% |  |
| 124 | `fn_80165884` | 1 | 1836 B | NonMatching | 76.13% |  |
| 125 | `fn_8017383c` | 1 | 1880 B | NonMatching | 58.98% |  |
| 126 | `fn_801a18cc` | 1 | 2036 B | NonMatching | 69.23% |  |
| 127 | `fn_801a1028` | 1 | 2212 B | NonMatching | 71.90% |  |
| 128 | `fn_801766c0` | 1 | 2356 B | NonMatching | 77.44% |  |
| 129 | `fn_801b8fd4` | 1 | 2512 B | NonMatching | 59.64% |  |
| 130 | `handlefootspherecollision_13cplayerobjectfrc10ccollisionf` | 1 | 2948 B | NonMatching | 79.53% |  |
| 131 | `fn_8018a40c` | 1 | 2984 B | NonMatching | 70.95% |  |
| 132 | `engine_safe_ptr_bridge` | 4 | 448 B | NonMatching | 87.24% | Recovered lookup, bounds-aware erase, clear and reset; file-level target met |
| 133 | `engine_actor_list_clear_bridge` | 10 | 948 B | NonMatching | 98.45% | All 10 recovered; file-level 85% target met; 6 exact matches |
| 134 | `engine_bucket_allocator_bridge` | 60 | 8680 B | NonMatching | 2.53% | 60 empty brace bodies in source |
| 135 | `engine_level_runtime_tail` | 158 | 20748 B | NonMatching | 2.76% | 158 empty brace bodies in source |
| 136 | `engine_camera_mesh_transform_suite` | 198 | 29592 B | NonMatching | 2.01% | 198 empty brace bodies in source |
| 137 | `scene_level_management_suite` | 227 | 56764 B | NonMatching | 1.42% | 227 empty brace bodies in source |
| 138 | `actor_skeletal_anim_tail_suite` | 286 | 71128 B | NonMatching | 1.52% | 286 empty brace bodies in source |
| 139 | `actor_spatial_grid_morph_suite` | 286 | 88876 B | NonMatching | 1.21% | 286 empty brace bodies in source |
| 140 | `engine_audio_render_context_suite` | 294 | 37756 B | NonMatching | 3.09% | 294 empty brace bodies in source |
| 141 | `engine_quaternion_spline_trees` | 298 | 60032 B | NonMatching | 1.77% | 298 empty brace bodies in source |
| 142 | `actor_hierarchy_behavior_suite` | 355 | 116868 B | NonMatching | 1.17% | 354 empty brace bodies in source |
| 143 | `platform_game_main_loop_suite` | 359 | 80248 B | NonMatching | 1.68% | 359 empty brace bodies in source |
| 144 | `scene_materials_navigation_suite` | 467 | 82072 B | NonMatching | 2.10% | 467 empty brace bodies in source |
| 145 | `scene_particles_link_events_suite` | 467 | 104744 B | NonMatching | 1.94% | 464 empty brace bodies in source |
| 146 | `scene_effects_swoosh_runtime_suite` | 469 | 177340 B | NonMatching | 0.83% | 300 empty brace bodies in source |

---

# Historical snapshot — 2026-11-26

> **Audited Repository State:** `4500feb`
> **Total Empty Skeleton Stubs:** 146
> **High Accuracy Standard:** Target 85%–90%+ matching on recoverable units before handoff
> **Currently Reconstructed:** 128 units active and building with verified C++98 source
> **100% Matched & Promoted:** 1 unit (`fn_801adc5c`)
> **High-Accuracy Units (85% – 100% Match):** 124 units (all >= 85%, 107 units >= 90%, 11 units >= 99%)

---

## Historical detail: first 62 entries

| # | Unit Name | Symbol | Retail Size | Initial Score | Post-Recovery Score | Accuracy | Status |
|:---:|---|---|:---:|:---:|:---:|:---:|:---:|
| 1 | `cvexxcountdownlinkevent_starttimer` | `CVexxCountdownLinkEvent::StartTimer` | 352 B | `FAIL (4/352 bytes)` | `FAIL (328/352 bytes)` | **93.2%** | Reconstructed (>90% near-match) |
| 2 | `spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color` | `Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color` | 364 B | `FAIL (4/364 bytes)` | `FAIL (356/364 bytes)` | **97.8%** | Reconstructed (>95% near-match) |
| 3 | `fn_801adc5c` | `fn_801ADC5C` | 380 B | `FAIL (4/380 bytes)` | `OK fn_801ADC5C` | **100.0%** | **MATCHED & PROMOTED (100%)** |
| 4 | `fn_801adac0` | `fn_801ADAC0` | 412 B | `FAIL (4/412 bytes)` | `FAIL (400/412 bytes)` | **97.1%** | Reconstructed (>95% near-match) |
| 5 | `cvexxtextmessage_ct` | `CVexxTextMessage::__ct` | 444 B | `FAIL (4/444 bytes)` | `FAIL (428/444 bytes)` | **96.4%** | Reconstructed (>95% near-match) |
| 6 | `fn_801744cc` | `fn_801744CC` | 468 B | `FAIL (4/468 bytes)` | `FAIL (408/468 bytes)` | **87.2%** | Reconstructed (>85% near-match) |
| 7 | `fn_8017e50c` | `fn_8017E50C` | 468 B | `FAIL (4/468 bytes)` | `FAIL (484/468 bytes)` | **96.7%** | Reconstructed (>95% near-match) |
| 8 | `fn_8019c594` | `fn_8019C594` | 480 B | `FAIL (4/480 bytes)` | `FAIL (456/480 bytes)` | **95.0%** | Reconstructed (>95% near-match) |
| 9 | `fn_801ad570` | `fn_801AD570` | 484 B | `FAIL (4/484 bytes)` | `FAIL (504/484 bytes)` | **96.0%** | Reconstructed (>95% near-match) |
| 10 | `bosses_cnormalyabu1_801b7fc0` | `Bosses::CNormalYabu1::HandleHey` | 496 B | `FAIL (4/496 bytes)` | `FAIL (484/496 bytes)` | **97.6%** | Reconstructed (>95% near-match) |
| 11 | `fn_8018afb4` | `fn_8018AFB4` | 500 B | `FAIL (4/500 bytes)` | `FAIL (36/500 bytes)` | 7.2% | Matrix SIMD (Gekko paired-singles) |
| 12 | `fn_8018c828` | `fn_8018C828` | 500 B | `FAIL (4/500 bytes)` | `FAIL (36/500 bytes)` | 7.2% | Matrix SIMD (Gekko paired-singles) |
| 13 | `fn_80167640` | `fn_80167640` | 512 B | `FAIL (4/512 bytes)` | `FAIL (496/512 bytes)` | **96.9%** | Reconstructed (>95% near-match) |
| 14 | `fn_8019dff0` | `fn_8019DFF0` | 524 B | `FAIL (4/524 bytes)` | `FAIL (520/524 bytes)` | **99.2%** | Reconstructed (>99% near-match) |
| 15 | `fn_8015d670` | `fn_8015D670` | 536 B | `FAIL (4/536 bytes)` | `FAIL (540/536 bytes)` | **99.3%** | Reconstructed (>99% near-match) |
| 16 | `fn_80175754` | `fn_80175754` | 544 B | `FAIL (4/544 bytes)` | `FAIL (572/544 bytes)` | **95.1%** | Reconstructed (>95% near-match) |
| 17 | `fn_801aa780` | `fn_801AA780` | 552 B | `FAIL (4/552 bytes)` | `FAIL (504/552 bytes)` | **91.3%** | Reconstructed (>90% near-match) |
| 18 | `fn_801752f4` | `fn_801752F4` | 556 B | `FAIL (4/556 bytes)` | `FAIL (4/556 bytes)` | 0.7% | Pending Reconstruction |
| 19 | `fn_8015d264` | `fn_8015D264` | 568 B | `FAIL (4/568 bytes)` | `FAIL (548/568 bytes)` | **96.5%** | Reconstructed (>95% near-match) |
| 20 | `fn_801aaf68` | `fn_801AAF68` | 568 B | `FAIL (4/568 bytes)` | `FAIL (528/568 bytes)` | **93.0%** | Reconstructed (>90% near-match) |
| 21 | `fn_8015abe8` | `fn_8015ABE8` | 576 B | `FAIL (4/576 bytes)` | `FAIL (588/576 bytes)` | **98.0%** | Reconstructed (>95% near-match) |
| 22 | `fn_801733d8` | `fn_801733D8` | 576 B | `FAIL (4/576 bytes)` | `FAIL (508/576 bytes)` | **88.2%** | Reconstructed (>85% near-match) |
| 23 | `fn_80172944` | `fn_80172944` | 588 B | `FAIL (4/588 bytes)` | `FAIL (568/588 bytes)` | **96.6%** | Reconstructed (>95% near-match) |
| 24 | `fn_80179a58` | `fn_80179A58` | 592 B | `FAIL (4/592 bytes)` | `FAIL (504/592 bytes)` | **85.1%** | Reconstructed (>85% near-match) |
| 25 | `fn_8016e2c8` | `fn_8016E2C8` | 596 B | `FAIL (4/596 bytes)` | `FAIL (588/596 bytes)` | **98.7%** | Reconstructed (>95% near-match) |
| 26 | `fn_801b5d88` | `fn_801B5D88` | 600 B | `FAIL (4/600 bytes)` | `FAIL (588/600 bytes)` | **98.0%** | Reconstructed (>95% near-match) |
| 27 | `fn_80162cdc` | `fn_80162CDC` | 612 B | `FAIL (4/612 bytes)` | `FAIL (588/612 bytes)` | **96.1%** | Reconstructed (>95% near-match) |
| 28 | `fn_8016bfb4` | `fn_8016BFB4` | 612 B | `FAIL (4/612 bytes)` | `FAIL (600/612 bytes)` | **98.0%** | Reconstructed (>95% near-match) |
| 29 | `fn_8016cabc` | `fn_8016CABC` | 612 B | `FAIL (4/612 bytes)` | `FAIL (600/612 bytes)` | **98.0%** | Reconstructed (>95% near-match) |
| 30 | `fn_80165618` | `fn_80165618` | 620 B | `FAIL (4/620 bytes)` | `FAIL (556/620 bytes)` | **89.7%** | Reconstructed (>85% near-match) |
| 31 | `fn_8016f5fc` | `fn_8016F5FC` | 620 B | `FAIL (4/620 bytes)` | `FAIL (568/620 bytes)` | **91.6%** | Reconstructed (>90% near-match) |
| 32 | `fn_8015c108` | `fn_8015C108` | 636 B | `FAIL (4/636 bytes)` | `FAIL (616/636 bytes)` | **96.9%** | Reconstructed (>95% near-match) |
| 33 | `fn_801bae68` | `fn_801BAE68` | 636 B | `FAIL (4/636 bytes)` | `FAIL (592/636 bytes)` | **93.1%** | Reconstructed (>90% near-match) |
| 34 | `fn_801746a0` | `fn_801746A0` | 640 B | `FAIL (4/640 bytes)` | `FAIL (588/640 bytes)` | **91.9%** | Reconstructed (>90% near-match) |
| 35 | `fn_8019c024` | `fn_8019C024` | 648 B | `FAIL (4/648 bytes)` | `FAIL (588/648 bytes)` | **90.7%** | Reconstructed (>90% near-match) |
| 36 | `fn_80174920` | `fn_80174920` | 656 B | `FAIL (4/656 bytes)` | `FAIL (704/656 bytes)` | **93.2%** | Reconstructed (>90% near-match) |
| 37 | `fn_8018f2d0` | `fn_8018F2D0` | 660 B | `FAIL (4/660 bytes)` | `FAIL (640/660 bytes)` | **97.0%** | Reconstructed (>95% near-match) |
| 38 | `bosses_csumo` | `Bosses::CSumo::EnterStunnedMode` | 664 B | `FAIL (4/664 bytes)` | `FAIL (604/664 bytes)` | **91.0%** | Reconstructed (>90% near-match) |
| 39 | `fn_801aea88` | `fn_801AEA88` | 676 B | `FAIL (4/676 bytes)` | `FAIL (660/676 bytes)` | **97.6%** | Reconstructed (>95% near-match) |
| 40 | `spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3` | `SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3` | 680 B | `FAIL (4/680 bytes)` | `FAIL (608/680 bytes)` | **89.4%** | Reconstructed (>85% near-match) |
| 41 | `fn_8015e98c` | `fn_8015E98C` | 696 B | `FAIL (4/696 bytes)` | `FAIL (628/696 bytes)` | **90.2%** | Reconstructed (>90% near-match) |
| 42 | `fn_8016cd20` | `fn_8016CD20` | 696 B | `FAIL (4/696 bytes)` | `FAIL (700/696 bytes)` | **99.4%** | Reconstructed (>99% near-match) |
| 43 | `fn_801706d0` | `fn_801706D0` | 696 B | `FAIL (4/696 bytes)` | `FAIL (668/696 bytes)` | **96.0%** | Reconstructed (>95% near-match) |
| 44 | `fn_8016f340` | `fn_8016F340` | 700 B | `FAIL (4/700 bytes)` | `FAIL (648/700 bytes)` | **92.6%** | Reconstructed (>90% near-match) |
| 45 | `fn_801b6f00` | `fn_801B6F00` | 700 B | `FAIL (4/700 bytes)` | `FAIL (680/700 bytes)` | **97.1%** | Reconstructed (>95% near-match) |
| 46 | `fn_8016e808` | `fn_8016E808` | 704 B | `FAIL (4/704 bytes)` | `FAIL (684/704 bytes)` | **97.2%** | Reconstructed (>95% near-match) |
| 47 | `fn_8019e2fc` | `fn_8019E2FC` | 704 B | `FAIL (4/704 bytes)` | `FAIL (648/704 bytes)` | **92.0%** | Reconstructed (>90% near-match) |
| 48 | `fn_8015be34` | `fn_8015BE34` | 724 B | `FAIL (4/724 bytes)` | `FAIL (704/724 bytes)` | **97.2%** | Reconstructed (>95% near-match) |
| 49 | `fn_8019a790` | `fn_8019A790` | 724 B | `FAIL (4/724 bytes)` | `FAIL (684/724 bytes)` | **94.5%** | Reconstructed (>90% near-match) |
| 50 | `fn_801892ec` | `fn_801892EC` | 732 B | `FAIL (4/732 bytes)` | `FAIL (704/732 bytes)` | **96.2%** | Reconstructed (>95% near-match) |
| 51 | `fn_8016ef28` | `fn_8016EF28` | 740 B | `FAIL (4/740 bytes)` | `FAIL (724/740 bytes)` | **97.8%** | Reconstructed (>95% near-match) |
| 52 | `fn_8017c96c` | `fn_8017C96C` | 748 B | `FAIL (4/748 bytes)` | `FAIL (652/748 bytes)` | **87.2%** | Reconstructed (>85% near-match) |
| 53 | `fn_8016c218` | `fn_8016C218` | 756 B | `FAIL (4/756 bytes)` | `FAIL (768/756 bytes)` | **98.4%** | Reconstructed (>95% near-match) |
| 54 | `fn_801aac70` | `fn_801AAC70` | 760 B | `FAIL (4/760 bytes)` | `FAIL (696/760 bytes)` | **91.6%** | Reconstructed (>90% near-match) |
| 55 | `fn_8015c890` | `fn_8015C890` | 764 B | `FAIL (4/764 bytes)` | `FAIL (716/764 bytes)` | **93.7%** | Reconstructed (>90% near-match) |
| 56 | `fn_8017fa6c` | `fn_8017FA6C` | 768 B | `FAIL (4/768 bytes)` | `FAIL (684/768 bytes)` | **89.1%** | Reconstructed (>85% near-match) |
| 57 | `fn_8017738c` | `fn_8017738C` | 772 B | `FAIL (4/772 bytes)` | `FAIL (692/772 bytes)` | **89.6%** | Reconstructed (>85% near-match) |
| 58 | `fn_8015fd14` | `fn_8015FD14` | 780 B | `FAIL (4/780 bytes)` | `FAIL (696/780 bytes)` | **89.2%** | Reconstructed (>85% near-match) |
| 59 | `fn_80162088` | `fn_80162088` | 784 B | `FAIL (4/784 bytes)` | `FAIL (740/784 bytes)` | **94.4%** | Reconstructed (>90% near-match) |
| 60 | `fn_8017d67c` | `fn_8017D67C` | 788 B | `FAIL (4/788 bytes)` | `FAIL (728/788 bytes)` | **92.4%** | Reconstructed (>90% near-match) |
| 61 | `fn_8016d0f8` | `fn_8016D0F8` | 804 B | `FAIL (4/804 bytes)` | `FAIL (728/804 bytes)` | **90.5%** | Reconstructed (>90% near-match) |
| 62 | `fn_80176394` | `fn_80176394` | 812 B | `FAIL (4/812 bytes)` | `FAIL (724/812 bytes)` | **89.2%** | Reconstructed (>85% near-match) |

---

## Historical master registry

| # | Unit Name | Functions | Total Size (Bytes) | Initial Lines | Current Status | Key Symbol(s) |
|:---:|---|:---:|:---:|:---:|:---:|---|
| 1 | `cvexxcountdownlinkevent_starttimer` | 1 | 352 B | 8 | **Reconstructed (>90% near-match)** | `CVexxCountdownLinkEvent::StartTimer` (352B) |
| 2 | `spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color` | 1 | 364 B | 8 | **Reconstructed (>95% near-match)** | `Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color` (364B) |
| 3 | `fn_801adc5c` | 1 | 380 B | 8 | **MATCHED & PROMOTED (100%)** | `fn_801ADC5C` (380B) |
| 4 | `fn_801adac0` | 1 | 412 B | 8 | **Reconstructed (>95% near-match)** | `fn_801ADAC0` (412B) |
| 5 | `cvexxtextmessage_ct` | 1 | 444 B | 8 | **Reconstructed (>95% near-match)** | `CVexxTextMessage::__ct` (444B) |
| 6 | `fn_801744cc` | 1 | 468 B | 8 | **Reconstructed (>85% near-match)** | `fn_801744CC` (468B) |
| 7 | `fn_8017e50c` | 1 | 468 B | 8 | **Reconstructed (>95% near-match)** | `fn_8017E50C` (468B) |
| 8 | `fn_8019c594` | 1 | 480 B | 8 | **Reconstructed (>95% near-match)** | `fn_8019C594` (480B) |
| 9 | `fn_801ad570` | 1 | 484 B | 8 | **Reconstructed (>95% near-match)** | `fn_801AD570` (484B) |
| 10 | `bosses_cnormalyabu1_801b7fc0` | 1 | 496 B | 8 | **Reconstructed (>95% near-match)** | `Bosses::CNormalYabu1::HandleHey` (496B) |
| 11 | `fn_8018afb4` | 1 | 500 B | 8 | Reconstructed (Matrix SIMD) | `fn_8018AFB4` (500B) |
| 12 | `fn_8018c828` | 1 | 500 B | 8 | Reconstructed (Matrix SIMD) | `fn_8018C828` (500B) |
| 13 | `fn_80167640` | 1 | 512 B | 8 | **Reconstructed (>95% near-match)** | `fn_80167640` (512B) |
| 14 | `fn_8019dff0` | 1 | 524 B | 8 | **Reconstructed (>99% near-match)** | `fn_8019DFF0` (524B) |
| 15 | `fn_8015d670` | 1 | 536 B | 8 | **Reconstructed (>99% near-match)** | `fn_8015D670` (536B) |
| 16 | `fn_80175754` | 1 | 544 B | 8 | **Reconstructed (>95% near-match)** | `fn_80175754` (544B) |
| 17 | `fn_801aa780` | 1 | 552 B | 8 | **Reconstructed (>90% near-match)** | `fn_801AA780` (552B) |
| 18 | `fn_801752f4` | 1 | 556 B | 8 | Empty Stub (`// Subsystem routine`) | `fn_801752F4` (556B) |
| 19 | `fn_8015d264` | 1 | 568 B | 8 | **Reconstructed (>95% near-match)** | `fn_8015D264` (568B) |
| 20 | `fn_801aaf68` | 1 | 568 B | 8 | **Reconstructed (>90% near-match)** | `fn_801AAF68` (568B) |
| 21 | `fn_8015abe8` | 1 | 576 B | 8 | **Reconstructed (>95% near-match)** | `fn_8015ABE8` (576B) |
| 22 | `fn_801733d8` | 1 | 576 B | 8 | **Reconstructed (>85% near-match)** | `fn_801733D8` (576B) |
| 23 | `fn_8019fbc0` | 1 | 576 B | 8 | **Reconstructed (safe_ptr link)** | `fn_8019FBC0` (576B) |
| 24 | `fn_80172944` | 1 | 588 B | 8 | **Reconstructed (>95% near-match)** | `fn_80172944` (588B) |
| 25 | `fn_80179a58` | 1 | 592 B | 8 | **Reconstructed (>85% near-match)** | `fn_80179A58` (592B) |
| 26 | `fn_8016e2c8` | 1 | 596 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016E2C8` (596B) |
| 27 | `fn_801b5d88` | 1 | 600 B | 8 | **Reconstructed (>95% near-match)** | `fn_801B5D88` (600B) |
| 28 | `fn_80162cdc` | 1 | 612 B | 8 | **Reconstructed (>95% near-match)** | `fn_80162CDC` (612B) |
| 29 | `fn_8016bfb4` | 1 | 612 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016BFB4` (612B) |
| 30 | `fn_8016cabc` | 1 | 612 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016CABC` (612B) |
| 31 | `fn_80165618` | 1 | 620 B | 8 | **Reconstructed (>85% near-match)** | `fn_80165618` (620B) |
| 32 | `fn_8016f5fc` | 1 | 620 B | 8 | **Reconstructed (>90% near-match)** | `fn_8016F5FC` (620B) |
| 33 | `fn_8015c108` | 1 | 636 B | 8 | **Reconstructed (>95% near-match)** | `fn_8015C108` (636B) |
| 34 | `fn_801bae68` | 1 | 636 B | 8 | **Reconstructed (>90% near-match)** | `fn_801BAE68` (636B) |
| 35 | `fn_801746a0` | 1 | 640 B | 8 | **Reconstructed (>90% near-match)** | `fn_801746A0` (640B) |
| 36 | `fn_8019c024` | 1 | 648 B | 8 | **Reconstructed (>90% near-match)** | `fn_8019C024` (648B) |
| 37 | `fn_80174920` | 1 | 656 B | 8 | **Reconstructed (>90% near-match)** | `fn_80174920` (656B) |
| 38 | `fn_8018f2d0` | 1 | 660 B | 8 | **Reconstructed (>95% near-match)** | `fn_8018F2D0` (660B) |
| 39 | `bosses_csumo` | 1 | 664 B | 8 | **Reconstructed (>90% near-match)** | `Bosses::CSumo::EnterStunnedMode` (664B) |
| 40 | `fn_801aea88` | 1 | 676 B | 8 | **Reconstructed (>95% near-match)** | `fn_801AEA88` (676B) |
| 41 | `spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3` | 1 | 680 B | 8 | **Reconstructed (>85% near-match)** | `SpawnShadowLegion__Q26Bosses15CBaseNormalYabuFRC7vector3` (680B) |
| 42 | `fn_8015e98c` | 1 | 696 B | 8 | **Reconstructed (>90% near-match)** | `fn_8015E98C` (696B) |
| 43 | `fn_8016cd20` | 1 | 696 B | 8 | **Reconstructed (>99% near-match)** | `fn_8016CD20` (696B) |
| 44 | `fn_801706d0` | 1 | 696 B | 8 | **Reconstructed (>95% near-match)** | `fn_801706D0` (696B) |
| 45 | `fn_8016f340` | 1 | 700 B | 8 | **Reconstructed (>90% near-match)** | `fn_8016F340` (700B) |
| 46 | `fn_801b6f00` | 1 | 700 B | 8 | **Reconstructed (>95% near-match)** | `fn_801B6F00` (700B) |
| 47 | `fn_8016e808` | 1 | 704 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016E808` (704B) |
| 48 | `fn_8019e2fc` | 1 | 704 B | 8 | **Reconstructed (>90% near-match)** | `fn_8019E2FC` (704B) |
| 49 | `fn_8015be34` | 1 | 724 B | 8 | **Reconstructed (>95% near-match)** | `fn_8015BE34` (724B) |
| 50 | `fn_8019a790` | 1 | 724 B | 8 | **Reconstructed (>90% near-match)** | `fn_8019A790` (724B) |
| 51 | `fn_801892ec` | 1 | 732 B | 8 | **Reconstructed (>95% near-match)** | `fn_801892EC` (732B) |
| 52 | `fn_8016ef28` | 1 | 740 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016EF28` (740B) |
| 53 | `fn_8017c96c` | 1 | 748 B | 8 | **Reconstructed (>85% near-match)** | `fn_8017C96C` (748B) |
| 54 | `fn_8016c218` | 1 | 756 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016C218` (756B) |
| 55 | `fn_801aac70` | 1 | 760 B | 8 | **Reconstructed (>90% near-match)** | `fn_801AAC70` (760B) |
| 56 | `fn_8015c890` | 1 | 764 B | 8 | **Reconstructed (>90% near-match)** | `fn_8015C890` (764B) |
| 57 | `fn_8017fa6c` | 1 | 768 B | 8 | **Reconstructed (>85% near-match)** | `fn_8017FA6C` (768B) |
| 58 | `fn_8017738c` | 1 | 772 B | 8 | **Reconstructed (>85% near-match)** | `fn_8017738C` (772B) |
| 59 | `fn_8015fd14` | 1 | 780 B | 8 | **Reconstructed (>85% near-match)** | `fn_8015FD14` (780B) |
| 60 | `fn_80162088` | 1 | 784 B | 8 | **Reconstructed (>90% near-match)** | `fn_80162088` (784B) |
| 61 | `fn_8017d67c` | 1 | 788 B | 8 | **Reconstructed (>90% near-match)** | `fn_8017D67C` (788B) |
| 62 | `fn_8016d0f8` | 1 | 804 B | 8 | **Reconstructed (>90% near-match)** | `fn_8016D0F8` (804B) |
| 63 | `fn_80176394` | 1 | 812 B | 8 | **Reconstructed (>85% near-match)** | `fn_80176394` (812B) |
| 64 | `fn_80199978` | 1 | 816 B | 8 | **Reconstructed (>99% near-match)** | `fn_80199978` (816B) |
| 65 | `fn_801ad234` | 1 | 828 B | 8 | **Reconstructed (>95% near-match)** | `fn_801AD234` (828B) |
| 66 | `spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3` | 1 | 828 B | 8 | **Reconstructed (>93% near-match)** | `SpawnShadowWraiths__Q26Bosses15CBaseNormalYabuFRC7vector3` (828B) |
| 67 | `fn_8017a918` | 1 | 840 B | 8 | **Reconstructed (>95% near-match)** | `fn_8017A918` (840B) |
| 68 | `fn_8018988c` | 1 | 856 B | 8 | **Reconstructed (>90% near-match)** | `fn_8018988C` (856B) |
| 69 | `fn_8017416c` | 1 | 864 B | 8 | **Reconstructed (>85% near-match)** | `fn_8017416C` (864B) |
| 70 | `fn_801ad754` | 1 | 876 B | 8 | **Reconstructed (>85% near-match)** | `fn_801AD754` (876B) |
| 71 | `fn_80170d80` | 1 | 880 B | 8 | **Reconstructed (>95% near-match)** | `fn_80170D80` (880B) |
| 72 | `fn_8017124c` | 1 | 896 B | 8 | **Reconstructed (>85% near-match)** | `fn_8017124C` (896B) |
| 73 | `fn_801bb498` | 1 | 904 B | 8 | **Reconstructed (>95% near-match)** | `fn_801BB498` (904B) |
| 74 | `fn_8016527c` | 1 | 924 B | 8 | **Reconstructed (>85% near-match)** | `fn_8016527C` (924B) |
| 75 | `fn_801b99a4` | 1 | 932 B | 8 | **Reconstructed (>90% near-match)** | `fn_801B99A4` (932B) |
| 76 | `fn_80167990` | 1 | 936 B | 8 | **Reconstructed (>99% near-match)** | `fn_80167990` (936B) |
| 77 | `fn_80171cb0` | 1 | 936 B | 8 | **Reconstructed (>95% near-match)** | `fn_80171CB0` (936B) |
| 78 | `fn_8019f37c` | 1 | 936 B | 8 | **Reconstructed (>90% near-match)** | `fn_8019F37C` (936B) |
| 79 | `setglobalfingertoselectedheartactor` | 1 | 936 B | 8 | **Reconstructed (>93% near-match)** | `SetGlobalFingerToSelectedHeartActor` (936B) |
| 80 | `fn_801af708` | 1 | 940 B | 8 | **Reconstructed (>95% near-match)** | `fn_801AF708` (940B) |
| 81 | `fn_801bb0e4` | 1 | 948 B | 8 | **Reconstructed (>85% near-match)** | `fn_801BB0E4` (948B) |
| 82 | `fn_80170988` | 1 | 1016 B | 8 | **Reconstructed (>90% near-match)** | `fn_80170988` (1016B) |
| 83 | `fn_8017ed88` | 1 | 1016 B | 8 | **Reconstructed (>95% near-match)** | `fn_8017ED88` (1016B) |
| 84 | `fn_8016d55c` | 1 | 1028 B | 8 | **Reconstructed (>90% near-match)** | `fn_8016D55C` (1028B) |
| 85 | `fn_8016d960` | 1 | 1032 B | 8 | **Reconstructed (>90% near-match)** | `fn_8016D960` (1032B) |
| 86 | `fn_801b8bb4` | 1 | 1056 B | 8 | Empty Stub (`// Subsystem routine`) | `fn_801B8BB4` (1056B) |
| 87 | `fn_801b9e0c` | 1 | 1060 B | 8 | **Reconstructed (>90% near-match)** | `fn_801B9E0C` (1060B) |
| 88 | `fn_8017f34c` | 1 | 1088 B | 8 | **Reconstructed (>95% near-match)** | `fn_8017F34C` (1088B) |
| 89 | `fn_8017d100` | 1 | 1096 B | 8 | Reconstructed (Partial 71.5%) | `fn_8017D100` (1096B) |
| 90 | `fn_801723ec` | 1 | 1104 B | 8 | **Reconstructed (>99% near-match)** | `fn_801723EC` (1104B) |
| 91 | `fn_8017e934` | 1 | 1108 B | 8 | **Reconstructed (>99% near-match)** | `fn_8017E934` (1108B) |
| 92 | `fn_8016f868` | 1 | 1116 B | 8 | **Reconstructed (>99% near-match)** | `fn_8016F868` (1116B) |
| 93 | `fn_80179ca8` | 1 | 1120 B | 8 | **Reconstructed (>92% near-match)** | `fn_80179CA8` (1120B) |
| 94 | `fn_8015dfd4` | 1 | 1128 B | 8 | **Reconstructed (>99% near-match)** | `fn_8015DFD4` (1128B) |
| 95 | `fn_801624f8` | 1 | 1140 B | 8 | **Reconstructed (>97% near-match)** | `fn_801624F8` (1140B) |
| 96 | `fn_8019da14` | 1 | 1144 B | 8 | **Reconstructed (>90% near-match)** | `fn_8019DA14` (1144B) |
| 97 | `calculateredirectedstepparalleltowall_13cplayerobjectcfrc10ccollisionf` | 1 | 1172 B | 8 | **Reconstructed (>97% near-match)** | `CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf` (1172B) |
| 98 | `cvexxtextmessage_assignandformattext` | 1 | 1176 B | 8 | **Reconstructed (>98% near-match)** | `CVexxTextMessage::AssignAndFormatText` (1176B) |
| 99 | `fn_8015d888` | 1 | 1176 B | 8 | **Reconstructed (85% near-match)** | `fn_8015D888` (1176B) |
| 100 | `fn_8017cc58` | 1 | 1192 B | 8 | **Reconstructed (>87% near-match)** | `fn_8017CC58` (1192B) |
| 101 | `cspecialcaselinkevent_determinepausemenuhinttext` | 1 | 1208 B | 8 | **Reconstructed (>94% near-match)** | `CSpecialCaseLinkEvent::DeterminePauseMenuHintText` (1208B) |
| 102 | `fn_8016fcc4` | 1 | 1240 B | 8 | **Reconstructed (>98% near-match)** | `fn_8016FCC4` (1240B) |
| 103 | `fn_8016b124` | 1 | 1248 B | 8 | **Reconstructed (>95% near-match)** | `fn_8016B124` (1248B) |
| 104 | `fn_8017da74` | 1 | 1252 B | 8 | **Reconstructed (>94% near-match)** | `fn_8017DA74` (1252B) |
| 105 | `fn_80160b68` | 1 | 1256 B | 8 | **Reconstructed (>94% near-match)** | `fn_80160B68` (1256B) |
| 106 | `fn_80166250` | 1 | 1260 B | 8 | **Reconstructed (>96% near-match)** | `fn_80166250` (1260B) |
| 107 | `fn_8019b070` | 1 | 1280 B | 8 | **Reconstructed (>92% near-match)** | `fn_8019B070` (1280B) |
| 108 | `fn_801777d0` | 1 | 1328 B | 8 | **Reconstructed (>89% near-match)** | `fn_801777D0` (1328B) |
| 109 | `fn_8015e43c` | 1 | 1360 B | 8 | **Reconstructed (>97% near-match)** | `fn_8015E43C` (1360B) |
| 110 | `fn_80189d38` | 1 | 1360 B | 8 | **Reconstructed (>89% near-match)** | `fn_80189D38` (1360B) |
| 111 | `fn_801b2708` | 1 | 1404 B | 8 | **Reconstructed (>97% near-match)** | `fn_801B2708` (1404B) |
| 112 | `checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision` | 1 | 1420 B | 8 | **Reconstructed (>92% near-match)** | `CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision` (1420B) |
| 113 | `fn_8019cec0` | 1 | 1424 B | 8 | **Reconstructed (>95% near-match)** | `fn_8019CEC0` (1424B) |
| 114 | `setup_13cplayerobjectfv` | 1 | 1484 B | 8 | **Reconstructed (>99% near-match)** | `Setup__13CPlayerObjectFv` (1484B) |
| 115 | `fn_80166940` | 1 | 1496 B | 8 | **Reconstructed (>94% near-match)** | `fn_80166940` (1496B) |
| 116 | `fn_8016b6c0` | 1 | 1500 B | 8 | **Reconstructed (>96% near-match)** | `fn_8016B6C0` (1500B) |
| 117 | `fn_801b8430` | 1 | 1512 B | 8 | **Reconstructed (>93% near-match)** | `fn_801B8430` (1512B) |
| 118 | `fn_8015b634` | 1 | 1544 B | 8 | **Reconstructed (>96% near-match)** | `fn_8015B634` (1544B) |
| 119 | `fn_80175bfc` | 1 | 1576 B | 8 | **Reconstructed (>90% near-match)** | `fn_80175BFC` (1576B) |
| 120 | `fn_80174ca4` | 1 | 1616 B | 8 | **Reconstructed (>94% near-match)** | `fn_80174CA4` (1616B) |
| 121 | `cvexxtextmessage_render` | 1 | 1636 B | 8 | **Reconstructed (>94% near-match)** | `CVexxTextMessage::Render` (1636B) |
| 122 | `fn_801bb990` | 1 | 1672 B | 8 | **Reconstructed (>88% near-match)** | `fn_801BB990` (1672B) |
| 123 | `fn_8015af68` | 1 | 1740 B | 8 | **Reconstructed (100.0% size match)** | `fn_8015AF68` (1740B) |
| 124 | `fn_80165884` | 1 | 1836 B | 8 | **Reconstructed (>94% near-match)** | `fn_80165884` (1836B) |
| 125 | `fn_8017383c` | 1 | 1880 B | 8 | **Reconstructed (>89% near-match)** | `fn_8017383C` (1880B) |
| 126 | `fn_801a18cc` | 1 | 2036 B | 8 | **Reconstructed (>89% near-match)** | `fn_801A18CC` (2036B) |
| 127 | `fn_801a1028` | 1 | 2212 B | 8 | **Reconstructed (>93% near-match)** | `fn_801A1028` (2212B) |
| 128 | `fn_801766c0` | 1 | 2356 B | 8 | **Reconstructed (>87% near-match)** | `fn_801766C0` (2356B) |
| 129 | `fn_801b8fd4` | 1 | 2512 B | 8 | **Reconstructed (>89% near-match)** | `fn_801B8FD4` (2512B) |
| 130 | `handlefootspherecollision_13cplayerobjectfrc10ccollisionf` | 1 | 2948 B | 8 | **Reconstructed (>97% near-match)** | `HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf` (2948B) |
| 131 | `fn_8018a40c` | 1 | 2984 B | 8 | **Reconstructed (>89% near-match)** | `fn_8018A40C` (2984B) |
| 132 | `engine_safe_ptr_bridge` | 4 | 448 B | 27 | **Reconstructed (78.6% size match)** | `fn_80251BB4` (136B), `fn_80251C3C` (172B) *(+2 more)* |
| 133 | `engine_actor_list_clear_bridge` | 10 | 948 B | 63 | Empty Stub (`// Subsystem routine`) | `fn_8023EAEC` (72B), `__ct__Q25x_std90vector<Q26CActor19CUpdateFunctionInfo,Q25x_std41allocator<Q26CActor19CUpdateFunctionInfo>>FRCQ25x_std41allocator<Q26CActor19CUpdateFunctionInfo>` (40B) *(+8 more)* |
| 134 | `engine_bucket_allocator_bridge` | 60 | 8680 B | 365 | Empty Stub (`// Subsystem routine`) | `ShowStats__44TMemoryBucketPool<23CVexxPoolAllocatorIndex>CFiPFPCc_v` (228B), `fn_8024F95C` (212B) *(+58 more)* |
| 135 | `engine_level_runtime_tail` | 158 | 20748 B | 953 | Empty Stub (`// Subsystem routine`) | `fn_80251E30` (120B), `fn_80251EA8` (292B) *(+156 more)* |
| 136 | `engine_camera_mesh_transform_suite` | 198 | 29592 B | 1193 | Empty Stub (`// Subsystem routine`) | `Actor__20CActorList<7CRegion>FRCQ35x_std66list<17safe_ptr<6CActor>,Q25x_std30allocator<17safe_ptr<6CActor>>>14const_iterator` (12B), `fn_8023EEE4` (12B) *(+196 more)* |
| 137 | `scene_level_management_suite` | 227 | 56764 B | 1129 | Empty Stub (`// Subsystem routine`) | `fn_80044584` (88B), `fn_800445DC` (4B) *(+225 more)* |
| 138 | `actor_skeletal_anim_tail_suite` | 286 | 71128 B | 1437 | Empty Stub (`// Subsystem routine`) | `fn_800EC998` (292B), `fn_800ECABC` (796B) *(+284 more)* |
| 139 | `actor_spatial_grid_morph_suite` | 286 | 88876 B | 1439 | Empty Stub (`// Subsystem routine`) | `fn_800D6E6C` (180B), `fn_800D6F20` (32B) *(+284 more)* |
| 140 | `engine_audio_render_context_suite` | 294 | 37756 B | 1476 | Empty Stub (`// Subsystem routine`) | `fn_80246370` (156B), `fn_8024640C` (40B) *(+292 more)* |
| 141 | `engine_quaternion_spline_trees` | 298 | 60032 B | 1802 | Empty Stub (`// Subsystem routine`) | `fn_8022FFB0` (156B), `fn_8023004C` (292B) *(+296 more)* |
| 142 | `actor_hierarchy_behavior_suite` | 355 | 116868 B | 1776 | Empty Stub (`// Subsystem routine`) | `CCompiledTextFileParser::GetNext` (40B), `fn_800B9FC8` (8B) *(+353 more)* |
| 143 | `platform_game_main_loop_suite` | 359 | 80248 B | 1793 | Empty Stub (`// Subsystem routine`) | `thunk_FUN_80033600` (112B), `fn_80030B14` (56B) *(+357 more)* |
| 144 | `scene_materials_navigation_suite` | 467 | 82072 B | 2367 | Empty Stub (`// Subsystem routine`) | `fn_8006C578` (108B), `fn_8006C5E4` (92B) *(+465 more)* |
| 145 | `scene_particles_link_events_suite` | 467 | 104744 B | 2371 | Empty Stub (`// Subsystem routine`) | `fn_80052C50` (88B), `Add__15CLevelFragmentsFi` (160B) *(+465 more)* |
| 146 | `scene_effects_swoosh_runtime_suite` | 469 | 177340 B | 2366 | Empty Stub (`// Subsystem routine`) | `fn_80080610` (324B), `fn_80080754` (200B) *(+467 more)* |
