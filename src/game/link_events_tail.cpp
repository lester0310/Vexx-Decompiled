// Vexx (GJXP51) - link events, last part of scene_particles_link_events_suite: 0x8006AFA8 - 0x8006C578.
// Owns .rodata 0x8026068C-0x802606B4.
// The original source file continues into the next suite (its other inline functions are there).

#include "game/particles_tail_types.hpp"

// The strings of this file stand between those of the other link events (scene_particles_link_events_suite.cpp and link_events_part2.cpp
// are parts of the same original file), so they are read through their labels.
extern "C" {
extern const char lbl_8025D550[];   // "F"
extern const char lbl_8025D574[];   // "Remove"
extern const char lbl_8025D57C[];   // "You must not remove a portal from a level: %s"
extern const char lbl_8025D5C0[];   // "Introduce from %s"
extern const char lbl_8025D5D4[];   // "Start timer: %6.3fS"
extern const char lbl_8025D5E8[];   // "Stop timer"
extern const char lbl_8025D6E4[];   // "Hide event has 'continue with pending events' flag - this is no longer supported."
extern const char lbl_8025D738[];   // "Unhide"
extern const char lbl_8025D740[];   // "Hide"
extern const char lbl_8025D748[];   // "Visible on"
extern const char lbl_8025D754[];   // "Visible off"
extern const char lbl_8025D760[];   // "Collision on"
extern const char lbl_8025D770[];   // "Collision off"
extern const char lbl_8025D780[];   // "On"
extern const char lbl_8025D784[];   // "Off"
extern const char lbl_8025D788[];   // "Reset"
extern const char lbl_8025D790[];   // "Play animation %i"
extern const char lbl_8025D7A4[];   // "Animation"
}

extern "C" {
extern CGame* _g_Game;
extern char* m_EmptyData__Q25x_std6string;
extern int m_TotalSoundEvents__21CLinkEventToPlaySound[2];

void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __dl__19CGameClassAllocatorPv(void*);
void Delete__Q25x_std6stringFv(LinkString*);
void clear__Q25x_std6stringFv(LinkString*);
void __as__Q25x_std6stringFRCQ25x_std6string(LinkString*, const LinkString*);
int x_stricmp__FPCcT0(const char*, const char*);

void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int Value__10CHistoriesFUi(void* histories, unsigned int id);                                        // CHistories::Value
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, unsigned int id, int value, int mode, int, int notify, CLevel*); // CGame::SetHistoryItem
void AddToHistoryItem__5CGameFUiiiP6CLevel(CGame*, unsigned int id, int value, int notify, CLevel*);                // CGame::AddToHistoryItem
CLevel* FindLevelByFileName__5CGameCFPCc(CGame*, const char*);

int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
int ParseProperty__10CLinkEventFR15CTextFileParser(void* event, CTextFileParser*); // CLinkEvent::ParseProperty
void __ct__10CLinkEventFv(void* event);                  // CLinkEvent::CLinkEvent
void __dt__10CLinkEventFv(void* event, int flags);       // CLinkEvent::~CLinkEvent
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(void* item, CTextFileParser*, const char* fileKey, const char* itemKey); // CHistoryItem::ParseProperty

void SetActive__6CActorFi(CActor*, int);
void SetRendered__6CActorFi(CActor*, int);
void SetCollides__6CActorFi(CActor*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3*);
void SetHideTime__6CActorFf(CActor*, float seconds); // hides the actor
void SetTimer__6CActorFf(CActor*, float seconds); // CActor::SetTimer
void SendMessageTo__6CActorFP6CActoriPCvPCv(CActor*, CActor*, int, void*, void*);
void SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(CActor*, int, int, int, int, int, float, float);

void* FindByNickName__15CLevelFragmentsFPCc(void* fragments, const char* name); // CLevelFragments::FindByNickName
void SetUpdated__14CLevelFragmentFi(void* fragment, int);
void SetRendered__14CLevelFragmentFi(void* fragment, int);
void fn_80052A14(void* fragment);
void Unload__14CLevelFragmentFv(void* fragment); // CLevelFragment::Unload
void SetIsAlive__9CParticleFi(void*, int);
void KillButWaitForChildren__9CParticleFv(void*);
extern const CProperty m_MemberProperties__24CLinkEventToCallFunction, m_MemberProperties__15CTimerLinkEvent, m_MemberProperties__20CLinkEventToActivate;
extern const char __vt__24CLinkEventToChangeCamera[], __vt__21CLinkEventToPlaySound[], __vt__25CLinkEventToPlayAnimation[], __vt__17CLinkEventToReset[], __vt__23CLinkEventToTurnOnOrOff[], lbl_802A9A58[], lbl_802A9A88[],
    __vt__20CLinkEventToActivate[], __vt__15CTimerLinkEvent[], __vt__28CLinkEventToStartOrStopTimer[], __vt__21CLinkEventToIntroduce[], __vt__19CLinkEventToDestroy[], lbl_802A9BD8[], __vt__16CWidgetLinkEvent[];
}

// Allocation and constructor entry points used by the link factories below.
extern "C" {
void* __ct__14CTextLinkEventFv(void* memory);
void* __ct__22CLinkEventToChangeModeFv(void* memory);
void* __ct__23CLinkEventToTriggerNameFv(void* memory);
void* __ct__31CLinkEventToSetShadowParametersFv(void* memory);
void* __ct__26CLinkEventToDisplayMessageFv(void* memory);
void* __ct__22CLinkEventToChangeMeshFPCc(void* memory, int);
void* __ct__25CLinkEventToChangeCounterFv(void* memory);
void* __ct__23CInstanceValueLinkEventFv(void* memory);
void* __ct__27CLinkEventToChangeTimeOfDayFv(void* memory);
void* __ct__17CLinkEventToMergeFv(void* memory);
void* __ct__27CLinkEventToConnectChannelsFv(void* memory);
void* __ct__30CLinkEventToDisconnectChannelsFv(void* memory);
void* __ct__18CLinkEventToAttachFv(void* memory);
void* __ct__25CLinkEventToChangeChannelFv(void* memory);
void* __ct__22CLinkEventToSpawnActorFv(void* memory);
void* __ct__26CLinkEventToBounceParticleFv(void* memory);
void* __ct__23CLinkEventToShakeScreenFv(void* memory);
void* __ct__18CLinkEventToRumbleFv(void* memory);
void* __ct__27CLinkEventToActivateRumblesFv(void* memory);
void* __ct__18CLinkEventToDamageFv(void* memory);
void* __ct__23CLinkEventToFlashScreenFv(void* memory);
void* __ct__24CLinkEventToForceImpulseFv(void* memory);
void* __ct__23CLinkEventToSetHotPointFv(void* memory);
void* __ct__25CLinkEventToChangeTextureFv(void* memory);
void* __ct__21CCopyHistoryLinkEventFv(void* memory);
void* fn_8006E2D4(void* memory);
void* fn_8006E3B0(void* memory);
void* __ct__18CLinkEventToFingerFv(void* memory);
void* __ct__18CLinkEventToNotifyFv(void* memory);
void* __ct__22CLinkEventToChangePathFv(void* memory);
void* __ct__16CPortalLinkEventFv(void* memory);
void* __ct__23CLinkEventToChangeLevelFv(void* memory);
void* __ct__20CActorGroupLinkEventFv(void* memory);
void* __ct__18CTimeWarpLinkEventFv(void* memory);
void* __ct__28CLinkEventToChangeControllerFv(void* memory);
void* __ct__15CFocusLinkEventFv(void* memory);
void* __ct__16CLinkEventToMoveFv(void* memory);
void* __ct__16CLinkEventToTurnFv(void* memory);
void* __ct__24CPublicSettingsLinkEventFv(void* memory);
void* __ct__18CMaterialLinkEventFv(void* memory);
void* __ct__21CLinkEventToChangeFogFv(void* memory);
void* __ct__24CLinkEventToProcessSoundFv(void* memory);
void* __ct__33CLinkEventToChangeSoundPropertiesFv(void* memory);
void* __ct__29CLinkEventToChangeKeySequenceFv(void* memory);
void* __ct__33CLinkEventRegisterToSpringManagerFv(void* memory);
void* __ct__21CVideoStreamLinkEventFv(void* memory);
void* __ct__20CCalculatorLinkEventFv(void* memory);
void* __ct__18CVelocityLinkEventFv(void* memory);
void* __ct__28CWidgetSubstitutionLinkEventFv(void* memory);
void* __ct__20CMemoryUnitLinkEventFv(void* memory);
void* __ct__18CLanguageLinkEventFv(void* memory);
void* __ct__24CLinkEventToSetSoundModeFv(void* memory);
void* __ct__25CLinkEventMorphExpressionFv(void* memory);
void* fn_800707DC(void* memory);
void* __ct__21CLinkEventToPlaySoundFv(void* memory);
void* __ct__25CLinkEventToSpawnParticleFv(void* memory);
void* __ct__16CWidgetLinkEventFv(void* memory);
}

struct CLinkEventToActivate;
struct CLinkEventToChangeCollisionData;
struct CLinkEventToChangeVisibilityData;
struct CLinkEventToPlayAnimation;
struct CLinkEventToStartOrStopTimer;
struct CLinkEventToTurnOnOrOff;
struct CTimerLinkEvent;

extern "C" {
CLinkEvent* __ct__17CLinkEventToResetFv(CLinkEvent*);
CLinkEventToPlayAnimation* __ct__25CLinkEventToPlayAnimationFi(CLinkEventToPlayAnimation*, int);
CTimerLinkEvent* __ct__15CTimerLinkEventFv(CTimerLinkEvent*);
}

struct CLinkEventToChangeCamera;
extern "C" CLinkEventToChangeCamera* __ct__24CLinkEventToChangeCameraFv(CLinkEventToChangeCamera*); // CLinkEventToChangeCamera::CLinkEventToChangeCamera

extern "C" {
// 0x8006AFA8 (48 bytes): fn_8006AFA8
void fn_8006AFA8(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        m_TotalSoundEvents__21CLinkEventToPlaySound[0] = 0;
        m_TotalSoundEvents__21CLinkEventToPlaySound[1] = 0;
    }
}
}

extern "C" {
// 0x8006AFD8 (68 bytes): fn_8006AFD8
void* fn_8006AFD8() {
    char* event = static_cast<char*>(__nw__19CGameClassAllocatorUi(0x30));
    __ct__10CLinkEventFv(event);
    *reinterpret_cast<const void**>(event + 0x28) = __vt__19CLinkEventToDestroy;
    return event;
}
}

extern "C" {
// 0x8006B01C (68 bytes): fn_8006B01C
void* fn_8006B01C() {
    char* event = static_cast<char*>(__nw__19CGameClassAllocatorUi(0x2C));
    __ct__10CLinkEventFv(event);
    *reinterpret_cast<const void**>(event + 0x28) = __vt__21CLinkEventToIntroduce;
    return event;
}
}

extern "C" {
// 0x8006B060 (40 bytes): fn_8006B060
void* fn_8006B060() {
    return __ct__14CTextLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B088 (40 bytes): fn_8006B088
void* fn_8006B088() {
    return __ct__15CTimerLinkEventFv(static_cast<CTimerLinkEvent*>(__nw__19CGameClassAllocatorUi(0x34)));
}
}

extern "C" {
// 0x8006B0B0 (40 bytes): fn_8006B0B0
void* fn_8006B0B0() {
    return __ct__17CLinkEventToResetFv(static_cast<CLinkEvent*>(__nw__19CGameClassAllocatorUi(0x2C)));
}
}

extern "C" {
// 0x8006B0D8 (44 bytes): fn_8006B0D8
void* fn_8006B0D8() {
    return __ct__25CLinkEventToPlayAnimationFi(static_cast<CLinkEventToPlayAnimation*>(__nw__19CGameClassAllocatorUi(0x30)), -1);
}
}

extern "C" {
// 0x8006B104 (40 bytes): fn_8006B104
void* fn_8006B104() {
    return __ct__21CLinkEventToPlaySoundFv(__nw__19CGameClassAllocatorUi(0x8C));
}
}

extern "C" {
// 0x8006B12C (40 bytes): fn_8006B12C
void* fn_8006B12C() {
    return __ct__22CLinkEventToChangeModeFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B154 (40 bytes): fn_8006B154
void* fn_8006B154() {
    return __ct__23CLinkEventToTriggerNameFv(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B17C (40 bytes): fn_8006B17C
void* fn_8006B17C() {
    return __ct__31CLinkEventToSetShadowParametersFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B1A4 (40 bytes): fn_8006B1A4
void* fn_8006B1A4() {
    return __ct__26CLinkEventToDisplayMessageFv(__nw__19CGameClassAllocatorUi(0x4C));
}
}

extern "C" {
// 0x8006B1CC (44 bytes): fn_8006B1CC
void* fn_8006B1CC() {
    return __ct__22CLinkEventToChangeMeshFPCc(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8006B1F8 (40 bytes): fn_8006B1F8
void* fn_8006B1F8() {
    return __ct__25CLinkEventToChangeCounterFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B220 (40 bytes): fn_8006B220
void* fn_8006B220() {
    return __ct__23CInstanceValueLinkEventFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B248 (40 bytes): fn_8006B248
void* fn_8006B248() {
    return __ct__27CLinkEventToChangeTimeOfDayFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B270 (40 bytes): fn_8006B270
void* fn_8006B270() {
    return __ct__17CLinkEventToMergeFv(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B298 (40 bytes): fn_8006B298
void* fn_8006B298() {
    return __ct__27CLinkEventToConnectChannelsFv(__nw__19CGameClassAllocatorUi(0xB8));
}
}

extern "C" {
// 0x8006B2C0 (40 bytes): fn_8006B2C0
void* fn_8006B2C0() {
    return __ct__30CLinkEventToDisconnectChannelsFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B2E8 (40 bytes): fn_8006B2E8
void* fn_8006B2E8() {
    return __ct__18CLinkEventToAttachFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B310 (40 bytes): fn_8006B310
void* fn_8006B310() {
    return __ct__25CLinkEventToChangeChannelFv(__nw__19CGameClassAllocatorUi(0x60));
}
}

extern "C" {
// 0x8006B338 (40 bytes): fn_8006B338
void* fn_8006B338() {
    return __ct__22CLinkEventToSpawnActorFv(__nw__19CGameClassAllocatorUi(0x68));
}
}

extern "C" {
// 0x8006B360 (40 bytes): fn_8006B360
void* fn_8006B360() {
    return __ct__25CLinkEventToSpawnParticleFv(__nw__19CGameClassAllocatorUi(0x74));
}
}

extern "C" {
// 0x8006B388 (40 bytes): fn_8006B388
void* fn_8006B388() {
    return __ct__26CLinkEventToBounceParticleFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B3B0 (40 bytes): fn_8006B3B0
void* fn_8006B3B0() {
    return __ct__23CLinkEventToShakeScreenFv(__nw__19CGameClassAllocatorUi(0x54));
}
}

extern "C" {
// 0x8006B3D8 (40 bytes): fn_8006B3D8
void* fn_8006B3D8() {
    return __ct__18CLinkEventToRumbleFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B400 (40 bytes): fn_8006B400
void* fn_8006B400() {
    return __ct__27CLinkEventToActivateRumblesFv(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B428 (40 bytes): fn_8006B428
void* fn_8006B428() {
    return __ct__18CLinkEventToDamageFv(__nw__19CGameClassAllocatorUi(0x48));
}
}

extern "C" {
// 0x8006B450 (40 bytes): fn_8006B450
void* fn_8006B450() {
    return __ct__23CLinkEventToFlashScreenFv(__nw__19CGameClassAllocatorUi(0x50));
}
}

extern "C" {
// 0x8006B478 (40 bytes): fn_8006B478
void* fn_8006B478() {
    return __ct__24CLinkEventToForceImpulseFv(__nw__19CGameClassAllocatorUi(0x58));
}
}

extern "C" {
// 0x8006B4A0 (40 bytes): fn_8006B4A0
void* fn_8006B4A0() {
    return __ct__23CLinkEventToSetHotPointFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B4C8 (40 bytes): fn_8006B4C8
void* fn_8006B4C8() {
    return __ct__25CLinkEventToChangeTextureFv(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006B4F0 (40 bytes): fn_8006B4F0
void* fn_8006B4F0() {
    return __ct__21CCopyHistoryLinkEventFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B518 (40 bytes): fn_8006B518
void* fn_8006B518() {
    return fn_8006E2D4(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B540 (40 bytes): fn_8006B540
void* fn_8006B540() {
    return fn_8006E3B0(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B568 (40 bytes): fn_8006B568
void* fn_8006B568() {
    return __ct__18CLinkEventToFingerFv(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B590 (40 bytes): fn_8006B590
void* fn_8006B590() {
    return __ct__18CLinkEventToNotifyFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B5B8 (40 bytes): fn_8006B5B8
void* fn_8006B5B8() {
    return __ct__22CLinkEventToChangePathFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B5E0 (40 bytes): fn_8006B5E0
void* fn_8006B5E0() {
    return __ct__24CLinkEventToChangeCameraFv(static_cast<CLinkEventToChangeCamera*>(__nw__19CGameClassAllocatorUi(0x84)));
}
}

extern "C" {
// 0x8006B608 (40 bytes): fn_8006B608
void* fn_8006B608() {
    return __ct__16CPortalLinkEventFv(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B630 (40 bytes): fn_8006B630
void* fn_8006B630() {
    return __ct__23CLinkEventToChangeLevelFv(__nw__19CGameClassAllocatorUi(0x44));
}
}

extern "C" {
// 0x8006B658 (40 bytes): fn_8006B658
void* fn_8006B658() {
    return __ct__20CActorGroupLinkEventFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B680 (40 bytes): fn_8006B680
void* fn_8006B680() {
    return __ct__18CTimeWarpLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B6A8 (40 bytes): fn_8006B6A8
void* fn_8006B6A8() {
    return __ct__28CLinkEventToChangeControllerFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B6D0 (40 bytes): fn_8006B6D0
void* fn_8006B6D0() {
    return __ct__15CFocusLinkEventFv(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B6F8 (40 bytes): fn_8006B6F8
void* fn_8006B6F8() {
    return __ct__16CLinkEventToMoveFv(__nw__19CGameClassAllocatorUi(0x5C));
}
}

extern "C" {
// 0x8006B720 (40 bytes): fn_8006B720
void* fn_8006B720() {
    return __ct__16CLinkEventToTurnFv(__nw__19CGameClassAllocatorUi(0x58));
}
}

extern "C" {
// 0x8006B748 (40 bytes): fn_8006B748
void* fn_8006B748() {
    return __ct__24CPublicSettingsLinkEventFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B770 (40 bytes): fn_8006B770
void* fn_8006B770() {
    return __ct__18CMaterialLinkEventFv(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B798 (40 bytes): fn_8006B798
void* fn_8006B798() {
    return __ct__21CLinkEventToChangeFogFv(__nw__19CGameClassAllocatorUi(0x64));
}
}

extern "C" {
// 0x8006B7C0 (40 bytes): fn_8006B7C0
void* fn_8006B7C0() {
    return __ct__24CLinkEventToProcessSoundFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B7E8 (40 bytes): fn_8006B7E8
void* fn_8006B7E8() {
    return __ct__33CLinkEventToChangeSoundPropertiesFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B810 (40 bytes): fn_8006B810
void* fn_8006B810() {
    return __ct__29CLinkEventToChangeKeySequenceFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B838 (40 bytes): fn_8006B838
void* fn_8006B838() {
    return __ct__33CLinkEventRegisterToSpringManagerFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B860 (40 bytes): fn_8006B860
void* fn_8006B860() {
    return __ct__21CVideoStreamLinkEventFv(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B888 (40 bytes): fn_8006B888
void* fn_8006B888() {
    return __ct__20CCalculatorLinkEventFv(__nw__19CGameClassAllocatorUi(0x48));
}
}

extern "C" {
// 0x8006B8B0 (40 bytes): fn_8006B8B0
void* fn_8006B8B0() {
    return __ct__18CVelocityLinkEventFv(__nw__19CGameClassAllocatorUi(0x54));
}
}

extern "C" {
// 0x8006B8D8 (40 bytes): fn_8006B8D8
void* fn_8006B8D8() {
    return __ct__16CWidgetLinkEventFv(__nw__19CGameClassAllocatorUi(0x58));
}
}

extern "C" {
// 0x8006B900 (40 bytes): fn_8006B900
void* fn_8006B900() {
    return __ct__28CWidgetSubstitutionLinkEventFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B928 (40 bytes): fn_8006B928
void* fn_8006B928() {
    return __ct__20CMemoryUnitLinkEventFv(__nw__19CGameClassAllocatorUi(0x44));
}
}

extern "C" {
// 0x8006B950 (40 bytes): fn_8006B950
void* fn_8006B950() {
    return __ct__18CLanguageLinkEventFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B978 (40 bytes): fn_8006B978
void* fn_8006B978() {
    return __ct__24CLinkEventToSetSoundModeFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B9A0 (40 bytes): fn_8006B9A0
void* fn_8006B9A0() {
    return __ct__25CLinkEventMorphExpressionFv(__nw__19CGameClassAllocatorUi(0x4C));
}
}

extern "C" {
// 0x8006B9C8 (40 bytes): fn_8006B9C8
void* fn_8006B9C8() {
    return fn_800707DC(__nw__19CGameClassAllocatorUi(0x30));
}
}

typedef void (CActor::*ActorCall)();
typedef void (CActor::*ActorCallWithValue)(float);

struct CLinkEventToCallFunction : CLinkEvent {
    ActorCall call;
    ActorCallWithValue callWithValue;
    float value;
};

extern "C" {
void fn_8006BA98(CLinkEventToCallFunction* self);

// 0x8006B9F0 (84 bytes): CLinkEventToCallFunction::CLinkEventToCallFunction(call)
CLinkEventToCallFunction* __ct__24CLinkEventToCallFunctionFM6CActorFPCvPv_v(CLinkEventToCallFunction* self, ActorCall call) {
    __ct__10CLinkEventFv(self);
    self->vtable = lbl_802A9BD8;
    fn_8006BA98(self);
    self->call = call;
    return self;
}
}

extern "C" {
// 0x8006BA44 (84 bytes): CLinkEventToCallFunction::CLinkEventToCallFunction(callWithValue)
CLinkEventToCallFunction* __ct__24CLinkEventToCallFunctionFM6CActorFPCvPvf_v(CLinkEventToCallFunction* self, ActorCallWithValue call) {
    __ct__10CLinkEventFv(self);
    self->vtable = lbl_802A9BD8;
    fn_8006BA98(self);
    self->callWithValue = call;
    return self;
}
}

extern "C" {
// 0x8006BA98 (28 bytes): CLinkEventToCallFunction clears both calls
void fn_8006BA98(CLinkEventToCallFunction* self) {
    self->call = 0;
    self->callWithValue = 0;
}
}

extern "C" {
// 0x8006BAB4 (92 bytes): fn_8006BAB4

int fn_8006BAB4(void* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CLinkEventToCallFunction) != 0) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8006BB10 (232 bytes): CLinkEventToCallFunction::Apply
void fn_8006BB10(const CLinkEventToCallFunction* self, CActor*, CActor*, CActor* target) {
    if (self->call != 0) {
        (target->*self->call)();
    }
    if (self->callWithValue != 0) {
        (target->*self->callWithValue)(self->value);
    }
}
}

extern "C" {
// 0x8006BBF8 (148 bytes): CLinkEventToDestroy::Apply
void Apply__19CLinkEventToDestroyCFP6CActorP6CActorP6CActor(const CLinkEvent*, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D574);
    if (target->Has(0x4000)) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8025D57C, target->name);
    } else {
        target->Remove();
    }
}
}

extern "C" {
// 0x8006BC8C (60 bytes): Apply__19CLinkEventToDestroyCFP9CParticle
void Apply__19CLinkEventToDestroyCFP9CParticle(const char* self, void* particle) {
    if (*reinterpret_cast<const unsigned int*>(self + 0x2C) & 1) {
        SetIsAlive__9CParticleFi(particle, 0);
    } else {
        KillButWaitForChildren__9CParticleFv(particle);
    }
}
}

extern "C" {
// 0x8006BCC8 (100 bytes): CLinkEventToIntroduce::Apply
void Apply__21CLinkEventToIntroduceCFP6CActorP6CActorP6CActor(const CLinkEvent*, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D5C0, source->name);
    SendMessageTo__6CActorFP6CActoriPCvPCv(source, target, 2, 0, 0);
}
}

struct CLinkEventToStartOrStopTimer : CLinkEvent {
    int start;
    float seconds;
};

extern "C" {
// 0x8006BD2C (80 bytes): CLinkEventToStartOrStopTimer::CLinkEventToStartOrStopTimer
CLinkEventToStartOrStopTimer* __ct__28CLinkEventToStartOrStopTimerFi(CLinkEventToStartOrStopTimer* self, int start) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__28CLinkEventToStartOrStopTimer;
    self->start = start;
    self->seconds = 0.0f;
    return self;
}
}

inline float LargerOf(const float& a, const float& b) { return a >= b ? a : b; }

extern "C" {
// 0x8006BD7C (184 bytes): CLinkEventToStartOrStopTimer::Apply
void Apply__28CLinkEventToStartOrStopTimerCFP6CActorP6CActorP6CActor(const CLinkEventToStartOrStopTimer* self, CActor*, CActor*, CActor* target) {
    float seconds = 0.0f;
    if (self->start) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D5D4, self->seconds);
        seconds = LargerOf(self->seconds, 0.0001f);
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D5E8);
    }
    SetTimer__6CActorFf(target, seconds);
}
}

extern "C" {
// 0x8006BE34 (92 bytes): CLinkEventToStartOrStopTimer::ParseProperty
int ParseProperty__28CLinkEventToStartOrStopTimerFR15CTextFileParser(CLinkEventToStartOrStopTimer* self, CTextFileParser* parser) {
    int parsed = 0;
    if (ParseProperty__10CLinkEventFR15CTextFileParser(self, parser)) {
        parsed = 1;
        // The base class reads the time as the delay of the event.
        if (self->delay != 0.0f) {
            self->seconds = self->delay;
            self->delay = 0.0f;
        }
    }
    return parsed;
}
}

struct CTimerLinkEvent : CLinkEvent {
    int action;
    float seconds;
};

extern "C" {
// 0x8006BE90 (80 bytes): CTimerLinkEvent::CTimerLinkEvent
CTimerLinkEvent* __ct__15CTimerLinkEventFv(CTimerLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__15CTimerLinkEvent;
    self->action = 0;
    self->seconds = 0.0f;
    return self;
}
}

extern "C" {
// 0x8006BEE0 (92 bytes): ParseProperty__15CTimerLinkEventFR15CTextFileParser

int ParseProperty__15CTimerLinkEventFR15CTextFileParser(void* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__15CTimerLinkEvent) != 0) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

struct CLinkEventToActivate : CLinkEvent {
    int activate;
    float seconds;
    int continuePending;
};

extern "C" {
// 0x8006BF3C (88 bytes): CLinkEventToActivate::CLinkEventToActivate
CLinkEventToActivate* __ct__20CLinkEventToActivateFi(CLinkEventToActivate* self, int activate) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__20CLinkEventToActivate;
    self->activate = activate;
    self->seconds = 0.0f;
    self->continuePending = 0;
    return self;
}
}

extern "C" {
// 0x8006BF94 (176 bytes): CLinkEventToActivate::ParseProperty
int ParseProperty__20CLinkEventToActivateFR15CTextFileParser(CLinkEventToActivate* self, CTextFileParser* parser) {
    int parsed;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__20CLinkEventToActivate)) {
        parsed = 1;
        if (parser->IsProperty(lbl_8025D550) && self->continuePending) {
            LogWarning__5CGameFPCce(_g_Game,
                lbl_8025D6E4);
        }
    } else {
        parsed = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return parsed;
}
}

extern "C" {
// 0x8006C044 (176 bytes): CLinkEventToActivate::Apply
void Apply__20CLinkEventToActivateCFP6CActorP6CActorP6CActor(const CLinkEventToActivate* self, CActor*, CActor*, CActor* target) {
    if (self->activate) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D738);
        SetActive__6CActorFi(target, 1);
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D740);
        if (self->seconds > 0.0f) {
            SetHideTime__6CActorFf(target, self->seconds);
        } else {
            SetHideTime__6CActorFf(target, -1.0f);
        }
    }
}
}

struct CLinkEventToChangeVisibilityData : CLinkEvent {
    int visible;
};

extern "C" {
// 0x8006C0F4 (68 bytes): CLinkEventToChangeVisibilityData::CLinkEventToChangeVisibilityData
CLinkEventToChangeVisibilityData* __ct__28CLinkEventToChangeVisibilityFi(CLinkEventToChangeVisibilityData* self, int visible) {
    __ct__10CLinkEventFv(self);
    self->vtable = lbl_802A9A88;
    self->visible = visible;
    return self;
}
}

class CLinkEventToChangeVisibility : public CLinkEvent {
    int visible;

public:
    void Apply(void*, void*, CActor*);
};

// 0x8006C138 (108 bytes): CLinkEventToChangeVisibility::Apply
void CLinkEventToChangeVisibility::Apply(void*, void*, CActor* actor) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, actor, visible ? lbl_8025D748 : lbl_8025D754);
    SetRendered__6CActorFi(actor, visible);
}

struct CLinkEventToChangeCollisionData : CLinkEvent {
    int collides;
};

extern "C" {
// 0x8006C1A4 (68 bytes): CLinkEventToChangeCollisionData::CLinkEventToChangeCollisionData
CLinkEventToChangeCollisionData* __ct__27CLinkEventToChangeCollisionFi(CLinkEventToChangeCollisionData* self, int collides) {
    __ct__10CLinkEventFv(self);
    self->vtable = lbl_802A9A58;
    self->collides = collides;
    return self;
}
}

class CLinkEventToChangeCollision : public CLinkEvent {
    int collides;

public:
    void Apply(void*, void*, CActor*);
};

// 0x8006C1E8 (108 bytes): CLinkEventToChangeCollision::Apply
void CLinkEventToChangeCollision::Apply(void*, void*, CActor* actor) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, actor, collides ? lbl_8025D760 : lbl_8025D770);
    SetCollides__6CActorFi(actor, collides);
}

struct CLinkEventToTurnOnOrOff : CLinkEvent {
    int on;
};

extern "C" {
// 0x8006C254 (68 bytes): CLinkEventToTurnOnOrOff::CLinkEventToTurnOnOrOff
CLinkEventToTurnOnOrOff* __ct__23CLinkEventToTurnOnOrOffFi(CLinkEventToTurnOnOrOff* self, int on) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__23CLinkEventToTurnOnOrOff;
    self->on = on;
    return self;
}
}

extern "C" {
// 0x8006C298 (160 bytes): CLinkEventToTurnOnOrOff::Apply
void Apply__23CLinkEventToTurnOnOrOffCFP6CActorP6CActorP6CActor(const CLinkEventToTurnOnOrOff* self, CActor*, CActor*, CActor* target) {
    if (self->on) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D780);
        target->TurnOn();
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D784);
        target->TurnOff();
    }
}
}

extern "C" {
// 0x8006C338 (60 bytes): CLinkEventToReset::CLinkEventToReset
CLinkEvent* __ct__17CLinkEventToResetFv(CLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__17CLinkEventToReset;
    return self;
}
}

extern "C" {
// 0x8006C374 (92 bytes): CLinkEventToReset::Apply
void Apply__17CLinkEventToResetCFP6CActorP6CActorP6CActor(const CLinkEvent*, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D788);
    target->Reset();
}
}

struct CLinkEventToPlayAnimation : CLinkEvent {
    int animation;
};

extern "C" {
// 0x8006C3D0 (68 bytes): CLinkEventToPlayAnimation::CLinkEventToPlayAnimation
CLinkEventToPlayAnimation* __ct__25CLinkEventToPlayAnimationFi(CLinkEventToPlayAnimation* self, int animation) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__25CLinkEventToPlayAnimation;
    self->animation = animation;
    return self;
}
}

extern "C" {
// 0x8006C414 (120 bytes): CLinkEventToPlayAnimation::Apply
void Apply__25CLinkEventToPlayAnimationCFP6CActorP6CActorP6CActor(const CLinkEventToPlayAnimation* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D790, self->animation);
    SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(target, self->animation, 0, 0, 0, 0, 1.0f, 0.0f);
}
}

extern "C" {
// 0x8006C48C (108 bytes): CLinkEventToPlayAnimation::ParseProperty
int ParseProperty__25CLinkEventToPlayAnimationFR15CTextFileParser(CLinkEventToPlayAnimation* self, CTextFileParser* parser) {
    int parsed = 0;
    if (parser->GetInteger(lbl_8025D7A4, &self->animation)) {
        parsed = 1;
    } else {
        parsed = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return parsed;
}
}

struct CLinkEventToPlaySound : CLinkEvent {
    char unknown2C[0x30];
    LinkString soundName;
};

inline void DestroyString(LinkString* text) {
    if (text->data != m_EmptyData__Q25x_std6string) {
        Delete__Q25x_std6stringFv(text);
    }
}

extern "C" {
// 0x8006C4F8 (128 bytes): CLinkEventToPlaySound::~CLinkEventToPlaySound
void __dt__21CLinkEventToPlaySoundFv(CLinkEventToPlaySound* self, int flags) {
    self->vtable = __vt__21CLinkEventToPlaySound;
    --m_TotalSoundEvents__21CLinkEventToPlaySound[0];
    DestroyString(&self->soundName);
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1) {
        __dl__19CGameClassAllocatorPv(self);
    }
}
}
