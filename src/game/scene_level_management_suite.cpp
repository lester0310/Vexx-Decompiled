// Vexx (GJXP51) - Span 2: Scene and Level Management
// Range: 0x80044584 - 0x80052340 (56764 bytes, 227 functions)

class CGameControllers {
public:
    void DisableAllRumbles();
    void EnableAllRumbles();
};

class CHistories {
public:
    void StoreLastChangedHistoryDetails();
};

class CHostInfo {
public:
    void FileNameForInitialGameLoad();
};

class CLevel {
public:
    void AddCamera();
    void AddMicrophone();
    void BeginDeferredRender();
    void FinishPostRenderSpecialEffects();
    void FinishPostRenderSpecialEffectsAfterOverlays();
    void GetCurrentCameraMatrix();
    void GetPreCacheFileName();
    void GetWorldLimits();
    void RemoveCamera();
    void Render();
    void RenderAlphaTriangles();
    void RenderOverlays();
    void SetClock();
    void SetupActor();
    void SetupPostRenderSpecialEffects();
    void SetupProps();
    void UpdateIncrementalLoad();
};

class CLookAheadBuffer {
public:
    void CopyImpression();
};

class CTreeFileManager {
public:
    void Close();
    void Flush();
    void Read();
    void __ct();
};

extern "C" {
// 0x80044584 (88 bytes): fn_80044584
void fn_80044584() {
}
}

extern "C" {
// 0x800445DC (4 bytes): fn_800445DC
void fn_800445DC() {
}
}

extern "C" {
// 0x800445E0 (12 bytes): fn_800445E0
void fn_800445E0() {
}
}

extern "C" {
// 0x800445EC (44 bytes): fn_800445EC
void fn_800445EC() {
}
}

extern "C" {
// 0x80044618 (352 bytes): fn_80044618
void fn_80044618() {
}
}

extern "C" {
// 0x80044778 (56 bytes): fn_80044778
void fn_80044778() {
}
}

extern "C" {
// 0x800447B0 (44 bytes): fn_800447B0
void fn_800447B0() {
}
}

extern "C" {
// 0x800447DC (56 bytes): fn_800447DC
void fn_800447DC() {
}
}

extern "C" {
// 0x80044814 (12 bytes): fn_80044814
void fn_80044814() {
}
}

extern "C" {
// 0x80044820 (16 bytes): fn_80044820
void fn_80044820() {
}
}

extern "C" {
// 0x80044830 (56 bytes): fn_80044830
void fn_80044830() {
}
}

extern "C" {
// 0x80044868 (56 bytes): fn_80044868
void fn_80044868() {
}
}

extern "C" {
// 0x800448A0 (12 bytes): fn_800448A0
void fn_800448A0() {
}
}

extern "C" {
// 0x800448AC (16 bytes): fn_800448AC
void fn_800448AC() {
}
}

// 0x800448BC (12 bytes): CGameControllers::EnableAllRumbles
void CGameControllers::EnableAllRumbles() {
}

// 0x800448C8 (16 bytes): CGameControllers::DisableAllRumbles
void CGameControllers::DisableAllRumbles() {
}

extern "C" {
// 0x800448D8 (84 bytes): fn_800448D8
void fn_800448D8() {
}
}

extern "C" {
// 0x8004492C (84 bytes): fn_8004492C
void fn_8004492C() {
}
}

extern "C" {
// 0x80044980 (84 bytes): fn_80044980
void fn_80044980() {
}
}

extern "C" {
// 0x800449D4 (64 bytes): fn_800449D4
void fn_800449D4() {
}
}

extern "C" {
// 0x80044A14 (56 bytes): fn_80044A14
void fn_80044A14() {
}
}

extern "C" {
// 0x80044A4C (216 bytes): fn_80044A4C
void fn_80044A4C() {
}
}

extern "C" {
// 0x80044B24 (52 bytes): fn_80044B24
void fn_80044B24() {
}
}

extern "C" {
// 0x80044B58 (16 bytes): fn_80044B58
void fn_80044B58() {
}
}

extern "C" {
// 0x80044B68 (104 bytes): fn_80044B68
void fn_80044B68() {
}
}

extern "C" {
// 0x80044BD0 (88 bytes): fn_80044BD0
void fn_80044BD0() {
}
}

// 0x80044C28 (60 bytes): CHostInfo::FileNameForInitialGameLoad
void CHostInfo::FileNameForInitialGameLoad() {
}

extern "C" {
// 0x80044C64 (24 bytes): fn_80044C64
void fn_80044C64() {
}
}

extern "C" {
// 0x80044C7C (160 bytes): fn_80044C7C
void fn_80044C7C() {
}
}

extern "C" {
// 0x80044D1C (8 bytes): fn_80044D1C
void fn_80044D1C() {
}
}

// 0x80044D24 (380 bytes): CTreeFileManager::__ct
void CTreeFileManager::__ct() {
}

extern "C" {
// 0x80044EA0 (568 bytes): fn_80044EA0
void fn_80044EA0() {
}
}

extern "C" {
// 0x800450D8 (360 bytes): UnmountTree__16CTreeFileManagerFPCc
void UnmountTree__16CTreeFileManagerFPCc() {
}
}

extern "C" {
// 0x80045240 (448 bytes): fn_80045240
void fn_80045240() {
}
}

extern "C" {
// 0x80045400 (284 bytes): fn_80045400
void fn_80045400() {
}
}

// 0x8004551C (808 bytes): CTreeFileManager::Read
void CTreeFileManager::Read() {
}

extern "C" {
// 0x80045844 (104 bytes): fn_80045844
void fn_80045844() {
}
}

extern "C" {
// 0x800458AC (304 bytes): fn_800458AC
void fn_800458AC() {
}
}

extern "C" {
// 0x800459DC (12 bytes): SetFileExistsBehavior__16CTreeFileManagerFb
void SetFileExistsBehavior__16CTreeFileManagerFb() {
}
}

extern "C" {
// 0x800459E8 (100 bytes): fn_800459E8
void fn_800459E8() {
}
}

extern "C" {
// 0x80045A4C (100 bytes): fn_80045A4C
void fn_80045A4C() {
}
}

// 0x80045AB0 (212 bytes): CTreeFileManager::Close
void CTreeFileManager::Close() {
}

extern "C" {
// 0x80045B84 (176 bytes): fn_80045B84
void fn_80045B84() {
}
}

// 0x80045C34 (52 bytes): CTreeFileManager::Flush
void CTreeFileManager::Flush() {
}

extern "C" {
// 0x80045C68 (108 bytes): fn_80045C68
void fn_80045C68() {
}
}

extern "C" {
// 0x80045CD4 (8 bytes): fn_80045CD4
void fn_80045CD4() {
}
}

extern "C" {
// 0x80045CDC (8 bytes): fn_80045CDC
void fn_80045CDC() {
}
}

extern "C" {
// 0x80045CE4 (8 bytes): fn_80045CE4
void fn_80045CE4() {
}
}

extern "C" {
// 0x80045CEC (132 bytes): fn_80045CEC
void fn_80045CEC() {
}
}

extern "C" {
// 0x80045D70 (48 bytes): fn_80045D70
void fn_80045D70() {
}
}

extern "C" {
// 0x80045DA0 (48 bytes): fn_80045DA0
void fn_80045DA0() {
}
}

extern "C" {
// 0x80045DD0 (176 bytes): CleanFileName__16CTreeFileManagerFPCcPc
void CleanFileName__16CTreeFileManagerFPCcPc() {
}
}

// 0x80045E80 (124 bytes): CLookAheadBuffer::CopyImpression
void CLookAheadBuffer::CopyImpression() {
}

extern "C" {
// 0x80045EFC (496 bytes): fn_80045EFC
void fn_80045EFC() {
}
}

extern "C" {
// 0x800460EC (552 bytes): fn_800460EC
void fn_800460EC() {
}
}

extern "C" {
// 0x80046314 (748 bytes): fn_80046314
void fn_80046314() {
}
}

extern "C" {
// 0x80046600 (284 bytes): fn_80046600
void fn_80046600() {
}
}

extern "C" {
// 0x8004671C (148 bytes): fn_8004671C
void fn_8004671C() {
}
}

extern "C" {
// 0x800467B0 (464 bytes): fn_800467B0
void fn_800467B0() {
}
}

extern "C" {
// 0x80046980 (28 bytes): __ct__12CHistoryItemFv
void __ct__12CHistoryItemFv() {
}
}

extern "C" {
// 0x8004699C (20 bytes): fn_8004699C
void fn_8004699C() {
}
}

extern "C" {
// 0x800469B0 (172 bytes): fn_800469B0
void fn_800469B0() {
}
}

extern "C" {
// 0x80046A5C (56 bytes): fn_80046A5C
void fn_80046A5C() {
}
}

extern "C" {
// 0x80046A94 (56 bytes): fn_80046A94
void fn_80046A94() {
}
}

extern "C" {
// 0x80046ACC (84 bytes): fn_80046ACC
void fn_80046ACC() {
}
}

extern "C" {
// 0x80046B20 (64 bytes): fn_80046B20
void fn_80046B20() {
}
}

extern "C" {
// 0x80046B60 (84 bytes): fn_80046B60
void fn_80046B60() {
}
}

extern "C" {
// 0x80046BB4 (24 bytes): fn_80046BB4
void fn_80046BB4() {
}
}

extern "C" {
// 0x80046BCC (92 bytes): fn_80046BCC
void fn_80046BCC() {
}
}

extern "C" {
// 0x80046C28 (76 bytes): fn_80046C28
void fn_80046C28() {
}
}

extern "C" {
// 0x80046C74 (120 bytes): fn_80046C74
void fn_80046C74() {
}
}

extern "C" {
// 0x80046CEC (140 bytes): fn_80046CEC
void fn_80046CEC() {
}
}

extern "C" {
// 0x80046D78 (152 bytes): fn_80046D78
void fn_80046D78() {
}
}

extern "C" {
// 0x80046E10 (176 bytes): FindHistoryItem__10CHistoriesCFPCcUs
void FindHistoryItem__10CHistoriesCFPCcUs() {
}
}

extern "C" {
// 0x80046EC0 (120 bytes): fn_80046EC0
void fn_80046EC0() {
}
}

// 0x80046F38 (8 bytes): CHistories::StoreLastChangedHistoryDetails
void CHistories::StoreLastChangedHistoryDetails() {
}

extern "C" {
// 0x80046F40 (64 bytes): fn_80046F40
void fn_80046F40() {
}
}

extern "C" {
// 0x80046F80 (520 bytes): fn_80046F80
void fn_80046F80() {
}
}

extern "C" {
// 0x80047188 (2176 bytes): fn_80047188
void fn_80047188() {
}
}

// 0x80047A08 (320 bytes): CLevel::GetPreCacheFileName
void CLevel::GetPreCacheFileName() {
}

extern "C" {
// 0x80047B48 (348 bytes): LoadPreCacheFiles__6CLevelFv
void LoadPreCacheFiles__6CLevelFv() {
}
}

extern "C" {
// 0x80047CA4 (748 bytes): Load__6CLevelFPCc
void Load__6CLevelFPCc() {
}
}

extern "C" {
// 0x80047F90 (428 bytes): fn_80047F90
void fn_80047F90() {
}
}

extern "C" {
// 0x8004813C (476 bytes): LoadVisibilityInfo__6CLevelFPCc
void LoadVisibilityInfo__6CLevelFPCc() {
}
}

extern "C" {
// 0x80048318 (604 bytes): AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor
void AddActorInstancesFromFile__6CLevelFR15CTextFileParserPC6CActor() {
}
}

extern "C" {
// 0x80048574 (536 bytes): AddActorInstances__6CLevelFPCcPC6CActor
void AddActorInstances__6CLevelFPCcPC6CActor() {
}
}

extern "C" {
// 0x8004878C (308 bytes): fn_8004878C
void fn_8004878C() {
}
}

extern "C" {
// 0x800488C0 (256 bytes): fn_800488C0
void fn_800488C0() {
}
}

extern "C" {
// 0x800489C0 (212 bytes): fn_800489C0
void fn_800489C0() {
}
}

extern "C" {
// 0x80048A94 (704 bytes): fn_80048A94
void fn_80048A94() {
}
}

extern "C" {
// 0x80048D54 (1448 bytes): fn_80048D54
void fn_80048D54() {
}
}

extern "C" {
// 0x800492FC (1928 bytes): ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor
void ParseNextActor__6CLevelFR15CTextFileParserPCcPC6CActor() {
}
}

extern "C" {
// 0x80049A84 (972 bytes): AddActor__6CLevelFP6CActorP6CActor
void AddActor__6CLevelFP6CActorP6CActor() {
}
}

extern "C" {
// 0x80049E50 (248 bytes): AddChildren__6CLevelFP6CActor
void AddChildren__6CLevelFP6CActor() {
}
}

extern "C" {
// 0x80049F48 (684 bytes): RemoveActor__6CLevelFP6CActor
void RemoveActor__6CLevelFP6CActor() {
}
}

extern "C" {
// 0x8004A1F4 (244 bytes): CreateActor__6CLevelCFPCcPCc
void CreateActor__6CLevelCFPCcPCc() {
}
}

extern "C" {
// 0x8004A2E8 (300 bytes): fn_8004A2E8
void fn_8004A2E8() {
}
}

extern "C" {
// 0x8004A414 (448 bytes): fn_8004A414
void fn_8004A414() {
}
}

extern "C" {
// 0x8004A5D4 (284 bytes): fn_8004A5D4
void fn_8004A5D4() {
}
}

extern "C" {
// 0x8004A6F0 (384 bytes): fn_8004A6F0
void fn_8004A6F0() {
}
}

extern "C" {
// 0x8004A870 (300 bytes): fn_8004A870
void fn_8004A870() {
}
}

extern "C" {
// 0x8004A99C (348 bytes): fn_8004A99C
void fn_8004A99C() {
}
}

extern "C" {
// 0x8004AAF8 (348 bytes): fn_8004AAF8
void fn_8004AAF8() {
}
}

extern "C" {
// 0x8004AC54 (592 bytes): fn_8004AC54
void fn_8004AC54() {
}
}

extern "C" {
// 0x8004AEA4 (1004 bytes): fn_8004AEA4
void fn_8004AEA4() {
}
}

extern "C" {
// 0x8004B290 (592 bytes): fn_8004B290
void fn_8004B290() {
}
}

// 0x8004B4E0 (776 bytes): CLevel::Render
void CLevel::Render() {
}

extern "C" {
// 0x8004B7E8 (324 bytes): fn_8004B7E8
void fn_8004B7E8() {
}
}

extern "C" {
// 0x8004B92C (988 bytes): fn_8004B92C
void fn_8004B92C() {
}
}

extern "C" {
// 0x8004BD08 (344 bytes): fn_8004BD08
void fn_8004BD08() {
}
}

extern "C" {
// 0x8004BE60 (296 bytes): fn_8004BE60
void fn_8004BE60() {
}
}

extern "C" {
// 0x8004BF88 (732 bytes): fn_8004BF88
void fn_8004BF88() {
}
}

extern "C" {
// 0x8004C264 (312 bytes): fn_8004C264
void fn_8004C264() {
}
}

// 0x8004C39C (676 bytes): CLevel::RenderAlphaTriangles
void CLevel::RenderAlphaTriangles() {
}

// 0x8004C640 (400 bytes): CLevel::RenderOverlays
void CLevel::RenderOverlays() {
}

extern "C" {
// 0x8004C7D0 (464 bytes): fn_8004C7D0
void fn_8004C7D0() {
}
}

extern "C" {
// 0x8004C9A0 (1120 bytes): FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3
void FindClosestSolidCollision__6CLevelCFR10CCollisionRC6CActorRC7vector3() {
}
}

extern "C" {
// 0x8004CE00 (1080 bytes): fn_8004CE00
void fn_8004CE00() {
}
}

extern "C" {
// 0x8004D238 (1560 bytes): fn_8004D238
void fn_8004D238() {
}
}

extern "C" {
// 0x8004D850 (576 bytes): fn_8004D850
void fn_8004D850() {
}
}

extern "C" {
// 0x8004DA90 (412 bytes): fn_8004DA90
void fn_8004DA90() {
}
}

extern "C" {
// 0x8004DC2C (1488 bytes): fn_8004DC2C
void fn_8004DC2C() {
}
}

extern "C" {
// 0x8004E1FC (1028 bytes): HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse
void HandleMoveCollision__6CLevelFR6CActorR6CActorR10CCollisionR18CCollisionResponse() {
}
}

extern "C" {
// 0x8004E600 (716 bytes): FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f
void FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f() {
}
}

extern "C" {
// 0x8004E8CC (524 bytes): fn_8004E8CC
void fn_8004E8CC() {
}
}

extern "C" {
// 0x8004EAD8 (724 bytes): fn_8004EAD8
void fn_8004EAD8() {
}
}

extern "C" {
// 0x8004EDAC (632 bytes): fn_8004EDAC
void fn_8004EDAC() {
}
}

extern "C" {
// 0x8004F024 (528 bytes): fn_8004F024
void fn_8004F024() {
}
}

extern "C" {
// 0x8004F234 (456 bytes): fn_8004F234
void fn_8004F234() {
}
}

extern "C" {
// 0x8004F3FC (148 bytes): fn_8004F3FC
void fn_8004F3FC() {
}
}

extern "C" {
// 0x8004F490 (336 bytes): fn_8004F490
void fn_8004F490() {
}
}

extern "C" {
// 0x8004F5E0 (236 bytes): fn_8004F5E0
void fn_8004F5E0() {
}
}

extern "C" {
// 0x8004F6CC (640 bytes): fn_8004F6CC
void fn_8004F6CC() {
}
}

extern "C" {
// 0x8004F94C (184 bytes): fn_8004F94C
void fn_8004F94C() {
}
}

extern "C" {
// 0x8004FA04 (256 bytes): fn_8004FA04
void fn_8004FA04() {
}
}

extern "C" {
// 0x8004FB04 (560 bytes): fn_8004FB04
void fn_8004FB04() {
}
}

extern "C" {
// 0x8004FD34 (336 bytes): AddMenuMicrophone__6CLevelFv
void AddMenuMicrophone__6CLevelFv() {
}
}

extern "C" {
// 0x8004FE84 (816 bytes): fn_8004FE84
void fn_8004FE84() {
}
}

extern "C" {
// 0x800501B4 (180 bytes): fn_800501B4
void fn_800501B4() {
}
}

extern "C" {
// 0x80050268 (288 bytes): fn_80050268
void fn_80050268() {
}
}

extern "C" {
// 0x80050388 (252 bytes): fn_80050388
void fn_80050388() {
}
}

extern "C" {
// 0x80050484 (172 bytes): fn_80050484
void fn_80050484() {
}
}

extern "C" {
// 0x80050530 (240 bytes): fn_80050530
void fn_80050530() {
}
}

extern "C" {
// 0x80050620 (4 bytes): fn_80050620
void fn_80050620() {
}
}

extern "C" {
// 0x80050624 (8 bytes): FollowBehavior__13CJinxedCameraCFv
void FollowBehavior__13CJinxedCameraCFv() {
}
}

extern "C" {
// 0x8005062C (4 bytes): fn_8005062C
void fn_8005062C() {
}
}

extern "C" {
// 0x80050630 (12 bytes): XAxis__6CLevelFv
void XAxis__6CLevelFv() {
}
}

extern "C" {
// 0x8005063C (12 bytes): YAxis__6CLevelFv
void YAxis__6CLevelFv() {
}
}

extern "C" {
// 0x80050648 (12 bytes): ZAxis__6CLevelFv
void ZAxis__6CLevelFv() {
}
}

extern "C" {
// 0x80050654 (128 bytes): fn_80050654
void fn_80050654() {
}
}

extern "C" {
// 0x800506D4 (172 bytes): AddActorInstancesFromType__6CLevelFPCcPC6CActor
void AddActorInstancesFromType__6CLevelFPCcPC6CActor() {
}
}

extern "C" {
// 0x80050780 (80 bytes): fn_80050780
void fn_80050780() {
}
}

extern "C" {
// 0x800507D0 (80 bytes): fn_800507D0
void fn_800507D0() {
}
}

// 0x80050820 (140 bytes): CLevel::SetupProps
void CLevel::SetupProps() {
}

// 0x800508AC (4 bytes): CLevel::SetupActor
void CLevel::SetupActor() {
}

extern "C" {
// 0x800508B0 (144 bytes): fn_800508B0
void fn_800508B0() {
}
}

// 0x80050940 (88 bytes): CLevel::GetWorldLimits
void CLevel::GetWorldLimits() {
}

extern "C" {
// 0x80050998 (104 bytes): fn_80050998
void fn_80050998() {
}
}

extern "C" {
// 0x80050A00 (24 bytes): fn_80050A00
void fn_80050A00() {
}
}

extern "C" {
// 0x80050A18 (56 bytes): Camera__6CLevelCFi
void Camera__6CLevelCFi() {
}
}

// 0x80050A50 (96 bytes): CLevel::AddCamera
void CLevel::AddCamera() {
}

// 0x80050AB0 (104 bytes): CLevel::RemoveCamera
void CLevel::RemoveCamera() {
}

// 0x80050B18 (108 bytes): CLevel::AddMicrophone
void CLevel::AddMicrophone() {
}

extern "C" {
// 0x80050B84 (24 bytes): MicrophoneCount__6CLevelCFv
void MicrophoneCount__6CLevelCFv() {
}
}

extern "C" {
// 0x80050B9C (56 bytes): Microphone__6CLevelCFi
void Microphone__6CLevelCFi() {
}
}

extern "C" {
// 0x80050BD4 (104 bytes): fn_80050BD4
void fn_80050BD4() {
}
}

extern "C" {
// 0x80050C3C (108 bytes): fn_80050C3C
void fn_80050C3C() {
}
}

extern "C" {
// 0x80050CA8 (96 bytes): LoadActorTypes__6CLevelFPCc
void LoadActorTypes__6CLevelFPCc() {
}
}

extern "C" {
// 0x80050D08 (92 bytes): RemoveChildren__6CLevelFP6CActor
void RemoveChildren__6CLevelFP6CActor() {
}
}

extern "C" {
// 0x80050D64 (112 bytes): SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor
void SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor() {
}
}

extern "C" {
// 0x80050DD4 (132 bytes): SpawnActor__6CLevelFP6CActorP6CActor
void SpawnActor__6CLevelFP6CActorP6CActor() {
}
}

extern "C" {
// 0x80050E58 (168 bytes): CreateProp__6CLevelCFPCc
void CreateProp__6CLevelCFPCc() {
}
}

extern "C" {
// 0x80050F00 (84 bytes): CreateActor__6CLevelCFPCcPCcPCc
void CreateActor__6CLevelCFPCcPCcPCc() {
}
}

extern "C" {
// 0x80050F54 (44 bytes): EndActor__6CLevelFP6CActor
void EndActor__6CLevelFP6CActor() {
}
}

extern "C" {
// 0x80050F80 (16 bytes): fn_80050F80
void fn_80050F80() {
}
}

// 0x80050F90 (4 bytes): CLevel::UpdateIncrementalLoad
void CLevel::UpdateIncrementalLoad() {
}

extern "C" {
// 0x80050F94 (80 bytes): fn_80050F94
void fn_80050F94() {
}
}

extern "C" {
// 0x80050FE4 (64 bytes): fn_80050FE4
void fn_80050FE4() {
}
}

extern "C" {
// 0x80051024 (84 bytes): fn_80051024
void fn_80051024() {
}
}

extern "C" {
// 0x80051078 (36 bytes): fn_80051078
void fn_80051078() {
}
}

extern "C" {
// 0x8005109C (36 bytes): fn_8005109C
void fn_8005109C() {
}
}

extern "C" {
// 0x800510C0 (116 bytes): fn_800510C0
void fn_800510C0() {
}
}

extern "C" {
// 0x80051134 (180 bytes): fn_80051134
void fn_80051134() {
}
}

extern "C" {
// 0x800511E8 (100 bytes): fn_800511E8
void fn_800511E8() {
}
}

extern "C" {
// 0x8005124C (68 bytes): fn_8005124C
void fn_8005124C() {
}
}

extern "C" {
// 0x80051290 (152 bytes): fn_80051290
void fn_80051290() {
}
}

extern "C" {
// 0x80051328 (104 bytes): fn_80051328
void fn_80051328() {
}
}

extern "C" {
// 0x80051390 (120 bytes): fn_80051390
void fn_80051390() {
}
}

// 0x80051408 (40 bytes): CLevel::BeginDeferredRender
void CLevel::BeginDeferredRender() {
}

extern "C" {
// 0x80051430 (108 bytes): fn_80051430
void fn_80051430() {
}
}

extern "C" {
// 0x8005149C (68 bytes): fn_8005149C
void fn_8005149C() {
}
}

extern "C" {
// 0x800514E0 (68 bytes): fn_800514E0
void fn_800514E0() {
}
}

extern "C" {
// 0x80051524 (68 bytes): fn_80051524
void fn_80051524() {
}
}

extern "C" {
// 0x80051568 (112 bytes): fn_80051568
void fn_80051568() {
}
}

extern "C" {
// 0x800515D8 (4 bytes): fn_800515D8
void fn_800515D8() {
}
}

extern "C" {
// 0x800515DC (96 bytes): fn_800515DC
void fn_800515DC() {
}
}

extern "C" {
// 0x8005163C (132 bytes): fn_8005163C
void fn_8005163C() {
}
}

// 0x800516C0 (84 bytes): CLevel::SetupPostRenderSpecialEffects
void CLevel::SetupPostRenderSpecialEffects() {
}

// 0x80051714 (72 bytes): CLevel::FinishPostRenderSpecialEffects
void CLevel::FinishPostRenderSpecialEffects() {
}

// 0x8005175C (84 bytes): CLevel::FinishPostRenderSpecialEffectsAfterOverlays
void CLevel::FinishPostRenderSpecialEffectsAfterOverlays() {
}

// 0x800517B0 (72 bytes): CLevel::GetCurrentCameraMatrix
void CLevel::GetCurrentCameraMatrix() {
}

extern "C" {
// 0x800517F8 (60 bytes): fn_800517F8
void fn_800517F8() {
}
}

extern "C" {
// 0x80051834 (8 bytes): FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3
void FindClosestSolidCollisionOnScale__6CLevelCFR10CCollisionPC6CActorRC7vector3() {
}
}

extern "C" {
// 0x8005183C (104 bytes): FluidRegionContaining__6CLevelCFRC7vector3
void FluidRegionContaining__6CLevelCFRC7vector3() {
}
}

extern "C" {
// 0x800518A4 (116 bytes): fn_800518A4
void fn_800518A4() {
}
}

extern "C" {
// 0x80051918 (4 bytes): HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor
void HandleScaleCollisions__6CLevelFR6CActorRC7vector3iPC6CActor() {
}
}

extern "C" {
// 0x8005191C (296 bytes): fn_8005191C
void fn_8005191C() {
}
}

extern "C" {
// 0x80051A44 (296 bytes): fn_80051A44
void fn_80051A44() {
}
}

extern "C" {
// 0x80051B6C (308 bytes): fn_80051B6C
void fn_80051B6C() {
}
}

extern "C" {
// 0x80051CA0 (36 bytes): fn_80051CA0
void fn_80051CA0() {
}
}

extern "C" {
// 0x80051CC4 (92 bytes): fn_80051CC4
void fn_80051CC4() {
}
}

extern "C" {
// 0x80051D20 (156 bytes): fn_80051D20
void fn_80051D20() {
}
}

extern "C" {
// 0x80051DBC (24 bytes): PlayerCount__6CLevelCFv
void PlayerCount__6CLevelCFv() {
}
}

extern "C" {
// 0x80051DD4 (56 bytes): Player__6CLevelCFi
void Player__6CLevelCFi() {
}
}

extern "C" {
// 0x80051E0C (80 bytes): fn_80051E0C
void fn_80051E0C() {
}
}

extern "C" {
// 0x80051E5C (88 bytes): SetDeity__6CLevelFP6CDeity
void SetDeity__6CLevelFP6CDeity() {
}
}

extern "C" {
// 0x80051EB4 (160 bytes): fn_80051EB4
void fn_80051EB4() {
}
}

extern "C" {
// 0x80051F54 (52 bytes): fn_80051F54
void fn_80051F54() {
}
}

extern "C" {
// 0x80051F88 (16 bytes): fn_80051F88
void fn_80051F88() {
}
}

// 0x80051F98 (56 bytes): CLevel::SetClock
void CLevel::SetClock() {
}

extern "C" {
// 0x80051FD0 (132 bytes): fn_80051FD0
void fn_80051FD0() {
}
}

extern "C" {
// 0x80052054 (76 bytes): fn_80052054
void fn_80052054() {
}
}

extern "C" {
// 0x800520A0 (44 bytes): fn_800520A0
void fn_800520A0() {
}
}

extern "C" {
// 0x800520CC (68 bytes): fn_800520CC
void fn_800520CC() {
}
}

extern "C" {
// 0x80052110 (244 bytes): AddFragment__6CLevelFP6CActorPCcPCci
void AddFragment__6CLevelFP6CActorPCcPCci() {
}
}

extern "C" {
// 0x80052204 (48 bytes): fn_80052204
void fn_80052204() {
}
}

extern "C" {
// 0x80052234 (268 bytes): fn_80052234
void fn_80052234() {
}
}
