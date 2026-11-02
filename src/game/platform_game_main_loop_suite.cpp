// Vexx (GJXP51) - Span 4: CGame Main Loop and System Runtime
// Range: 0x80030B14 - 0x8004448C (80248 bytes, 359 functions)

class CGame {
public:
    void MoveLevelToStandby();
    void InitializeFileSystem();
    void UpdateFakeJoystickInputs();
    void PushLevel();
    void PopLevel();
    void ScreenWidth();
    void ScreenHeight();
    void ResetHistories();
    void HasPendingLevels();
    void InitializeLoadingScreen();
    void UpdateLoadingScreen();
    void RenderLoadingScreen();
    void SetLanguage();
};

class CActor {
public:
    void HandleSpawnedParticle();
};

class CPortalManager {
public:
    void Initialize();
};

class CShadowManager {
public:
    void IsCollectingShadows();
};

extern "C" {
// 0x80030B14 (56 bytes): fn_80030B14
void fn_80030B14() {
}
}

extern "C" {
// 0x80030B4C (20 bytes): fn_80030B4C
void fn_80030B4C() {
}
}

extern "C" {
// 0x80030B60 (76 bytes): fn_80030B60
void fn_80030B60() {
}
}

extern "C" {
// 0x80030BAC (12 bytes): fn_80030BAC
void fn_80030BAC() {
}
}

extern "C" {
// 0x80030BB8 (592 bytes): fn_80030BB8
void fn_80030BB8() {
}
}

extern "C" {
// 0x80030E08 (104 bytes): fn_80030E08
void fn_80030E08() {
}
}

extern "C" {
// 0x80030E70 (284 bytes): fn_80030E70
void fn_80030E70() {
}
}

extern "C" {
// 0x80030F8C (560 bytes): fn_80030F8C
void fn_80030F8C() {
}
}

extern "C" {
// 0x800311BC (80 bytes): fn_800311BC
void fn_800311BC() {
}
}

extern "C" {
// 0x8003120C (172 bytes): fn_8003120C
void fn_8003120C() {
}
}

extern "C" {
// 0x800312B8 (252 bytes): fn_800312B8
void fn_800312B8() {
}
}

extern "C" {
// 0x800313B4 (124 bytes): fn_800313B4
void fn_800313B4() {
}
}

extern "C" {
// 0x80031430 (16 bytes): fn_80031430
void fn_80031430() {
}
}

extern "C" {
// 0x80031440 (112 bytes): fn_80031440
void fn_80031440() {
}
}

extern "C" {
// 0x800314B0 (108 bytes): fn_800314B0
void fn_800314B0() {
}
}

extern "C" {
// 0x8003151C (8 bytes): fn_8003151C
void fn_8003151C() {
}
}

extern "C" {
// 0x80031524 (8 bytes): fn_80031524
void fn_80031524() {
}
}

extern "C" {
// 0x8003152C (8 bytes): fn_8003152C
void fn_8003152C() {
}
}

extern "C" {
// 0x80031534 (8 bytes): fn_80031534
void fn_80031534() {
}
}

extern "C" {
// 0x8003153C (444 bytes): fn_8003153C
void fn_8003153C() {
}
}

extern "C" {
// 0x800316F8 (216 bytes): fn_800316F8
void fn_800316F8() {
}
}

extern "C" {
// 0x800317D0 (20 bytes): fn_800317D0
void fn_800317D0() {
}
}

extern "C" {
// 0x800317E4 (48 bytes): fn_800317E4
void fn_800317E4() {
}
}

extern "C" {
// 0x80031814 (52 bytes): fn_80031814
void fn_80031814() {
}
}

extern "C" {
// 0x80031848 (52 bytes): fn_80031848
void fn_80031848() {
}
}

extern "C" {
// 0x8003187C (48 bytes): fn_8003187C
void fn_8003187C() {
}
}

extern "C" {
// 0x800318AC (48 bytes): fn_800318AC
void fn_800318AC() {
}
}

extern "C" {
// 0x800318DC (56 bytes): fn_800318DC
void fn_800318DC() {
}
}

extern "C" {
// 0x80031914 (16 bytes): fn_80031914
void fn_80031914() {
}
}

extern "C" {
// 0x80031924 (20 bytes): fn_80031924
void fn_80031924() {
}
}

extern "C" {
// 0x80031938 (204 bytes): fn_80031938
void fn_80031938() {
}
}

extern "C" {
// 0x80031A04 (56 bytes): fn_80031A04
void fn_80031A04() {
}
}

extern "C" {
// 0x80031A3C (40 bytes): fn_80031A3C
void fn_80031A3C() {
}
}

extern "C" {
// 0x80031A64 (36 bytes): fn_80031A64
void fn_80031A64() {
}
}

extern "C" {
// 0x80031A88 (172 bytes): fn_80031A88
void fn_80031A88() {
}
}

extern "C" {
// 0x80031B34 (24 bytes): fn_80031B34
void fn_80031B34() {
}
}

extern "C" {
// 0x80031B4C (152 bytes): fn_80031B4C
void fn_80031B4C() {
}
}

extern "C" {
// 0x80031BE4 (352 bytes): fn_80031BE4
void fn_80031BE4() {
}
}

extern "C" {
// 0x80031D44 (244 bytes): fn_80031D44
void fn_80031D44() {
}
}

extern "C" {
// 0x80031E38 (292 bytes): fn_80031E38
void fn_80031E38() {
}
}

extern "C" {
// 0x80031F5C (296 bytes): fn_80031F5C
void fn_80031F5C() {
}
}

extern "C" {
// 0x80032084 (8 bytes): fn_80032084
void fn_80032084() {
}
}

extern "C" {
// 0x8003208C (8 bytes): fn_8003208C
void fn_8003208C() {
}
}

extern "C" {
// 0x80032094 (92 bytes): fn_80032094
void fn_80032094() {
}
}

extern "C" {
// 0x800320F0 (12 bytes): fn_800320F0
void fn_800320F0() {
}
}

extern "C" {
// 0x800320FC (128 bytes): fn_800320FC
void fn_800320FC() {
}
}

extern "C" {
// 0x8003217C (216 bytes): fn_8003217C
void fn_8003217C() {
}
}

extern "C" {
// 0x80032254 (8 bytes): fn_80032254
void fn_80032254() {
}
}

extern "C" {
// 0x8003225C (36 bytes): fn_8003225C
void fn_8003225C() {
}
}

extern "C" {
// 0x80032280 (680 bytes): fn_80032280
void fn_80032280() {
}
}

extern "C" {
// 0x80032528 (132 bytes): fn_80032528
void fn_80032528() {
}
}

extern "C" {
// 0x800325AC (72 bytes): fn_800325AC
void fn_800325AC() {
}
}

extern "C" {
// 0x800325F4 (128 bytes): fn_800325F4
void fn_800325F4() {
}
}

extern "C" {
// 0x80032674 (300 bytes): fn_80032674
void fn_80032674() {
}
}

extern "C" {
// 0x800327A0 (28 bytes): fn_800327A0
void fn_800327A0() {
}
}

extern "C" {
// 0x800327BC (512 bytes): fn_800327BC
void fn_800327BC() {
}
}

extern "C" {
// 0x800329BC (88 bytes): fn_800329BC
void fn_800329BC() {
}
}

extern "C" {
// 0x80032A14 (20 bytes): fn_80032A14
void fn_80032A14() {
}
}

extern "C" {
// 0x80032A28 (20 bytes): fn_80032A28
void fn_80032A28() {
}
}

extern "C" {
// 0x80032A3C (36 bytes): fn_80032A3C
void fn_80032A3C() {
}
}

extern "C" {
// 0x80032A60 (28 bytes): fn_80032A60
void fn_80032A60() {
}
}

extern "C" {
// 0x80032A7C (20 bytes): fn_80032A7C
void fn_80032A7C() {
}
}

extern "C" {
// 0x80032A90 (116 bytes): fn_80032A90
void fn_80032A90() {
}
}

extern "C" {
// 0x80032B04 (728 bytes): fn_80032B04
void fn_80032B04() {
}
}

extern "C" {
// 0x80032DDC (136 bytes): fn_80032DDC
void fn_80032DDC() {
}
}

extern "C" {
// 0x80032E64 (136 bytes): fn_80032E64
void fn_80032E64() {
}
}

extern "C" {
// 0x80032EEC (836 bytes): fn_80032EEC
void fn_80032EEC() {
}
}

extern "C" {
// 0x80033230 (80 bytes): fn_80033230
void fn_80033230() {
}
}

extern "C" {
// 0x80033280 (24 bytes): fn_80033280
void fn_80033280() {
}
}

extern "C" {
// 0x80033298 (60 bytes): fn_80033298
void fn_80033298() {
}
}

extern "C" {
// 0x800332D4 (108 bytes): fn_800332D4
void fn_800332D4() {
}
}

extern "C" {
// 0x80033340 (128 bytes): fn_80033340
void fn_80033340() {
}
}

extern "C" {
// 0x800333C0 (128 bytes): fn_800333C0
void fn_800333C0() {
}
}

extern "C" {
// 0x80033440 (24 bytes): fn_80033440
void fn_80033440() {
}
}

extern "C" {
// 0x80033458 (288 bytes): fn_80033458
void fn_80033458() {
}
}

extern "C" {
// 0x80033578 (132 bytes): fn_80033578
void fn_80033578() {
}
}

extern "C" {
// 0x800335FC (112 bytes): thunk_FUN_80033600
void thunk_FUN_80033600() {
}
}

extern "C" {
// 0x8003366C (72 bytes): fn_8003366C
void fn_8003366C() {
}
}

extern "C" {
// 0x800336B4 (632 bytes): fn_800336B4
void fn_800336B4() {
}
}

extern "C" {
// 0x8003392C (48 bytes): fn_8003392C
void fn_8003392C() {
}
}

extern "C" {
// 0x8003395C (244 bytes): fn_8003395C
void fn_8003395C() {
}
}

extern "C" {
// 0x80033A50 (664 bytes): fn_80033A50
void fn_80033A50() {
}
}

extern "C" {
// 0x80033CE8 (32 bytes): fn_80033CE8
void fn_80033CE8() {
}
}

extern "C" {
// 0x80033D08 (96 bytes): fn_80033D08
void fn_80033D08() {
}
}

extern "C" {
// 0x80033D68 (280 bytes): fn_80033D68
void fn_80033D68() {
}
}

extern "C" {
// 0x80033E80 (308 bytes): fn_80033E80
void fn_80033E80() {
}
}

extern "C" {
// 0x80033FB4 (92 bytes): fn_80033FB4
void fn_80033FB4() {
}
}

extern "C" {
// 0x80034010 (92 bytes): fn_80034010
void fn_80034010() {
}
}

extern "C" {
// 0x8003406C (776 bytes): fn_8003406C
void fn_8003406C() {
}
}

extern "C" {
// 0x80034374 (36 bytes): fn_80034374
void fn_80034374() {
}
}

extern "C" {
// 0x80034398 (36 bytes): fn_80034398
void fn_80034398() {
}
}

extern "C" {
// 0x800343BC (16 bytes): fn_800343BC
void fn_800343BC() {
}
}

extern "C" {
// 0x800343CC (128 bytes): fn_800343CC
void fn_800343CC() {
}
}

extern "C" {
// 0x8003444C (164 bytes): fn_8003444C
void fn_8003444C() {
}
}

extern "C" {
// 0x800344F0 (108 bytes): fn_800344F0
void fn_800344F0() {
}
}

extern "C" {
// 0x8003455C (132 bytes): fn_8003455C
void fn_8003455C() {
}
}

extern "C" {
// 0x800345E0 (172 bytes): fn_800345E0
void fn_800345E0() {
}
}

extern "C" {
// 0x8003468C (32 bytes): fn_8003468C
void fn_8003468C() {
}
}

extern "C" {
// 0x800346AC (100 bytes): fn_800346AC
void fn_800346AC() {
}
}

extern "C" {
// 0x80034710 (296 bytes): fn_80034710
void fn_80034710() {
}
}

extern "C" {
// 0x80034838 (16 bytes): fn_80034838
void fn_80034838() {
}
}

extern "C" {
// 0x80034848 (12 bytes): fn_80034848
void fn_80034848() {
}
}

extern "C" {
// 0x80034854 (64 bytes): fn_80034854
void fn_80034854() {
}
}

extern "C" {
// 0x80034894 (64 bytes): fn_80034894
void fn_80034894() {
}
}

extern "C" {
// 0x800348D4 (104 bytes): fn_800348D4
void fn_800348D4() {
}
}

extern "C" {
// 0x8003493C (60 bytes): fn_8003493C
void fn_8003493C() {
}
}

extern "C" {
// 0x80034978 (448 bytes): fn_80034978
void fn_80034978() {
}
}

extern "C" {
// 0x80034B38 (512 bytes): fn_80034B38
void fn_80034B38() {
}
}

extern "C" {
// 0x80034D38 (48 bytes): fn_80034D38
void fn_80034D38() {
}
}

extern "C" {
// 0x80034D68 (444 bytes): fn_80034D68
void fn_80034D68() {
}
}

extern "C" {
// 0x80034F24 (648 bytes): fn_80034F24
void fn_80034F24() {
}
}

extern "C" {
// 0x800351AC (368 bytes): fn_800351AC
void fn_800351AC() {
}
}

extern "C" {
// 0x8003531C (236 bytes): fn_8003531C
void fn_8003531C() {
}
}

extern "C" {
// 0x80035408 (260 bytes): fn_80035408
void fn_80035408() {
}
}

extern "C" {
// 0x8003550C (24 bytes): x_GetTimerTicks__Fv
void x_GetTimerTicks__Fv() {
}
}

extern "C" {
// 0x80035524 (8 bytes): fn_80035524
void fn_80035524() {
}
}

extern "C" {
// 0x8003552C (100 bytes): fn_8003552C
void fn_8003552C() {
}
}

extern "C" {
// 0x80035590 (32 bytes): fn_80035590
void fn_80035590() {
}
}

extern "C" {
// 0x800355B0 (84 bytes): Exit
void Exit() {
}
}

extern "C" {
// 0x80035604 (32 bytes): _Exit
void _Exit() {
}
}

extern "C" {
// 0x80035624 (112 bytes): fn_80035624
void fn_80035624() {
}
}

extern "C" {
// 0x80035694 (44 bytes): fn_80035694
void fn_80035694() {
}
}

extern "C" {
// 0x800356C0 (20 bytes): fn_800356C0
void fn_800356C0() {
}
}

extern "C" {
// 0x800356D4 (12 bytes): fn_800356D4
void fn_800356D4() {
}
}

extern "C" {
// 0x800356E0 (448 bytes): fn_800356E0
void fn_800356E0() {
}
}

extern "C" {
// 0x800358A0 (420 bytes): fn_800358A0
void fn_800358A0() {
}
}

extern "C" {
// 0x80035A44 (196 bytes): fn_80035A44
void fn_80035A44() {
}
}

extern "C" {
// 0x80035B08 (192 bytes): fn_80035B08
void fn_80035B08() {
}
}

extern "C" {
// 0x80035BC8 (216 bytes): fn_80035BC8
void fn_80035BC8() {
}
}

extern "C" {
// 0x80035CA0 (812 bytes): fn_80035CA0
void fn_80035CA0() {
}
}

extern "C" {
// 0x80035FCC (308 bytes): fn_80035FCC
void fn_80035FCC() {
}
}

extern "C" {
// 0x80036100 (256 bytes): fn_80036100
void fn_80036100() {
}
}

extern "C" {
// 0x80036200 (260 bytes): fn_80036200
void fn_80036200() {
}
}

extern "C" {
// 0x80036304 (528 bytes): fn_80036304
void fn_80036304() {
}
}

extern "C" {
// 0x80036514 (940 bytes): fn_80036514
void fn_80036514() {
}
}

extern "C" {
// 0x800368C0 (184 bytes): fn_800368C0
void fn_800368C0() {
}
}

extern "C" {
// 0x80036978 (164 bytes): fn_80036978
void fn_80036978() {
}
}

extern "C" {
// 0x80036A1C (96 bytes): fn_80036A1C
void fn_80036A1C() {
}
}

extern "C" {
// 0x80036A7C (372 bytes): fn_80036A7C
void fn_80036A7C() {
}
}

extern "C" {
// 0x80036BF0 (372 bytes): fn_80036BF0
void fn_80036BF0() {
}
}

extern "C" {
// 0x80036D64 (1016 bytes): fn_80036D64
void fn_80036D64() {
}
}

extern "C" {
// 0x8003715C (116 bytes): fn_8003715C
void fn_8003715C() {
}
}

extern "C" {
// 0x800371D0 (404 bytes): fn_800371D0
void fn_800371D0() {
}
}

extern "C" {
// 0x80037364 (96 bytes): fn_80037364
void fn_80037364() {
}
}

extern "C" {
// 0x800373C4 (84 bytes): fn_800373C4
void fn_800373C4() {
}
}

extern "C" {
// 0x80037418 (124 bytes): fn_80037418
void fn_80037418() {
}
}

extern "C" {
// 0x80037494 (32 bytes): fn_80037494
void fn_80037494() {
}
}

extern "C" {
// 0x800374B4 (60 bytes): fn_800374B4
void fn_800374B4() {
}
}

extern "C" {
// 0x800374F0 (764 bytes): fn_800374F0
void fn_800374F0() {
}
}

extern "C" {
// 0x800377EC (836 bytes): fn_800377EC
void fn_800377EC() {
}
}

extern "C" {
// 0x80037B30 (152 bytes): fn_80037B30
void fn_80037B30() {
}
}

extern "C" {
// 0x80037BC8 (204 bytes): fn_80037BC8
void fn_80037BC8() {
}
}

extern "C" {
// 0x80037C94 (244 bytes): fn_80037C94
void fn_80037C94() {
}
}

extern "C" {
// 0x80037D88 (164 bytes): fn_80037D88
void fn_80037D88() {
}
}

extern "C" {
// 0x80037E2C (524 bytes): fn_80037E2C
void fn_80037E2C() {
}
}

extern "C" {
// 0x80038038 (124 bytes): fn_80038038
void fn_80038038() {
}
}

extern "C" {
// 0x800380B4 (20 bytes): fn_800380B4
void fn_800380B4() {
}
}

extern "C" {
// 0x800380C8 (16 bytes): fn_800380C8
void fn_800380C8() {
}
}

extern "C" {
// 0x800380D8 (108 bytes): fn_800380D8
void fn_800380D8() {
}
}

extern "C" {
// 0x80038144 (156 bytes): fn_80038144
void fn_80038144() {
}
}

extern "C" {
// 0x800381E0 (108 bytes): fn_800381E0
void fn_800381E0() {
}
}

extern "C" {
// 0x8003824C (212 bytes): fn_8003824C
void fn_8003824C() {
}
}

extern "C" {
// 0x80038320 (196 bytes): fn_80038320
void fn_80038320() {
}
}

extern "C" {
// 0x800383E4 (140 bytes): fn_800383E4
void fn_800383E4() {
}
}

extern "C" {
// 0x80038470 (364 bytes): fn_80038470
void fn_80038470() {
}
}

extern "C" {
// 0x800385DC (664 bytes): fn_800385DC
void fn_800385DC() {
}
}

extern "C" {
// 0x80038874 (452 bytes): fn_80038874
void fn_80038874() {
}
}

extern "C" {
// 0x80038A38 (316 bytes): fn_80038A38
void fn_80038A38() {
}
}

extern "C" {
// 0x80038B74 (228 bytes): fn_80038B74
void fn_80038B74() {
}
}

extern "C" {
// 0x80038C58 (36 bytes): fn_80038C58
void fn_80038C58() {
}
}

extern "C" {
// 0x80038C7C (552 bytes): fn_80038C7C
void fn_80038C7C() {
}
}

extern "C" {
// 0x80038EA4 (144 bytes): fn_80038EA4
void fn_80038EA4() {
}
}

extern "C" {
// 0x80038F34 (504 bytes): fn_80038F34
void fn_80038F34() {
}
}

extern "C" {
// 0x8003912C (1144 bytes): fn_8003912C
void fn_8003912C() {
}
}

extern "C" {
// 0x800395A4 (84 bytes): fn_800395A4
void fn_800395A4() {
}
}

extern "C" {
// 0x800395F8 (724 bytes): fn_800395F8
void fn_800395F8() {
}
}

extern "C" {
// 0x800398CC (416 bytes): fn_800398CC
void fn_800398CC() {
}
}

extern "C" {
// 0x80039A6C (1948 bytes): fn_80039A6C
void fn_80039A6C() {
}
}

extern "C" {
// 0x8003A208 (284 bytes): fn_8003A208
void fn_8003A208() {
}
}

extern "C" {
// 0x8003A324 (108 bytes): fn_8003A324
void fn_8003A324() {
}
}

extern "C" {
// 0x8003A390 (124 bytes): fn_8003A390
void fn_8003A390() {
}
}

extern "C" {
// 0x8003A40C (8 bytes): fn_8003A40C
void fn_8003A40C() {
}
}

extern "C" {
// 0x8003A414 (104 bytes): fn_8003A414
void fn_8003A414() {
}
}

extern "C" {
// 0x8003A47C (168 bytes): fn_8003A47C
void fn_8003A47C() {
}
}

extern "C" {
// 0x8003A524 (152 bytes): fn_8003A524
void fn_8003A524() {
}
}

extern "C" {
// 0x8003A5BC (124 bytes): fn_8003A5BC
void fn_8003A5BC() {
}
}

extern "C" {
// 0x8003A638 (28 bytes): fn_8003A638
void fn_8003A638() {
}
}

extern "C" {
// 0x8003A654 (216 bytes): x_sprintf__FPcPCce
void x_sprintf__FPcPCce() {
}
}

extern "C" {
// 0x8003A72C (92 bytes): fn_8003A72C
void fn_8003A72C() {
}
}

extern "C" {
// 0x8003A788 (76 bytes): fn_8003A788
void fn_8003A788() {
}
}

extern "C" {
// 0x8003A7D4 (124 bytes): fn_8003A7D4
void fn_8003A7D4() {
}
}

extern "C" {
// 0x8003A850 (1152 bytes): fn_8003A850
void fn_8003A850() {
}
}

extern "C" {
// 0x8003ACD0 (56 bytes): x_vsprintf_pointer
void x_vsprintf_pointer() {
}
}

extern "C" {
// 0x8003AD08 (4976 bytes): x_vsprintf__FPcPCcPc
void x_vsprintf__FPcPCcPc() {
}
}

extern "C" {
// 0x8003C078 (52 bytes): fn_8003C078
void fn_8003C078() {
}
}

extern "C" {
// 0x8003C0AC (92 bytes): fn_8003C0AC
void fn_8003C0AC() {
}
}

extern "C" {
// 0x8003C108 (192 bytes): fn_8003C108
void fn_8003C108() {
}
}

extern "C" {
// 0x8003C1C8 (144 bytes): fn_8003C1C8
void fn_8003C1C8() {
}
}

extern "C" {
// 0x8003C258 (164 bytes): fn_8003C258
void fn_8003C258() {
}
}

extern "C" {
// 0x8003C2FC (236 bytes): fn_8003C2FC
void fn_8003C2FC() {
}
}

extern "C" {
// 0x8003C3E8 (148 bytes): fn_8003C3E8
void fn_8003C3E8() {
}
}

extern "C" {
// 0x8003C47C (108 bytes): fn_8003C47C
void fn_8003C47C() {
}
}

extern "C" {
// 0x8003C4E8 (204 bytes): fn_8003C4E8
void fn_8003C4E8() {
}
}

extern "C" {
// 0x8003C5B4 (12 bytes): fn_8003C5B4
void fn_8003C5B4() {
}
}

extern "C" {
// 0x8003C5C0 (36 bytes): fn_8003C5C0
void fn_8003C5C0() {
}
}

extern "C" {
// 0x8003C5E4 (84 bytes): fn_8003C5E4
void fn_8003C5E4() {
}
}

extern "C" {
// 0x8003C638 (168 bytes): fn_8003C638
void fn_8003C638() {
}
}

extern "C" {
// 0x8003C6E0 (908 bytes): fn_8003C6E0
void fn_8003C6E0() {
}
}

extern "C" {
// 0x8003CA6C (300 bytes): fn_8003CA6C
void fn_8003CA6C() {
}
}

extern "C" {
// 0x8003CB98 (364 bytes): fn_8003CB98
void fn_8003CB98() {
}
}

extern "C" {
// 0x8003CD04 (220 bytes): fn_8003CD04
void fn_8003CD04() {
}
}

extern "C" {
// 0x8003CDE0 (128 bytes): fn_8003CDE0
void fn_8003CDE0() {
}
}

extern "C" {
// 0x8003CE60 (656 bytes): fn_8003CE60
void fn_8003CE60() {
}
}

extern "C" {
// 0x8003D0F0 (232 bytes): fn_8003D0F0
void fn_8003D0F0() {
}
}

extern "C" {
// 0x8003D1D8 (172 bytes): fn_8003D1D8
void fn_8003D1D8() {
}
}

extern "C" {
// 0x8003D284 (548 bytes): fn_8003D284
void fn_8003D284() {
}
}

extern "C" {
// 0x8003D4A8 (848 bytes): fn_8003D4A8
void fn_8003D4A8() {
}
}

extern "C" {
// 0x8003D7F8 (36 bytes): fn_8003D7F8
void fn_8003D7F8() {
}
}

extern "C" {
// 0x8003D81C (2188 bytes): fn_8003D81C
void fn_8003D81C() {
}
}

extern "C" {
// 0x8003E0A8 (216 bytes): fn_8003E0A8
void fn_8003E0A8() {
}
}

extern "C" {
// 0x8003E180 (284 bytes): fn_8003E180
void fn_8003E180() {
}
}

extern "C" {
// 0x8003E29C (52 bytes): fn_8003E29C
void fn_8003E29C() {
}
}

extern "C" {
// 0x8003E2D0 (144 bytes): fn_8003E2D0
void fn_8003E2D0() {
}
}

extern "C" {
// 0x8003E360 (52 bytes): fn_8003E360
void fn_8003E360() {
}
}

extern "C" {
// 0x8003E394 (64 bytes): fn_8003E394
void fn_8003E394() {
}
}

extern "C" {
// 0x8003E3D4 (64 bytes): fn_8003E3D4
void fn_8003E3D4() {
}
}

extern "C" {
// 0x8003E414 (1424 bytes): fn_8003E414
void fn_8003E414() {
}
}

extern "C" {
// 0x8003E9A4 (92 bytes): __floatdidf
void __floatdidf() {
}
}

extern "C" {
// 0x8003EA00 (64 bytes): fn_8003EA00
void fn_8003EA00() {
}
}

extern "C" {
// 0x8003EA40 (1348 bytes): fn_8003EA40
void fn_8003EA40() {
}
}

extern "C" {
// 0x8003EF84 (1304 bytes): fn_8003EF84
void fn_8003EF84() {
}
}

extern "C" {
// 0x8003F49C (1224 bytes): fn_8003F49C
void fn_8003F49C() {
}
}

extern "C" {
// 0x8003F964 (356 bytes): fn_8003F964
void fn_8003F964() {
}
}

extern "C" {
// 0x8003FAC8 (696 bytes): QuagMain__FiPPc
void QuagMain__FiPPc() {
}
}

extern "C" {
// 0x8003FD80 (100 bytes): fn_8003FD80
void fn_8003FD80() {
}
}

extern "C" {
// 0x8003FDE4 (32 bytes): fn_8003FDE4
void fn_8003FDE4() {
}
}

extern "C" {
// 0x8003FE04 (44 bytes): fn_8003FE04
void fn_8003FE04() {
}
}

extern "C" {
// 0x8003FE30 (44 bytes): fn_8003FE30
void fn_8003FE30() {
}
}

extern "C" {
// 0x8003FE5C (872 bytes): fn_8003FE5C
void fn_8003FE5C() {
}
}

extern "C" {
// 0x800401C4 (636 bytes): fn_800401C4
void fn_800401C4() {
}
}

extern "C" {
// 0x80040440 (412 bytes): fn_80040440
void fn_80040440() {
}
}

extern "C" {
// 0x800405DC (348 bytes): fn_800405DC
void fn_800405DC() {
}
}

extern "C" {
// 0x80040738 (312 bytes): fn_80040738
void fn_80040738() {
}
}

extern "C" {
// 0x80040870 (1012 bytes): fn_80040870
void fn_80040870() {
}
}

extern "C" {
// 0x80040C64 (1656 bytes): fn_80040C64
void fn_80040C64() {
}
}

extern "C" {
// 0x800412DC (496 bytes): fn_800412DC
void fn_800412DC() {
}
}

extern "C" {
// 0x800414CC (236 bytes): fn_800414CC
void fn_800414CC() {
}
}

extern "C" {
// 0x800415B8 (264 bytes): fn_800415B8
void fn_800415B8() {
}
}

extern "C" {
// 0x800416C0 (312 bytes): fn_800416C0
void fn_800416C0() {
}
}

extern "C" {
// 0x800417F8 (952 bytes): fn_800417F8
void fn_800417F8() {
}
}

extern "C" {
// 0x80041BB0 (548 bytes): fn_80041BB0
void fn_80041BB0() {
}
}

extern "C" {
// 0x80041DD4 (548 bytes): fn_80041DD4
void fn_80041DD4() {
}
}

extern "C" {
// 0x80041FF8 (344 bytes): fn_80041FF8
void fn_80041FF8() {
}
}

extern "C" {
// 0x80042150 (396 bytes): fn_80042150
void fn_80042150() {
}
}

extern "C" {
// 0x800422DC (552 bytes): GetDataFileName__5CGameCFPCcPc
void GetDataFileName__5CGameCFPCcPc() {
}
}

extern "C" {
// 0x80042504 (256 bytes): fn_80042504
void fn_80042504() {
}
}

extern "C" {
// 0x80042604 (232 bytes): fn_80042604
void fn_80042604() {
}
}

extern "C" {
// 0x800426EC (272 bytes): FindLevelByFileName__5CGameCFPCc
void FindLevelByFileName__5CGameCFPCc() {
}
}

extern "C" {
// 0x800427FC (436 bytes): fn_800427FC
void fn_800427FC() {
}
}

extern "C" {
// 0x800429B0 (152 bytes): fn_800429B0
void fn_800429B0() {
}
}

extern "C" {
// 0x80042A48 (8 bytes): fn_80042A48
void fn_80042A48() {
}
}

extern "C" {
// 0x80042A50 (76 bytes): LogWarning__5CGameFPCce
void LogWarning__5CGameFPCce() {
}
}

extern "C" {
// 0x80042A9C (76 bytes): ReportSeriousError__5CGameFPCce
void ReportSeriousError__5CGameFPCce() {
}
}

extern "C" {
// 0x80042AE8 (76 bytes): NarrateLink__5CGameFP6CActorPCce
void NarrateLink__5CGameFP6CActorPCce() {
}
}

extern "C" {
// 0x80042B34 (8 bytes): fn_80042B34
void fn_80042B34() {
}
}

extern "C" {
// 0x80042B3C (8 bytes): fn_80042B3C
void fn_80042B3C() {
}
}

extern "C" {
// 0x80042B44 (152 bytes): fn_80042B44
void fn_80042B44() {
}
}

extern "C" {
// 0x80042BDC (220 bytes): fn_80042BDC
void fn_80042BDC() {
}
}

extern "C" {
// 0x80042CB8 (172 bytes): fn_80042CB8
void fn_80042CB8() {
}
}

extern "C" {
// 0x80042D64 (224 bytes): fn_80042D64
void fn_80042D64() {
}
}

// 0x80042E44 (104 bytes): CGame::MoveLevelToStandby
void CGame::MoveLevelToStandby() {
}

extern "C" {
// 0x80042EAC (8 bytes): fn_80042EAC
void fn_80042EAC() {
}
}

extern "C" {
// 0x80042EB4 (72 bytes): __ct__Q25CGame18CLevelCreationInfoFv
void __ct__Q25CGame18CLevelCreationInfoFv() {
}
}

extern "C" {
// 0x80042EFC (192 bytes): PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo() {
}
}

extern "C" {
// 0x80042FBC (36 bytes): fn_80042FBC
void fn_80042FBC() {
}
}

// 0x80042FE0 (4 bytes): CActor::HandleSpawnedParticle
void CActor::HandleSpawnedParticle() {
}

extern "C" {
// 0x80042FE4 (4 bytes): fn_80042FE4
void fn_80042FE4() {
}
}

// 0x80042FE8 (4 bytes): CPortalManager::Initialize
void CPortalManager::Initialize() {
}

// 0x80042FEC (92 bytes): CGame::InitializeFileSystem
void CGame::InitializeFileSystem() {
}

extern "C" {
// 0x80043048 (204 bytes): fn_80043048
void fn_80043048() {
}
}

extern "C" {
// 0x80043114 (76 bytes): fn_80043114
void fn_80043114() {
}
}

extern "C" {
// 0x80043160 (76 bytes): fn_80043160
void fn_80043160() {
}
}

// 0x800431AC (4 bytes): CGame::UpdateFakeJoystickInputs
void CGame::UpdateFakeJoystickInputs() {
}

extern "C" {
// 0x800431B0 (4 bytes): VRAM_NewVramChain
void VRAM_NewVramChain() {
}
}

extern "C" {
// 0x800431B4 (8 bytes): fn_800431B4
void fn_800431B4() {
}
}

extern "C" {
// 0x800431BC (8 bytes): fn_800431BC
void fn_800431BC() {
}
}

extern "C" {
// 0x800431C4 (136 bytes): fn_800431C4
void fn_800431C4() {
}
}

extern "C" {
// 0x8004324C (52 bytes): DataFileName__5CGameCFPCc
void DataFileName__5CGameCFPCc() {
}
}

extern "C" {
// 0x80043280 (72 bytes): MakeDataFileName__5CGameCFPCc
void MakeDataFileName__5CGameCFPCc() {
}
}

extern "C" {
// 0x800432C8 (100 bytes): ChangeToDataFileName__5CGameCFRQ25x_std6string
void ChangeToDataFileName__5CGameCFRQ25x_std6string() {
}
}

// 0x8004332C (172 bytes): CGame::PushLevel
void CGame::PushLevel() {
}

extern "C" {
// 0x800433D8 (4 bytes): fn_800433D8
void fn_800433D8() {
}
}

// 0x800433DC (60 bytes): CGame::PopLevel
void CGame::PopLevel() {
}

extern "C" {
// 0x80043418 (120 bytes): fn_80043418
void fn_80043418() {
}
}

extern "C" {
// 0x80043490 (44 bytes): fn_80043490
void fn_80043490() {
}
}

extern "C" {
// 0x800434BC (132 bytes): fn_800434BC
void fn_800434BC() {
}
}

extern "C" {
// 0x80043540 (4 bytes): fn_80043540
void fn_80043540() {
}
}

extern "C" {
// 0x80043544 (36 bytes): fn_80043544
void fn_80043544() {
}
}

extern "C" {
// 0x80043568 (36 bytes): fn_80043568
void fn_80043568() {
}
}

extern "C" {
// 0x8004358C (36 bytes): fn_8004358C
void fn_8004358C() {
}
}

extern "C" {
// 0x800435B0 (4 bytes): fn_800435B0
void fn_800435B0() {
}
}

extern "C" {
// 0x800435B4 (56 bytes): fn_800435B4
void fn_800435B4() {
}
}

extern "C" {
// 0x800435EC (40 bytes): fn_800435EC
void fn_800435EC() {
}
}

extern "C" {
// 0x80043614 (80 bytes): fn_80043614
void fn_80043614() {
}
}

extern "C" {
// 0x80043664 (240 bytes): CreateActor__5CGameFP6CLevelPCcPCcPCc
void CreateActor__5CGameFP6CLevelPCcPCcPCc() {
}
}

extern "C" {
// 0x80043754 (120 bytes): NormalizePath__5CGameFRQ25x_std6string
void NormalizePath__5CGameFRQ25x_std6string() {
}
}

extern "C" {
// 0x800437CC (124 bytes): fn_800437CC
void fn_800437CC() {
}
}

extern "C" {
// 0x80043848 (12 bytes): fn_80043848
void fn_80043848() {
}
}

// 0x80043854 (44 bytes): CGame::ScreenWidth
void CGame::ScreenWidth() {
}

// 0x80043880 (44 bytes): CGame::ScreenHeight
void CGame::ScreenHeight() {
}

extern "C" {
// 0x800438AC (196 bytes): fn_800438AC
void fn_800438AC() {
}
}

extern "C" {
// 0x80043970 (184 bytes): fn_80043970
void fn_80043970() {
}
}

extern "C" {
// 0x80043A28 (40 bytes): fn_80043A28
void fn_80043A28() {
}
}

extern "C" {
// 0x80043A50 (40 bytes): fn_80043A50
void fn_80043A50() {
}
}

extern "C" {
// 0x80043A78 (40 bytes): fn_80043A78
void fn_80043A78() {
}
}

extern "C" {
// 0x80043AA0 (40 bytes): fn_80043AA0
void fn_80043AA0() {
}
}

extern "C" {
// 0x80043AC8 (40 bytes): fn_80043AC8
void fn_80043AC8() {
}
}

extern "C" {
// 0x80043AF0 (108 bytes): fn_80043AF0
void fn_80043AF0() {
}
}

// 0x80043B5C (60 bytes): CGame::ResetHistories
void CGame::ResetHistories() {
}

extern "C" {
// 0x80043B98 (4 bytes): fn_80043B98
void fn_80043B98() {
}
}

extern "C" {
// 0x80043B9C (140 bytes): fn_80043B9C
void fn_80043B9C() {
}
}

extern "C" {
// 0x80043C28 (160 bytes): fn_80043C28
void fn_80043C28() {
}
}

extern "C" {
// 0x80043CC8 (68 bytes): fn_80043CC8
void fn_80043CC8() {
}
}

extern "C" {
// 0x80043D0C (72 bytes): fn_80043D0C
void fn_80043D0C() {
}
}

extern "C" {
// 0x80043D54 (260 bytes): fn_80043D54
void fn_80043D54() {
}
}

extern "C" {
// 0x80043E58 (256 bytes): fn_80043E58
void fn_80043E58() {
}
}

extern "C" {
// 0x80043F58 (140 bytes): TriggerAllUniversalSoundLinks__5CGameFv
void TriggerAllUniversalSoundLinks__5CGameFv() {
}
}

extern "C" {
// 0x80043FE4 (8 bytes): fn_80043FE4
void fn_80043FE4() {
}
}

extern "C" {
// 0x80043FEC (216 bytes): fn_80043FEC
void fn_80043FEC() {
}
}

extern "C" {
// 0x800440C4 (36 bytes): fn_800440C4
void fn_800440C4() {
}
}

// 0x800440E8 (28 bytes): CGame::HasPendingLevels
void CGame::HasPendingLevels() {
}

extern "C" {
// 0x80044104 (28 bytes): fn_80044104
void fn_80044104() {
}
}

extern "C" {
// 0x80044120 (44 bytes): fn_80044120
void fn_80044120() {
}
}

extern "C" {
// 0x8004414C (4 bytes): fn_8004414C
void fn_8004414C() {
}
}

extern "C" {
// 0x80044150 (4 bytes): fn_80044150
void fn_80044150() {
}
}

extern "C" {
// 0x80044154 (4 bytes): fn_80044154
void fn_80044154() {
}
}

extern "C" {
// 0x80044158 (4 bytes): fn_80044158
void fn_80044158() {
}
}

extern "C" {
// 0x8004415C (4 bytes): fn_8004415C
void fn_8004415C() {
}
}

extern "C" {
// 0x80044160 (4 bytes): fn_80044160
void fn_80044160() {
}
}

extern "C" {
// 0x80044164 (4 bytes): fn_80044164
void fn_80044164() {
}
}

extern "C" {
// 0x80044168 (4 bytes): fn_80044168
void fn_80044168() {
}
}

// 0x8004416C (12 bytes): CGame::InitializeLoadingScreen
void CGame::InitializeLoadingScreen() {
}

// 0x80044178 (4 bytes): CGame::UpdateLoadingScreen
void CGame::UpdateLoadingScreen() {
}

// 0x8004417C (4 bytes): CGame::RenderLoadingScreen
void CGame::RenderLoadingScreen() {
}

extern "C" {
// 0x80044180 (12 bytes): fn_80044180
void fn_80044180() {
}
}

// 0x8004418C (84 bytes): CGame::SetLanguage
void CGame::SetLanguage() {
}

extern "C" {
// 0x800441E0 (8 bytes): fn_800441E0
void fn_800441E0() {
}
}

extern "C" {
// 0x800441E8 (4 bytes): fn_800441E8
void fn_800441E8() {
}
}

extern "C" {
// 0x800441EC (176 bytes): fn_800441EC
void fn_800441EC() {
}
}

extern "C" {
// 0x8004429C (8 bytes): fn_8004429C
void fn_8004429C() {
}
}

// 0x800442A4 (8 bytes): CShadowManager::IsCollectingShadows
void CShadowManager::IsCollectingShadows() {
}

extern "C" {
// 0x800442AC (36 bytes): fn_800442AC
void fn_800442AC() {
}
}

extern "C" {
// 0x800442D0 (8 bytes): fn_800442D0
void fn_800442D0() {
}
}

extern "C" {
// 0x800442D8 (24 bytes): fn_800442D8
void fn_800442D8() {
}
}

extern "C" {
// 0x800442F0 (64 bytes): fn_800442F0
void fn_800442F0() {
}
}

extern "C" {
// 0x80044330 (220 bytes): fn_80044330
void fn_80044330() {
}
}

extern "C" {
// 0x8004440C (8 bytes): fn_8004440C
void fn_8004440C() {
}
}

extern "C" {
// 0x80044414 (116 bytes): fn_80044414
void fn_80044414() {
}
}

extern "C" {
// 0x80044488 (4 bytes): fn_80044488
void fn_80044488() {
}
}
