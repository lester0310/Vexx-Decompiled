# CTextGroup promotion and next-block recon

Neon, after Lester authorized preserving and fixing the WIP source, `spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3.cpp` now uses the valid identifier `Add_ActorInfoList` at its declaration and call, with a per-object `tools/sym_fixups.json` mapping to `Add__25CActorInfoList<6CActor,f>FP6CActor`. It is configured NonMatching. Its compile succeeds, and `nm -u` confirms the mapped retail symbol. The rest of the WIP remains in place.

`game/text_group.cpp` is now configured Matching. Production verification passed 30/30; `asmcheck.py` returned 0 asm instructions; full `main.dol` build and SHA-1 passed. `ninja -k0 -j2 build/GJXP51/report.json` succeeded after the repair with no further compile errors in that build. The dashboard shows **1505 / 1943 configured Matching units**. The new object has `.text` size 0x1814 and no `.rodata`, `.data`, or `.bss`; its seven mappings include `CTextGroup::Unload`, five string-method spellings, and `__builtin_new` to `__nw__FUi`.

Changes are uncommitted for review. The worktree contains many other pre-existing modified, deleted and untracked files; the complete current status is retained below, not a clean tree. No claims of promotion for the repaired WIP source are made.

## 30-function verification

```text
OK fn_80082434 113/113
OK fn_800825F8 115/115
OK fn_800827C4 122/122
OK fn_800829AC 65/65
OK fn_80082AB0 74/74
OK fn_80082BD8 58/58
OK fn_80082CC0 88/88
OK fn_80082E20 7/7
OK fn_80082E3C 5/5
OK fn_80082E50 6/6
OK fn_80082E68 6/6
OK fn_80082E80 46/46
OK CTextGroup::Unload 16/16
OK fn_80082F78 15/15
OK fn_80082FB4 6/6
OK fn_80082FCC 21/21
OK fn_80083020 44/44
OK fn_800830D0 30/30
OK fn_80083148 13/13
OK fn_8008317C 23/23
OK fn_800831D8 28/28
OK fn_80083248 115/115
OK fn_80083414 132/132
OK fn_80083624 149/149
OK fn_80083878 113/113
OK fn_80083A3C 9/9
OK fn_80083A60 20/20
OK fn_80083AB0 34/34
OK fn_80083B38 14/14
OK fn_80083B70 54/54
```

## Next 50 text symbols, absolute retail addresses

```text
0x80083C48 LoadNode__11CVisibilityFP3IffPQ211CVisibility11COctreeNode
0x80083E38 fn_80083E38
0x80083EA8 __ct__11CVisibilityFPCc
0x80083EE8 fn_80083EE8
0x80083F70 isValid__11CVisibilityFv
0x80083F78 LoadData__11CVisibilityFPCc
0x80084098 CVisibility::DrawPVSStats
0x8008417C fn_8008417C
0x800841C4 fn_800841C4
0x80084208 fn_80084208
0x8008422C fn_8008422C
0x80084294 fn_80084294
0x800842C8 fn_800842C8
0x80084310 fn_80084310
0x80084344 fn_80084344
0x800843C0 fn_800843C0
0x80084444 fn_80084444
0x80084508 fn_80084508
0x80084544 fn_80084544
0x80084580 fn_80084580
0x80084588 CStreamingVideoManager::SetPresentMode
0x80084590 fn_80084590
0x80084594 fn_80084594
0x80084598 fn_80084598
0x8008459C fn_8008459C
0x80084628 fn_80084628
0x80084650 fn_80084650
0x800846D0 fn_800846D0
0x80084810 fn_80084810
0x80084AC0 fn_80084AC0
0x80084C68 fn_80084C68
0x80084EA0 fn_80084EA0
0x80084FB4 fn_80084FB4
0x80085284 fn_80085284
0x800853CC fn_800853CC
0x80085504 fn_80085504
0x800855B4 fn_800855B4
0x8008563C CMemoryUnitManager::Initialize
0x80085678 fn_80085678
0x8008569C CMemoryUnitManager::BeginCommand
0x80085734 fn_80085734
0x8008581C fn_8008581C
0x800858F8 fn_800858F8
0x800859D4 fn_800859D4
0x80085AB0 fn_80085AB0
0x80085B8C fn_80085B8C
0x80085C68 fn_80085C68
0x80085D00 fn_80085D00
0x80085D68 fn_80085D68
0x80085DEC fn_80085DEC
```

The next block starts in the visibility subsystem at 0x80083C48 (`LoadNode__11CVisibility...`); exact module end must be confirmed from symbol/split evidence before splitting it.

## Worktree status at handoff

```text
 M analysis-notes/decomp_progress_dashboard.html
 M analysis-notes/sessions/blocked-registry.md
 M analysis-notes/evidence/compiler-lever-playbook.md
 D analysis-notes/evidence/view-math-suite-attempt-20-promotion.md
 D analysis-notes/evidence/view-math-suite-checkpoint-2026-11-23.md
 M config/GJXP51/splits.txt
 M configure.py
 M src/game/bosses_cnormalyabu1_801b7fc0.cpp
 M src/game/bosses_csumo.cpp
 M src/game/calculateredirectedstepparalleltowall_13cplayerobjectcfrc10ccollisionf.cpp
 M src/game/checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision.cpp
 M src/game/cspecialcaselinkevent_determinepausemenuhinttext.cpp
 M src/game/cvexxcountdownlinkevent_starttimer.cpp
 M src/game/cvexxtextmessage_assignandformattext.cpp
 M src/game/cvexxtextmessage_ct.cpp
 M src/game/fn_8015abe8.cpp
 M src/game/fn_8015be34.cpp
 M src/game/fn_8015c108.cpp
 M src/game/fn_8015c890.cpp
 M src/game/fn_8015ce34.cpp
 M src/game/fn_8015d264.cpp
 M src/game/fn_8015d670.cpp
 M src/game/fn_8015d888.cpp
 M src/game/fn_8015dfd4.cpp
 M src/game/fn_8015e43c.cpp
 M src/game/fn_8015e98c.cpp
 M src/game/fn_8015fd14.cpp
 M src/game/fn_80160b68.cpp
 M src/game/fn_80162088.cpp
 M src/game/fn_801624f8.cpp
 M src/game/fn_80162cdc.cpp
 M src/game/fn_8016527c.cpp
 M src/game/fn_80165618.cpp
 M src/game/fn_80166250.cpp
 M src/game/fn_80167640.cpp
 M src/game/fn_80167990.cpp
 M src/game/fn_8016b124.cpp
 M src/game/fn_8016bfb4.cpp
 M src/game/fn_8016c218.cpp
 M src/game/fn_8016cabc.cpp
 M src/game/fn_8016cd20.cpp
 M src/game/fn_8016d0f8.cpp
 M src/game/fn_8016d55c.cpp
 M src/game/fn_8016d960.cpp
 M src/game/fn_8016e2c8.cpp
 M src/game/fn_8016e808.cpp
 M src/game/fn_8016ef28.cpp
 M src/game/fn_8016f340.cpp
 M src/game/fn_8016f5fc.cpp
 M src/game/fn_8016f868.cpp
 M src/game/fn_8016fcc4.cpp
 M src/game/fn_801706d0.cpp
 M src/game/fn_80170988.cpp
 M src/game/fn_80170d80.cpp
 M src/game/fn_8017124c.cpp
 M src/game/fn_80171cb0.cpp
 M src/game/fn_801723ec.cpp
 M src/game/fn_80172944.cpp
 M src/game/fn_801733d8.cpp
 M src/game/fn_8017416c.cpp
 M src/game/fn_801744cc.cpp
 M src/game/fn_801746a0.cpp
 M src/game/fn_80174920.cpp
 M src/game/fn_801752f4.cpp
 M src/game/fn_80175754.cpp
 M src/game/fn_80176394.cpp
 M src/game/fn_8017738c.cpp
 M src/game/fn_801777d0.cpp
 M src/game/fn_80179a58.cpp
 M src/game/fn_80179ca8.cpp
 M src/game/fn_8017a918.cpp
 M src/game/fn_8017c96c.cpp
 M src/game/fn_8017cc58.cpp
 M src/game/fn_8017d100.cpp
 M src/game/fn_8017d67c.cpp
 M src/game/fn_8017da74.cpp
 M src/game/fn_8017e50c.cpp
 M src/game/fn_8017e934.cpp
 M src/game/fn_8017ed88.cpp
 M src/game/fn_8017f34c.cpp
 M src/game/fn_8017fa6c.cpp
 M src/game/fn_801892ec.cpp
 M src/game/fn_8018988c.cpp
 M src/game/fn_8018afb4.cpp
 M src/game/fn_8018c828.cpp
 M src/game/fn_8018f2d0.cpp
 M src/game/fn_801955c8.cpp
 M src/game/fn_80199978.cpp
 M src/game/fn_8019a790.cpp
 M src/game/fn_8019ad44.cpp
 M src/game/fn_8019b070.cpp
 M src/game/fn_8019c024.cpp
 M src/game/fn_8019c594.cpp
 M src/game/fn_8019da14.cpp
 M src/game/fn_8019dff0.cpp
 M src/game/fn_8019e2fc.cpp
 M src/game/fn_8019f37c.cpp
 M src/game/fn_8019fbc0.cpp
 M src/game/fn_801aa780.cpp
 M src/game/fn_801aac70.cpp
 M src/game/fn_801aaf68.cpp
 M src/game/fn_801ad234.cpp
 M src/game/fn_801ad570.cpp
 M src/game/fn_801ad754.cpp
 M src/game/fn_801adac0.cpp
 M src/game/fn_801aea88.cpp
 M src/game/fn_801af708.cpp
 M src/game/fn_801b2574.cpp
 M src/game/fn_801b263c.cpp
 M src/game/fn_801b2708.cpp
 M src/game/fn_801b3dd4.cpp
 M src/game/fn_801b5d88.cpp
 M src/game/fn_801b63fc.cpp
 M src/game/fn_801b6f00.cpp
 M src/game/fn_801b8bb4.cpp
 M src/game/fn_801b99a4.cpp
 M src/game/fn_801b9e0c.cpp
 M src/game/fn_801bae68.cpp
 M src/game/fn_801bb0e4.cpp
 M src/game/fn_801bb498.cpp
 M src/game/player_angle_smoothing.cpp
 M src/game/scene_effects_swoosh_runtime_suite.cpp
 M src/game/spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color.cpp
 M src/game/spawnshadowlegion_q26bosses15cbasenormalyabufrc7vector3.cpp
 M src/game/spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3.cpp
 M src/game/view_accessors.cpp
 M src/game/view_bbox_in_view.cpp
 M src/game/view_core.cpp
 M src/game/view_orientation_matrices.cpp
 M src/game/view_planes_and_rays.cpp
 M src/game/view_screen_ray_and_edges.cpp
 M src/game/wallinfrontofplayer_13cplayerobjectcfrc10ccollision.cpp
 M tools/generate_dashboard.py
 M tools/sym_fixups.json
?? =
?? analysis-notes/runs/sessions-bundles/near_matches_and_next_batch.md
?? analysis-notes/runs/sessions-bundles/player_suit_revert.md
?? analysis-notes/runs/sessions-bundles/top5_near_matching_bundle.md
?? analysis-notes/runs/sessions-bundles/wave10_easy.md
?? analysis-notes/runs/sessions-bundles/wave11_cluster.md
?? analysis-notes/runs/sessions-bundles/wave12_scan.md
?? analysis-notes/runs/sessions-bundles/wave13_batch.md
?? analysis-notes/runs/sessions-bundles/wave45_batch.md
?? analysis-notes/runs/sessions-bundles/wave4_batch.md
?? analysis-notes/runs/sessions-bundles/wave5_batch.md
?? analysis-notes/runs/sessions-bundles/wave6_batch.md
?? analysis-notes/runs/sessions-bundles/wave7_batch.md
?? analysis-notes/runs/sessions-bundles/wave8_batch.md
?? analysis-notes/runs/sessions-bundles/wave9_batch.md
?? analysis-notes/dashboard-data.js
?? "analysis-notes/evidence/Argon - fn_801A7A48.md"
?? analysis-notes/sessions/2026-11-15-actor-and-player-action-value-matches.md
?? analysis-notes/sessions/2026-11-16-actor-damaged-fn-801a37a0-promotions.md
?? analysis-notes/sessions/2026-11-15-actor-draw-dist-and-max-matches.md
?? analysis-notes/sessions/2026-11-17-agent-argon-recommendation-audit.md
?? analysis-notes/sessions/2026-11-17-agent-candidate-generation-update.md
?? analysis-notes/sessions/2026-11-17-agent-feedback-context-test.md
?? analysis-notes/sessions/2026-11-17-agent-header-handling-test.md
?? analysis-notes/sessions/2026-11-17-agent-mismatch-suggestions.md
?? analysis-notes/sessions/2026-11-17-agent-score-based-context.md
?? analysis-notes/sessions/2026-11-17-agent-size-lead-fix.md
?? analysis-notes/sessions/2026-11-16-argon-40-promotion-candidates.md
?? analysis-notes/sessions/2026-11-17-argon-8019a1c0-permutations.md
?? analysis-notes/sessions/2026-11-16-argon-add-beginptr.md
?? analysis-notes/sessions/2026-11-16-argon-add-savedbegin.md
?? analysis-notes/sessions/2026-11-16-argon-aggregate-branch-audit.md
?? analysis-notes/sessions/2026-11-16-argon-five-unit-followup.md
?? analysis-notes/sessions/2026-11-16-argon-fn-801b49c8-dispatch-tests.md
?? analysis-notes/sessions/2026-11-16-argon-fn-801b49c8-near-match.md
?? analysis-notes/sessions/2026-11-16-argon-fn-801b49c8-sched2.md
?? analysis-notes/sessions/2026-11-16-argon-followup-results.md
?? analysis-notes/sessions/2026-11-16-argon-fragment-batch.md
?? analysis-notes/sessions/2026-11-16-argon-fragment-constructor.md
?? analysis-notes/sessions/2026-11-16-argon-fragment-followup.md
?? analysis-notes/sessions/2026-11-16-argon-fragment-refinements.md
?? analysis-notes/sessions/2026-11-16-argon-full-source-objdump-bundle.md
?? analysis-notes/sessions/2026-11-17-argon-mismatch-context-audit.md
?? analysis-notes/sessions/2026-11-16-argon-particles-in-progress.md
?? analysis-notes/sessions/2026-11-16-argon-recommendation-results.md
?? analysis-notes/sessions/2026-11-17-argon-rodata-linked-retest.md
?? analysis-notes/sessions/2026-11-16-argon-six-unit-rescue.md
?? analysis-notes/sessions/2026-11-16-argon-targeted-results.md
?? analysis-notes/sessions/2026-11-15-batch1-batch2-matches.md
?? analysis-notes/sessions/2026-11-15-batch3-matches.md
?? analysis-notes/sessions/2026-11-15-batch4-matches.md
?? analysis-notes/sessions/2026-11-15-batch6-status-and-backups.md
?? analysis-notes/sessions/2026-11-16-blueprint-candidate-tests.md
?? analysis-notes/sessions/2026-11-16-cluster-sweep.md
?? analysis-notes/sessions/2026-11-17-codex-agent-integration.md
?? analysis-notes/sessions/2026-11-17-codex-auto-queue-review.md
?? analysis-notes/sessions/2026-11-16-decompile-agent-hardening.md
?? analysis-notes/sessions/2026-11-17-decompile-agent-model-context-comparison.md
?? analysis-notes/sessions/2026-11-16-decompile-agent-run-progress.md
?? analysis-notes/sessions/2026-11-17-decompile-agent-terminal-timer.md
?? analysis-notes/sessions/2026-11-16-empty-asm-barrier-findings.md
?? analysis-notes/sessions/2026-11-26-empty-stubs-recovery-inventory.md
?? analysis-notes/sessions/2026-11-23-far-five-recovery.md
?? analysis-notes/units/fn_80193624/2026-11-20-breakthrough.md
?? analysis-notes/units/fn_80194424/2026-11-19-address-taken-reload.md
?? analysis-notes/units/fn_80196b10/2026-11-14-match.md
?? analysis-notes/units/fn_80196d60/2026-11-19-match.md
?? analysis-notes/units/fn_801970a8/2026-11-19-shared-return-block.md
?? analysis-notes/units/fn_80198f9c/2026-11-19-int-copy-volatile-pad.md
?? analysis-notes/units/fn_80199674/2026-11-19-fn-80199780-pointer-return.md
?? analysis-notes/units/fn_8019a1c0/2026-11-19-match.md
?? analysis-notes/units/fn_8015d128/2026-11-15-match.md
?? analysis-notes/units/fn_80161d70/2026-11-16-constant-ownership.md
?? analysis-notes/units/fn_80161d70/2026-11-16-ghost-stack-tests.md
?? analysis-notes/units/fn_80164168/2026-11-23-recovery.md
?? analysis-notes/units/fn_80171bec/2026-11-15-match.md
?? analysis-notes/units/fn_80172058/2026-11-15-match.md
?? analysis-notes/units/fn_80189190/2026-11-15-match.md
?? analysis-notes/units/fn_80189668/2026-11-14-match.md
?? analysis-notes/units/fn_8018b1a8/2026-11-23-recovery.md
?? analysis-notes/units/fn_8018ca1c/2026-11-23-behavior.md
?? analysis-notes/units/fn_8018d5ec/2026-11-23-recovery.md
?? analysis-notes/units/fn_8018f564/2026-11-15-match.md
?? analysis-notes/units/fn_801940c4/2026-11-15-match.md
?? analysis-notes/units/fn_80194ca0/2026-11-16-struct-cast-tests.md
?? analysis-notes/units/fn_80195a54/2026-11-15-and-fn-80195cac-matches.md
?? analysis-notes/units/fn_80195d9c/2026-11-14-match.md
?? analysis-notes/units/fn_80196dec/2026-11-20-match.md
?? analysis-notes/units/fn_80197a34/2026-11-16-fn-80194668-matches.md
?? analysis-notes/units/fn_801981dc/2026-11-19-matching.md
?? analysis-notes/units/fn_801985e4/2026-11-14-match.md
?? analysis-notes/units/fn_801991e4/2026-11-15-and-fn-80199524-matches.md
?? analysis-notes/units/fn_8019a1c0/rescue-brief.md
?? analysis-notes/units/fn_8019a6a0/2026-11-15-match.md
?? analysis-notes/units/fn_8019e1fc/2026-11-15-match.md
?? analysis-notes/units/fn_8019ec60/2026-11-18-focused-promotion.md
?? analysis-notes/units/fn_801a5484/2026-11-14-match.md
?? analysis-notes/units/fn_801a7a48/2026-11-13-rescue.md
?? analysis-notes/units/fn_801ab47c/2026-11-14-match.md
?? analysis-notes/units/fn_801ad12c/2026-11-19-focused-continuation.md
?? analysis-notes/units/fn_801ad12c/2026-11-19-matching.md
?? analysis-notes/units/fn_801ad12c/2026-11-17-pointer-lifetime.md
?? analysis-notes/units/fn_801ae42c/2026-11-16-match.md
?? analysis-notes/units/fn_801b0ab8/2026-11-15-match.md
?? analysis-notes/units/fn_801b128c/2026-11-14-match.md
?? analysis-notes/units/fn_801b21e0/2026-11-14-match.md
?? analysis-notes/units/fn_801b49c8/2026-11-19-resumed-search.md
?? analysis-notes/units/fn_801ba230/2026-11-14-match.md
?? analysis-notes/sessions/2026-11-24-get-view-planes-attempt-log.md
?? analysis-notes/sessions/2026-11-17-latest-agent-candidate-match-audit.md
?? analysis-notes/sessions/2026-11-17-local-agent-2048-context-audit.md
?? analysis-notes/sessions/2026-11-17-luna-candidate-review.md
?? analysis-notes/sessions/2026-11-17-luna-collision-candidate-verification.md
?? analysis-notes/sessions/2026-11-17-luna-low-completion-sweep.md
?? analysis-notes/sessions/2026-11-17-manual-three-near-matches.md
?? analysis-notes/sessions/2026-11-16-next-five-rescue.md
?? analysis-notes/sessions/2026-11-17-opencode-agent-integration.md
?? analysis-notes/sessions/2026-11-17-overnight-agent-run-review.md
?? analysis-notes/sessions/2026-11-17-player-angle-smoothing-qwen35-thinking-ab.md
?? analysis-notes/sessions/2026-11-16-player-interact-promotion-recheck.md
?? analysis-notes/sessions/2026-11-15-player-falling-noise-and-cgamematerial-apply2-matches.md
?? analysis-notes/sessions/2026-11-15-player-vtable-dispatch-match.md
?? analysis-notes/sessions/promotion-list.md
?? analysis-notes/sessions/2026-11-18-promotion-seven-units.md
?? analysis-notes/sessions/2026-11-17-qwen-7b-fullgpu-fn-8019a1c0-test.md
?? analysis-notes/sessions/2026-11-17-qwen-7b-smallest-five.md
?? analysis-notes/sessions/2026-11-17-qwen25-run-142822-review.md
?? analysis-notes/sessions/2026-11-17-qwen35-decompiler-finetune-test.md
?? analysis-notes/sessions/2026-11-17-qwen35-thinking-smoke-test.md
?? analysis-notes/sessions/2026-11-16-recent-promotion-register-pin-audit.md
?? analysis-notes/sessions/2026-11-19-register-initializer-return-matches.md
?? analysis-notes/sessions/2026-11-21-rescue-brief-fn8019508c.md
?? analysis-notes/sessions/2026-11-21-rescue-brief-fn801b49c8-focused.md
?? analysis-notes/sessions/2026-11-21-rescue-brief-group1-and-near-matches.md
?? analysis-notes/sessions/2026-11-21-rescue-brief-group2.md
?? analysis-notes/sessions/scene-effects-swoosh-batch1-attempt-01-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch1-attempt-01.md
?? analysis-notes/sessions/scene-effects-swoosh-batch1-attempt-02-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch1-attempt-02.md
?? analysis-notes/sessions/scene-effects-swoosh-batch1-attempt-03-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch1-attempt-03.md
?? analysis-notes/sessions/scene-effects-swoosh-batch2-attempt-01-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch2-attempt-01.md
?? analysis-notes/sessions/scene-effects-swoosh-batch2-attempt-02.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-01-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-01.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-02-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-02.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-03-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-03.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-04-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-04.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-05-diffs.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-05.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-06.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-09.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-10-12.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-24.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-25.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-26.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-latest-handoff.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-13.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-14.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-15.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-16.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-17.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-18.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-19-22-summary.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-19.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-20.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-21.md
?? analysis-notes/sessions/scene-effects-swoosh-batch3-probe-22.md
?? analysis-notes/sessions/scene-effects-swoosh-boundary-attempt-02.md
?? analysis-notes/sessions/scene-effects-swoosh-boundary-attempt-03.md
?? analysis-notes/sessions/scene-effects-swoosh-countbits-attempt-04.md
?? analysis-notes/sessions/scene-effects-swoosh-integration-link-blocker.md
?? analysis-notes/sessions/scene-effects-swoosh-link-ab-neon.md
?? analysis-notes/sessions/scene-effects-swoosh-neon-link-handoff.md
?? analysis-notes/sessions/scene-effects-swoosh-partial-link-neon.md
?? analysis-notes/sessions/scene-effects-swoosh-rtl-diagnostics-23.md
?? analysis-notes/runs/sessions-bundles/2026-11-26-scene-effects-swoosh-status.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch1.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt10.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt2.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt3.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt4.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt5.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt6.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt7.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt8.md
?? analysis-notes/sessions/scene-effects-swoosh-textgroup-batch2-attempt9.md
?? analysis-notes/sessions/small-28-blocked-summary-for-argon.md
?? analysis-notes/sessions/2026-11-15-small-55-blocked-findings.md
?? analysis-notes/sessions/2026-11-17-sol-largest-units-progress.md
?? analysis-notes/sessions/2026-11-17-strict-rodata-promotion-and-8019a1c0.md
?? analysis-notes/sessions/2026-11-15-subagent5-matches.md
?? analysis-notes/sessions/2026-11-15-tier2-blocked-findings.md
?? analysis-notes/sessions/2026-11-15-tier2-helpers-accessors-matches.md
?? analysis-notes/sessions/2026-11-15-tier3-medium-state-transitions-summary.md
?? analysis-notes/runs/sessions-bundles/2026-11-24-view-planes-and-rays-stub-bundle.md
?? analysis-notes/work/
?? bos688D.TMP.greg
?? bos6BC9.TMP.lreg
?? bosFEC6.TMP.lreg
?? fn_5D5B.TMP.greg
?? fn_5D5B.TMP.lreg
?? local-ai.md
?? src/game/text_group.cpp
?? t861510.TMP.greg
?? t861510.TMP.lreg
?? t861510.TMP.sched
?? tsw697F.TMP.greg
?? tsw697F.TMP.lreg
?? tswC2C5.TMP.greg
?? tswC2C5.TMP.lreg
?? tswC2C5.TMP.sched
?? tswEA33.TMP.greg
```
