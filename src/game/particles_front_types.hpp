#ifndef GAME_PARTICLES_FRONT_TYPES_HPP
#define GAME_PARTICLES_FRONT_TYPES_HPP
// Types and declarations shared by the files at the front of scene_particles_link_events_suite.

struct SceneVirtualEntryArg {
    short adjustment;
    short unused;
    void (*call)(char*, void*);
};

struct SceneVirtualEntry {
    short adjustment;
    short unused;
    void (*call)(char*);
};

struct ParticleLevelTime {
    char unknown[0x18C];
    float deltaTime;
};

struct ParticleLoopState {
    int unknown00;
    float scaledTime;
    float deltaTime;
    float previousDeltaTime;
    float timeScale;
    char unknown14[0xC];
    int particleCount;
    char unknown24[0x44];
    void* swooshSystem;
};

struct SceneNameCheckEntry {
    short adjustment;
    short unused;
    int (*hasProperty)(char*, const char*);
};

struct SceneString {
    char* data;
};

struct SceneLinkCause {
    char unknown[0xC];
    short type;
};

struct SceneLink {
    char unknown[8];
    SceneLinkCause* cause;
};

struct SceneLinkVector {
    void* allocator;
    SceneLink** begin;
    SceneLink** end;
};

struct SceneLinks {
    char unknown[8];
    SceneLinkVector entries;
};

struct SceneLinkCauseIterator {
    const SceneLinks* links;
    short type;
    int index;
    SceneLink* current;
};

struct SceneParticleSlot {
    char* target;

    bool IsPresent() const {
        return target != 0;
    }
};

struct SceneParticleResources {
    void* level;
    SceneParticleSlot particleSystem;
    void* effectSystem;
    void* particleLoader;
    void* particleTable;
    char* renderPoints;
    SceneParticleSlot swooshSystem;
    char* shimmer;
};

struct SceneIntVirtualCall {
    short adjustment;
    short unused;
    void (*call)(char*, int);
};

struct SceneWordPair {
    unsigned int first;
    unsigned int second;
};

struct SceneEffectIdEntry {
    short adjustment;
    short unused;
    int (*call)(char*);
};

class CActor;
class CGame;
class CProperty;

extern "C" {
extern const char __vt__22CActorSpawnedLinkCause[];
extern const char __vt__21CEmbarkationLinkCause[];
extern const char __vt__27CRegionEntryOrExitLinkCause[];
void* __ct__12CHistoryItemFv(void*);
extern const char __vt__26CHistoryItemValueLinkCause[];
extern const char __vt__23CHistoryLinkConditional[];
extern const char lbl_8025D5C0[];
extern const char lbl_8025D788[];
extern const char lbl_8025D790[];
extern const float lbl_802606AC;
extern const float lbl_802606B0;
extern char* g_pStreamingVideoManager;
extern const char lbl_8025C738[];
extern const char __vt__24CLinkEventToCallFunction[];
void SendMessageTo__6CActorFP6CActoriPCvPCv(CActor*, CActor*, int, void*, void*);
void SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(CActor*, int, int, int, int, int, float, float);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
void Initialize__24CLinkEventToCallFunctionFv(char*);
char* GetEffect__15CPostProcessingFPCci(void*, int, int);
char* GetFullscreenEffect__15CPostProcessingFPCci(void*, int, int);
void DeleteEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(void*, void*);
extern const SceneWordPair lbl_8025B9D8;
extern const SceneWordPair lbl_8025B9E0;
extern const SceneWordPair lbl_8025B9E8;
char* __ct__24CLinkEventToCallFunctionFM6CActorFPCvPv_v(char*, const SceneWordPair*);
char* __ct__24CLinkEventToCallFunctionFM6CActorFPCvPvf_v(char*, const SceneWordPair*);
void* __nw__FUi(unsigned int);
void* Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(void* level, void* texture);
extern void* _s_pPostProcessing__15CPostProcessing;
void AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(void*, void*);
void __dt__10CEffectSysFv(void*, int);
void __dt__13CLoadParticleFv(void*, int);
void* CEffectSys_Create(void*);
void __builtin_delete(void*);
void KillAll__15CParticleSystemFv(void*);
void RemoveEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(void*, void*);
void __dt__14CSwooshManagerFv(void*, int);
void __dt__13CSwooshSystemFv(void*, int);
void __dt__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__Fv(void*, int);
void __dt__20CRenderParticleTableFv(void*, int);
void* __ct__14CSwooshManagerFv(void*);
void LoadSwooshDefinitions__14CSwooshManagerFPCc(void*, const char*);
void* __ct__13CLoadParticleFv(void*);
void GetDataFileName__5CGameCFPCcPc(CGame*, const char*, char*);
extern void* m_SwooshManager__18CParticleContainer;
extern int m_SwooshManagerReferenceCount__18CParticleContainer;
extern const char lbl_8025A77C[];
extern const char lbl_8025A798[];
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
extern const CProperty MemberProperties__10CLinkEvent;
extern const char lbl_8025BA2C[];
extern const char lbl_8025BA30[];
extern const char lbl_8025BAEC[];
extern const char lbl_8025BAF0[];
extern const char lbl_8025BB28[];
extern const char lbl_8025BB2C[];
extern const char lbl_8025BB68[];
extern const char lbl_8025BB6C[];
extern const char lbl_8025BB70[];
extern const char lbl_8025BB74[];
extern const float lbl_8025BB80;
extern const float lbl_8025BB84;
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
extern const CProperty MemberProperties__10CLinkEvent;
extern const char lbl_8025BA2C[];
extern const char lbl_8025BA30[];
extern const char lbl_8025BAEC[];
extern const char lbl_8025BAF0[];
extern const char lbl_8025BB28[];
extern const char lbl_8025BB2C[];
extern const char lbl_8025BB68[];
extern const char lbl_8025BB6C[];
extern const char lbl_8025BB70[];
extern const char lbl_8025BB74[];
extern const float lbl_8025BB80;
extern const float lbl_8025BB84;
int ParseProperty__10CLinkEventFR15CTextFileParser(void*, void*);
const char* DataFileName__5CGameCFPCc(CGame*, const char*);
void __as__Q25x_std6stringFPCc(SceneString*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(SceneString*);
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(void*, void*, const char*, const char*);
extern const CProperty m_MemberProperties__26CHistoryItemValueLinkCause;
extern const CProperty m_MemberProperties__26CPerformanceEndedLinkCause;
extern const CProperty m_MemberProperties__21CKeySequenceLinkCause;
extern const CProperty m_MemberProperties__15CSoundLinkCause;
extern const CProperty m_MemberProperties__21CVideoStreamLinkCause;
extern const CProperty MemberProperties__23CHistoryLinkConditional;
extern const char lbl_8025C968[];
extern const char lbl_8025C970[];
extern const char lbl_8025C9B0[];
extern const char lbl_8025CD78[];
extern const char lbl_8025CDC0[];
extern const char lbl_8025D044[];
extern const char lbl_8025D12C[];
extern int m_TotalSoundEvents__21CLinkEventToPlaySound[2];
void __ct__Q25x_std56vector_P10CLinkEvent_Q25x_std24allocator_P10CLinkEvent__FRCQ25x_std24allocator_P10CLinkEvent_(void*, const void*);
void __ct__Q25x_std68vector_P16CLinkConditional_Q25x_std30allocator_P16CLinkConditional__FRCQ25x_std30allocator_P16CLinkConditional_(void*, const void*);
void __ct__Q25x_std44vector_P5CLink_Q25x_std18allocator_P5CLink__FRCQ25x_std18allocator_P5CLink_(void*, const void*);
void* __ct__17CLinkConditionalsFv(char*);
const char* ModeName__6CActorCFv(void*);
void KillButWaitForChildren__9CParticleFv(void*);
void SetIsAlive__9CParticleFi(void*, int);
void __dl__19CGameClassAllocatorPv(void*);
void __dt__Q25x_std66vector_P15CLinkEventState_Q25x_std29allocator_P15CLinkEventState__Fv(void*, int);
void clear__18CPendingLinkEventsFv(void*);
extern const char __vt__19CLinkEventToDestroy[];
extern const char __vt__21CLinkEventToIntroduce[];
extern const char __vt__34CGaussianFilterPostEffectLinkEvent[];
extern const char __vt__16CMemoryUnitCause[];
extern const char __vt__15CSoundLinkCause[];
extern const char __vt__17CDamagedLinkCause[];
extern const char __vt__15CLevelLinkCause[];
extern const char __vt__20CControllerLinkCause[];
extern const char __vt__26CControllerButtonLinkCause[];
extern const char __vt__24CTimeOfDayRangeLinkCause[];
extern const char __vt__19CTimeOfDayLinkCause[];
extern const char __vt__22CCounterValueLinkCause[];
extern const char __vt__24CLanguageLinkConditional[];
extern const char __vt__25CTimeOfDayLinkConditional[];
extern const char __vt__26CControllerLinkConditional[];
extern const char __vt__28CSpecialValueLinkConditional[];
extern const char __vt__26CCalculatorLinkConditional[];
extern const char __vt__29CInstanceValueLinkConditional[];
extern const char __vt__28CActorCounterLinkConditional[];
extern const char __vt__28CActorChannelLinkConditional[];
extern const char __vt__27CActorGroundLinkConditional[];
extern const char __vt__24CLinkEventToChangeCamera[];
extern const float lbl_8025C6B8;
extern const float lbl_8025CE84;
extern const float lbl_8025D45C;
extern const float lbl_8025D460;
extern const float lbl_8025EF58;
extern const float lbl_8025EF5C;
extern const float lbl_8025EF60;
extern const float lbl_8025EF64;
extern const float lbl_8025EF68;
extern CGame* _g_Game;
void Advance__13CSwooshSystem(void*, float);
extern const CProperty m_MemberProperties__16CLevelProperties;
extern char* m_EmptyData__Q25x_std6string;
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const CProperty*);
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void SetRendered__6CActorFi(CActor*, int);
void SetCollides__6CActorFi(CActor*, int);
void __ct__10CLinkCauseFv(char* object);
void __ct__16CLinkConditionalFv(char* object);
void __ct__10CLinkEventFv(char* object);
int ParseProperty__10CLinkCauseFR15CTextFileParser(void*, void*);
int ParseProperty__16CLinkConditionalFR15CTextFileParser(void*, void*);
extern const CProperty MemberProperties__16CLinkConditional;
extern const CProperty m_MemberProperties__18CPathNodeLinkCause;
extern const CProperty m_MemberProperties__20CControllerLinkCause;
extern const CProperty m_MemberProperties__15CLevelLinkCause;
extern const CProperty m_MemberProperties__20CModeChangeLinkCause;
extern const CProperty m_MemberProperties__14CNameLinkCause;
extern const CProperty m_MemberProperties__17CDamagedLinkCause;
extern const CProperty m_MemberProperties__15CFocusLinkCause;
extern const CProperty m_MemberProperties__18CPlatformLinkCause;
extern const CProperty m_MemberProperties__16CMemoryUnitCause;
extern const CProperty m_MemberProperties__22CStatusChangeLinkCause;
extern const CProperty m_MemberProperties__18CTestPathLinkCause;
extern const CProperty MemberProperties__25CActorModeLinkConditional;
extern const CProperty MemberProperties__27CActorGroundLinkConditional;
extern const CProperty MemberProperties__28CActorChannelLinkConditional;
extern const CProperty MemberProperties__28CActorCounterLinkConditional;
extern const CProperty MemberProperties__26CCalculatorLinkConditional;
extern const CProperty MemberProperties__28CSpecialValueLinkConditional;
extern const CProperty MemberProperties__26CControllerLinkConditional;
extern const CProperty MemberProperties__24CLanguageLinkConditional;
extern const CProperty MemberProperties__29CInstanceValueLinkConditional;
extern const char lbl_8025D748[];
extern const char lbl_8025D754[];
extern const char lbl_8025D760[];
extern const char lbl_8025D770[];
extern const char __vt__10CLinkCause[];
extern const char __vt__16CLinkConditional[];
extern const char __vt__10CLinkEvent[];
extern const char __vt__30CMotionBlurPostEffectLinkEvent[];
extern const char __vt__18CTestPathLinkCause[];
extern const char __vt__22CStatusChangeLinkCause[];
extern const char __vt__21CVideoStreamLinkCause[];
extern const char __vt__18CPlatformLinkCause[];
extern const char __vt__21CKeySequenceLinkCause[];
extern const char __vt__15CFocusLinkCause[];
extern const char __vt__14CNameLinkCause[];
extern const char __vt__26CPerformanceEndedLinkCause[];
extern const char __vt__18CPathNodeLinkCause[];
extern const char __vt__14CTimeLinkCause[];
extern const char __vt__21CLevelLinkConditional[];
extern const char __vt__25CActorModeLinkConditional[];
extern const char __vt__25CLinkEventToPlayAnimation[];
extern const char __vt__17CLinkEventToReset[];
extern const char __vt__23CLinkEventToTurnOnOrOff[];
extern const char __vt__27CLinkEventToChangeCollision[];
extern const char __vt__28CLinkEventToChangeVisibility[];
extern const char __vt__20CLinkEventToActivate[];
extern const char __vt__15CTimerLinkEvent[];
extern const char __vt__28CLinkEventToStartOrStopTimer[];
extern const float lbl_8025B340;
extern const float lbl_8025BCB8;
extern const float lbl_8025C6B4;
extern const float lbl_8025CE80;
extern const float lbl_8026068C;
extern const float lbl_8026069C;
extern const float lbl_802606A0;
}

// Allocation and constructor entry points used by the link factories below.
extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void* __ct__29CLinkEventToChangeHistoryItemFv(void* memory);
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
void* __ct__30CLinkEventToGotoAnimationFrameFv(void* memory);
void* __ct__26CPerformanceGroupLinkEventFv(void* memory);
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
void* __ct__28CFollowingParticlesLinkEventFv(void* memory);
void* __ct__20CLinkEventToActivateFi(void* memory, int);
void* __ct__28CLinkEventToStartOrStopTimerFi(void* memory, int);
void* __ct__28CLinkEventToChangeVisibilityFi(void* memory, int);
void* __ct__27CLinkEventToChangeCollisionFi(void* memory, int);
void* __ct__23CLinkEventToTurnOnOrOffFi(void* memory, int);
void* __ct__30CRadialBlurPostEffectLinkEventFv(void* memory);
void* __ct__34CPrismEdgedBlurPostEffectLinkEventFv(void* memory);
void* __ct__30CMotionBlurPostEffectLinkEventFv(void* memory);
void* __ct__34CGaussianFilterPostEffectLinkEventFv(void* memory);
void* __ct__29CWaterWarpPostEffectLinkEventFv(void* memory);
void* __ct__28CSuckHolePostEffectLinkEventFv(void* memory);
void* __ct__22CCounterValueLinkCauseFv(void* memory);
void* __ct__14CTimeLinkCauseFv(void* memory);
void* __ct__19CTimeOfDayLinkCauseFv(void* memory);
void* __ct__24CTimeOfDayRangeLinkCauseFv(void* memory);
void* __ct__26CHistoryItemValueLinkCauseFv(void* memory);
void* __ct__18CPathNodeLinkCauseFi(void* memory, int);
void* __ct__26CPerformanceEndedLinkCauseFv(void* memory);
void* __ct__26CControllerButtonLinkCauseFv(void* memory);
void* __ct__20CControllerLinkCauseFv(void* memory);
void* __ct__19CCollisionLinkCauseFv(void* memory);
void* __ct__15CLevelLinkCauseFv(void* memory);
void* __ct__20CModeChangeLinkCauseFv(void* memory);
void* __ct__26CParentModeChangeLinkCauseFv(void* memory);
void* __ct__14CNameLinkCauseFv(void* memory);
void* __ct__17CDamagedLinkCauseFv(void* memory);
void* __ct__27CRegionEntryOrExitLinkCauseFv(void* memory);
void* __ct__21CEmbarkationLinkCauseFv(void* memory);
void* __ct__15CFocusLinkCauseFv(void* memory);
void* __ct__22CActorSpawnedLinkCauseFv(void* memory);
void* __ct__14CDropLinkCauseFi(void* memory, int);
void* __ct__21CKeySequenceLinkCauseFv(void* memory);
void* __ct__18CPlatformLinkCauseFv(void* memory);
void* __ct__15CSoundLinkCauseFv(void* memory);
void* __ct__21CVideoStreamLinkCauseFv(void* memory);
void* __ct__16CMemoryUnitCauseFv(void* memory);
void* __ct__22CStatusChangeLinkCauseFv(void* memory);
void* __ct__18CTestPathLinkCauseFv(void* memory);
void* __ct__25CActorModeLinkConditionalFv(void* memory);
void* __ct__27CActorGroundLinkConditionalFv(void* memory);
void* __ct__28CActorChannelLinkConditionalFv(void* memory);
void* __ct__28CActorCounterLinkConditionalFv(void* memory);
void* __ct__29CInstanceValueLinkConditionalFv(void* memory);
void* __ct__23CHistoryLinkConditionalFv(void* memory);
void* __ct__26CCalculatorLinkConditionalFv(void* memory);
void* __ct__28CSpecialValueLinkConditionalFv(void* memory);
void* __ct__26CControllerLinkConditionalFv(void* memory);
void* __ct__25CTimeOfDayLinkConditionalFv(void* memory);
void* __ct__24CLanguageLinkConditionalFv(void* memory);
void* __ct__21CLevelLinkConditionalFv(void* memory);
void* __ct__15CTimerLinkEventFv(void* memory);
void* __ct__17CLinkEventToResetFv(void* memory);
void* __ct__25CLinkEventToPlayAnimationFi(void* memory, int);
void* __ct__21CLinkEventToPlaySoundFv(void* memory);
void* __ct__25CLinkEventToSpawnParticleFv(void* memory);
void* __ct__24CLinkEventToChangeCameraFv(void* memory);
void* __ct__16CWidgetLinkEventFv(void* memory);
}

class CControllerLinkCause {
public:
    void ConditionIsTrue();
};

class CInstanceValueLinkEvent {
public:
    void Apply();
};

class CLinkConditional {
public:
    int IsTrue();
};

class CLinkEventToActivateRumbles {
public:
    void Apply();
};

class CLinkEventToAttach {
public:
    void Apply();
};

class CLinkEventToChangeCollision {
    char base[0x2C];
    int enabled;

public:
    void Apply(void*, void*, CActor*);
};

class CLinkEventToChangeFog {
public:
    void Apply();
};

class CLinkEventToChangeTimeOfDay {
public:
    void Apply();
};

class CLinkEventToChangeVisibility {
    char base[0x2C];
    int enabled;

public:
    void Apply(void*, void*, CActor*);
};

struct ParticleLoopLink {
    ParticleLoopState* target;

    bool IsPresent() const {
        return target != 0;
    }
};

class CParticleContainer {
    ParticleLevelTime* level;
    ParticleLoopLink loop;
    char unknown08[0x10];
    const char* swooshPoints;

public:
    void EnableParticleSystem();
    void Render(int stage);
    void Update();
};

// In-progress layouts inferred from retail offsets.
struct LevelFragment {
    void* field00;
    char* name;
    char* nickname;
    void* field0C;
    void* field10;
    void* field14;
    void* field18;
};

struct FragmentList {
    void* allocator;
    LevelFragment** begin;
    LevelFragment** end;
    LevelFragment** capacity;

    int size() const { return end - begin; }
    LevelFragment* const& at(unsigned int index) const { return begin[index]; }
    LevelFragment* GetByNumber(int number) const {
        if (number <= size()) {
            return at(number - 1);
        }
        return 0;
    }
};
struct FragmentHierarchyNode { char pad0[0x20]; FragmentHierarchyNode* next; char pad24[0x60]; FragmentHierarchyNode* firstChild; int unknown; int childCount; FragmentHierarchyNode* GetFirstChild() const { FragmentHierarchyNode* res = 0; if (childCount != 0) res = firstChild; return res; } };
extern "C" {
void Update__14CLevelFragmentFv(LevelFragment*);
int x_stricmp__FPCcT0(const char*, const char*);
int FindNumberByNickName__15CLevelFragmentsCFPCc(const FragmentList*, const char*);
extern const float lbl_8025A6E4;
extern float lbl_803078D0;
}
extern "C" void UnloadGeometry__6CActorFv(void*);

#endif
