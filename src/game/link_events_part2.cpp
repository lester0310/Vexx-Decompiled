// Link events, second part (CLinkEventToChangeMode to the last event).
// The first part of the original file is link_events_tail.cpp (end of scene_particles_link_events_suite).
// Retail address range: 0x8006C578 - 0x800708D8.
#include "game/materials_links_types.hpp"

typedef const void* VirtualTableWord;

extern "C" {
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
extern struct ShadowManagerState {
    char unknown00[0x20];
    int enabled;                         // 0x20
} Rendering__13DebugSettings;
extern const int m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause;

extern const VirtualTableWord lbl_802A8EB8[], __vt__25CLinkEventMorphExpression[], __vt__24CLinkEventToSetSoundMode[], __vt__18CLanguageLinkEvent[], __vt__20CMemoryUnitLinkEvent[],
    lbl_802A8FA8[], __vt__18CVelocityLinkEvent[], __vt__20CCalculatorLinkEvent[], __vt__21CVideoStreamLinkEvent[], __vt__33CLinkEventRegisterToSpringManager[], __vt__29CLinkEventToChangeKeySequence[],
    __vt__33CLinkEventToChangeSoundProperties[], __vt__24CLinkEventToProcessSound[], lbl_802A9158[], __vt__18CMaterialLinkEvent[], __vt__24CPublicSettingsLinkEvent[], __vt__16CLinkEventToTurn[],
    __vt__16CLinkEventToMove[], __vt__15CFocusLinkEvent[], __vt__28CLinkEventToChangeController[], __vt__18CTimeWarpLinkEvent[], __vt__20CActorGroupLinkEvent[], __vt__23CLinkEventToChangeLevel[],
    __vt__16CPortalLinkEvent[], __vt__24CLinkEventToChangeCamera[], __vt__22CLinkEventToChangePath[], __vt__18CLinkEventToNotify[], __vt__18CLinkEventToFinger[], __vt__26CPerformanceGroupLinkEvent[],
    lbl_802A9458[], __vt__21CCopyHistoryLinkEvent[], __vt__29CLinkEventToChangeHistoryItem[], __vt__25CLinkEventToChangeTexture[], __vt__23CLinkEventToSetHotPoint[], lbl_802A9548[],
    __vt__23CLinkEventToFlashScreen[], __vt__18CLinkEventToDamage[], lbl_802A95D8[], __vt__18CLinkEventToRumble[], __vt__23CLinkEventToShakeScreen[], __vt__26CLinkEventToBounceParticle[],
    __vt__22CLinkEventToSpawnActor[], __vt__25CLinkEventToChangeChannel[], __vt__25CLinkEventLightningStrike[], lbl_802A9758[], lbl_802A9788[], __vt__27CLinkEventToConnectChannels[],
    __vt__17CLinkEventToMerge[], lbl_802A9818[], lbl_802A9848[], __vt__25CLinkEventToChangeCounter[], __vt__22CLinkEventToChangeMesh[], lbl_802A98D8[],
    __vt__31CLinkEventToSetShadowParameters[], __vt__23CLinkEventToTriggerName[], __vt__22CLinkEventToChangeMode[], __vt__14CTextLinkEvent[];
extern const CProperty m_MemberProperties__22CLinkEventToChangeMode, lbl_8025DB2C, m_MemberProperties__31CLinkEventToSetShadowParameters, m_MemberProperties__26CLinkEventToDisplayMessage, m_MemberProperties__25CLinkEventToChangeCounter, m_MemberProperties__27CLinkEventToChangeTimeOfDay,
    m_MemberProperties__27CLinkEventToConnectChannels, m_MemberProperties__30CLinkEventToDisconnectChannels, m_MemberProperties__18CLinkEventToAttach, m_MemberProperties__25CLinkEventToChangeChannel, m_MemberProperties__22CLinkEventToSpawnActor, m_MemberProperties__25CLinkEventToSpawnParticle, m_MemberProperties__26CLinkEventToBounceParticle,
    m_MemberProperties__23CLinkEventToShakeScreen, m_MemberProperties__18CLinkEventToRumble, m_MemberProperties__27CLinkEventToActivateRumbles, m_MemberProperties__18CLinkEventToDamage, m_MemberProperties__23CLinkEventToFlashScreen, m_MemberProperties__24CLinkEventToForceImpulse, m_MemberProperties__23CLinkEventToSetHotPoint,
    m_MemberProperties__25CLinkEventToChangeTexture, m_MemberProperties__29CLinkEventToChangeHistoryItem, m_MemberProperties__21CCopyHistoryLinkEvent, lbl_8025ECF8, m_MemberProperties__26CPerformanceGroupLinkEvent, m_MemberProperties__18CLinkEventToFinger, m_MemberProperties__18CLinkEventToNotify,
    m_MemberProperties__22CLinkEventToChangePath, m_MemberProperties__24CLinkEventToChangeCamera, m_MemberProperties__16CPortalLinkEvent, m_MemberProperties__23CLinkEventToChangeLevel, m_MemberProperties__20CActorGroupLinkEvent, m_MemberProperties__18CTimeWarpLinkEvent, m_MemberProperties__28CLinkEventToChangeController,
    m_MemberProperties__15CFocusLinkEvent, m_MemberProperties__16CLinkEventToMove, m_MemberProperties__18CVelocityLinkEvent, m_MemberProperties__16CLinkEventToTurn, m_MemberProperties__24CPublicSettingsLinkEvent, m_MemberProperties__18CMaterialLinkEvent, lbl_8025FC10,
    m_MemberProperties__24CLinkEventToProcessSound, m_MemberProperties__33CLinkEventToChangeSoundProperties, m_MemberProperties__29CLinkEventToChangeKeySequence, m_MemberProperties__33CLinkEventRegisterToSpringManager, m_MemberProperties__21CVideoStreamLinkEvent, m_MemberProperties__20CMemoryUnitLinkEvent, lbl_802600F0,
    m_MemberProperties__25CLinkEventLightningStrike, m_MemberProperties__18CLanguageLinkEvent, m_MemberProperties__23CInstanceValueLinkEvent, m_MemberProperties__24CLinkEventToSetSoundMode, lbl_80260624, lbl_80260644;
extern const char lbl_8025D4E0[], lbl_8025D5F4[], lbl_8025D7A4[], lbl_8025DB18[], lbl_8025DB4C[],
    lbl_8025DB60[], lbl_8025DB74[], lbl_8025DB80[], lbl_8025DBD4[], lbl_8025DBF8[], lbl_8025DCDC[],
    lbl_8025DCE4[], lbl_8025DCF8[], lbl_8025DD28[], lbl_8025DECC[], lbl_8025DEE4[], lbl_8025DEFC[],
    lbl_8025E548[], lbl_8025E558[], lbl_8025E5E8[], lbl_8025E830[], lbl_8025E840[], lbl_8025E968[],
    lbl_8025E970[], lbl_8025E9BC[], lbl_8025E9D0[], lbl_8025E9D4[], lbl_8025E9D8[], lbl_8025E9F0[],
    lbl_8025E9F4[], lbl_8025EA08[], lbl_8025EA10[], lbl_8025EC98[], lbl_8025ECA0[], lbl_8025ECE8[],
    lbl_8025ECEC[], lbl_8025ECF0[], lbl_8025ECF4[], lbl_8025ED18[], lbl_8025ED30[], lbl_8025EE44[],
    lbl_8025EE98[], lbl_8025F5AC[], lbl_8025F66C[], lbl_8025FA64[], lbl_8025FB30[], lbl_8025FB48[],
    lbl_8025FBE0[], lbl_8025FBEC[], lbl_8025FCC0[], lbl_8025FDE0[], lbl_8025FF14[], lbl_8025FF18[],
    lbl_8025FFF4[], lbl_8025FFFC[], lbl_802600A4[], lbl_802600DC[], lbl_80260290[];
extern const float lbl_80268ACC, lbl_80268AD0, lbl_80268AD4, lbl_80268AD8;
extern const int lbl_80268ADC, lbl_80268AE0, lbl_80268AE4, lbl_80268AE8, lbl_80268AEC;

void* __nw__FUi(unsigned int size);
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __dl__19CGameClassAllocatorPv(void* memory);
LinkString* __as__Q25x_std6stringFPCc(LinkString* string, const char* text);
void __ct__Q25x_std6stringFRCQ25x_std6string(LinkString* string, const LinkString* source);
void x_format__Q25x_std6stringFPCce(LinkString* result, const char* format, ...);
void NarrateLink__5CGameFP6CActorPCce(CGame* game, CActor* actor, const char* format, ...);
void LogWarning__5CGameFPCce(CGame* game, const char* format, ...);
void ChangeToDataFileName__5CGameCFRQ25x_std6string(CGame* game, LinkString* fileName);

void __ct__10CLinkEventFv(CLinkEvent* self);
void __dt__10CLinkEventFv(CLinkEvent* self, int flags);
int ParseProperty__10CLinkEventFR15CTextFileParser(CLinkEvent* self, CTextFileParser* parser);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const CProperty* properties);

CLevel* Level__9CParticle(CParticle* particle);
CActor* SpawnActor__6CLevelFP6CActorP6CActor(CLevel* level, CActor* actor, CActor* parent);
CActor* __ct__12CTextMessageFPCcffiffii(void* memory, const char* text, float time, float scale, int font, int horizontal, float screenX,
                    float screenY, int vertical);
int Add__6CFontsFPCc(void* fonts, const char* name);
void __ct__19CMachinePartFormulaFv(CMachinePartFormula* formula);
int ParseProperty__19CMachinePartFormulaFR15CTextFileParser(CMachinePartFormula* formula, CTextFileParser* parser);
void ConnectMachineParts__18CMachineConnectionFR6CActorR6CActoriiQ218CMachineConnection14ConnectionTypeRC19CMachinePartFormula(CActor* source, CActor* target, int sourcePart, int targetPart, int type,
                 const CMachinePartFormula* formula);
void __ct__Q223CChannelChangeBehaviour11CChangeInfoFv(char* channel);
int ParseProperty__Q223CChannelChangeBehaviour11CChangeInfoFR15CTextFileParser(char* channel, CTextFileParser* parser);
void BounceEvent__9CParticleFPC10CCollisionff(CParticle* particle, const CCollision* collision, float normalMultiplier, float tangentMultiplier);
void ActivateScreenShake__6CLevelFfUiUifffRC7vector3fff(CLevel* level, float time, unsigned int shakeType, unsigned int directions, float magnitude,
                 float edgeMagnitude, float radius, const vector3& position, float frequency, float inTime,
                 float outTime);
void fn_80051CA0(CLevel* level, CActor* source, float intensity, float time, float radius, float edgeMultiplier);
void ActivateRumble__6CActorFff(CActor* actor, float intensity, float time);
void fn_80051CC4(CLevel* level, int player, float intensity, float time);
void ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(CLevel* level, float red, float green, float blue, float alpha, float time, float fadeInTime,
                 float fadeOutTime, float radius, const vector3& position, const void* camera);
void Apply__24CLinkEventToForceImpulseCFP6CActorP6CLevelRC7vector3(const CLinkEventToForceImpulse* self, CActor* source, CLevel* level, const vector3& position);
CActor* __ct__18CTimedDebugMessageFPCcf(void* memory, const char* text, float time);
CHistoryItem* __ct__12CHistoryItemFv(CHistoryItem* item);
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(CHistoryItem* item, CTextFileParser* parser, const char* fileProperty, const char* itemProperty);
void PlayPerformanceGroup__6CLevelFPCc(CLevel* level, const char* name);
void StopPerformanceGroup__6CLevelFPCc(CLevel* level, const char* name);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* pointer);
void ActivateTimeWarp__6CLevelFfff(CLevel* level, float duration, float change, float offset);
void __ct__Q214CMoveBehaviour9CMoveInfoFv(char* move);
int ParseProperty__Q214CMoveBehaviour9CMoveInfoFR15CTextFileParser(char* move, CTextFileParser* parser);
void __ct__Q214CTurnBehaviour9CTurnInfoFv(CTurnInfo* turn);
int fn_80113490(CTurnInfo* turn, CTextFileParser* parser);
void GetActors__Q214CTurnBehaviour9CTurnInfoCFRP6CActorRP6CActorP6CActorP6CActorP6CActor(const CTurnInfo* turn, CActor** actor, CActor** towards, CActor* sender, CActor* source, CActor* target);
void Turn__Q214CTurnBehaviour9CTurnInfoCFR6CActorPC6CActor(const CTurnInfo* turn, CActor* actor, CActor* towards);
CBehaviour* __ct__14CTurnBehaviourFRCQ214CTurnBehaviour9CTurnInfoP6CActorP6CActor(void* memory, const CTurnInfo* turn, CActor* actor, CActor* towards);
void AddBehaviour__6CActorFP10CBehaviouri(CActor* actor, CBehaviour* behaviour, int option);
void SetPublicSettings__6CActorFUi(CActor* actor, unsigned int settings);
int MaterialIndex__6CActorCFPCc(CActor* actor, const char* materialName);
void SetMaterialVisibility__6CActorFif(CActor* actor, int material, float visibility);
void SetMaterialPlayAndHoldAtFrame__6CActorFii(CActor* actor, int material, int frame);
void __ct__4CFogFv(char* fog);
int ParseProperty__4CFogFR15CTextFileParser(char* fog, CTextFileParser* parser);
void* AAA_GetDefaultAudioInstance(int soundId);
int AAA_SetInstanceVariance(void* instance, int variable, int value);
void RegisterActor__14CSpringManagerFP6CActoriff(CActor* actor, CActor* source, int springId, float damping, float mass);
void __ct__17CTextSubstitutionFv(CTextSubstitution* substitution);
int ParseProperty__17CTextSubstitutionFR15CTextFileParser(CTextSubstitution* substitution, CTextFileParser* parser);
void ClearSubstitutions__7CWidgetFv(CActor* widget);
extern const int m_dynamic_cast_info__7CWidget[];
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const int* wanted, int type);
const LanguageInfo* Info__9LanguagesFQ29Languages12LanguageType(int language);
void AAA_SetSpeakerConfiguration(int configuration, int headphones);
void OSSetSoundMode(int stereo);
void __ct__7CTextIdFv(CTextId* text);
int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(CTextId* text, CTextFileParser* parser, const char* fileProperty, const char* nameProperty);
CTextGroup* Group__11CTextGroupsCFs(void* textGroups, short group);
void Load__10CTextGroupFPCc(CTextGroup* group, const char* fileName);
void EndFollowingParticles__6CActorFv(CActor* actor);
void fn_8006AFA8(int initialize, int priority);

typedef int (*ParserCompare)(char* parser, const char* name);
typedef const char* (*ParserText)(char* parser);
typedef int (*ParserReadInt)(char* parser, const char* name, int* value);
typedef int (*ParserReadString)(char* parser, const char* name, LinkString* value);

// CLinkEventToChangeMode::CLinkEventToChangeMode
CLinkEventToChangeMode* __ct__22CLinkEventToChangeModeFv(CLinkEventToChangeMode* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__22CLinkEventToChangeMode;
    self->oldMode.Construct();
    self->newMode.Construct();
    self->defaultMode.Construct();
    self->specialTarget = 0;
    self->useParameter = 0;
    __as__Q25x_std6stringFPCc(&self->defaultMode, lbl_8025D4E0);
    return self;
}

// CLinkEventToChangeMode::ParseProperty
int ParseProperty__22CLinkEventToChangeModeFR15CTextFileParser(CLinkEventToChangeMode* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__22CLinkEventToChangeMode))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToTriggerName::CLinkEventToTriggerName
CLinkEventToTriggerName* __ct__23CLinkEventToTriggerNameFv(CLinkEventToTriggerName* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__23CLinkEventToTriggerName;
    self->name.Construct();
    return self;
}

// CLinkEventToTriggerName::Apply
void Apply__23CLinkEventToTriggerNameCFP6CActorP6CActorP6CActor(const CLinkEventToTriggerName* self, CActor*, CActor* source, CActor* target) {
    const char* name = self->name.data;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DB18, name);
    typedef void (*Trigger)(char*, int, CActor*, const char*);
    const VirtualEntry<Trigger>& entry = reinterpret_cast<VirtualEntry<Trigger>*>(target->virtualTable)[13];
    entry.call(reinterpret_cast<char*>(target) + entry.adjustment, 6, source, name);
}

// CLinkEventToTriggerName::ParseProperty
int ParseProperty__23CLinkEventToTriggerNameFR15CTextFileParser(CLinkEventToTriggerName* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025DB2C))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToSetShadowParameters::CLinkEventToSetShadowParameters
CLinkEventToSetShadowParameters* __ct__31CLinkEventToSetShadowParametersFv(CLinkEventToSetShadowParameters* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__31CLinkEventToSetShadowParameters;
    self->action = 0;
    self->upperLimit = 0.0f;
    self->lowerLimit = 0.0f;
    return self;
}

// CLinkEventToSetShadowParameters::Apply
static inline void SetLimits(CMaterialManager::ShadowState* shadows, float upper, float lower) {
    shadows->upperLimit = upper;
    shadows->lowerLimit = lower;
}

void Apply__31CLinkEventToSetShadowParametersCFP6CActorP6CActorP6CActor(const CLinkEventToSetShadowParameters* self, CActor*, CActor*, CActor* target) {
    CMaterialManager::ShadowState* shadows = _g_pMaterialManager->shadows;
    if (!shadows)
        return;
    switch (self->action) {
    case 0:
        SetLimits(shadows, self->upperLimit, self->lowerLimit);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DB4C);
        break;
    case 1:
        shadows->ResetLimits();
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DB60);
        break;
    case 2:
        Rendering__13DebugSettings.enabled = 1;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DB74);
        break;
    case 3:
        Rendering__13DebugSettings.enabled = 0;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DB80);
        break;
    }
}

// CLinkEventToSetShadowParameters::ParseProperty
int ParseProperty__31CLinkEventToSetShadowParametersFR15CTextFileParser(CLinkEventToSetShadowParameters* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__31CLinkEventToSetShadowParameters))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToDisplayMessage::CLinkEventToDisplayMessage
CLinkEventToDisplayMessage* __ct__26CLinkEventToDisplayMessageFv(CLinkEventToDisplayMessage* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A98D8;
    self->text.Construct();
    self->time = 5.0f;
    self->scale = 1.0f;
    self->screenX = 0.0f;
    self->screenY = 0.0f;
    self->horizontal = 0;
    self->vertical = 0;
    return self;
}

// CLinkEventToDisplayMessage::Apply
void Apply__26CLinkEventToDisplayMessageCFP6CActorP6CActorP6CActor(const CLinkEventToDisplayMessage* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DBD4, self->time, self->text.data);
    CLevel* level = target->level;
    SpawnActor__6CLevelFP6CActorP6CActor(level,
        __ct__12CTextMessageFPCcffiffii(__nw__FUi(0x340), self->text.data, self->time, self->scale, self->font, self->horizontal,
                    self->screenX, self->screenY, self->vertical), 0);
}
}

void CLinkEventToDisplayMessage::Apply(CParticle* particle) const {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_8025DBF8, time, text.data);
    CLevel* level = Level__9CParticle(particle);
    SpawnActor__6CLevelFP6CActorP6CActor(level,
        __ct__12CTextMessageFPCcffiffii(__nw__FUi(0x340), text.data, time, scale, font, horizontal, screenX, screenY, vertical), 0);
}

extern "C" {
// CLinkEventToDisplayMessage::ParseProperty
int ParseProperty__26CLinkEventToDisplayMessageFR15CTextFileParser(CLinkEventToDisplayMessage* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__26CLinkEventToDisplayMessage)) {
        result = 1;
    } else {
        const VirtualEntry<ParserCompare>& compare = reinterpret_cast<VirtualEntry<ParserCompare>*>(parser->virtualTable)[11];
        if (compare.call(reinterpret_cast<char*>(parser) + compare.adjustment, lbl_8025DCDC)) {
            result = 1;
            void* fonts = _g_Game->fonts;
            const VirtualEntry<ParserText>& text = reinterpret_cast<VirtualEntry<ParserText>*>(parser->virtualTable)[10];
            self->font = Add__6CFontsFPCc(fonts, text.call(reinterpret_cast<char*>(parser) + text.adjustment));
        } else {
            result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
        }
    }
    return result;
}

// CLinkEventToChangeMesh::CLinkEventToChangeMesh
CLinkEventToChangeMesh* __ct__22CLinkEventToChangeMeshFPCc(CLinkEventToChangeMesh* self, const char* fileName) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__22CLinkEventToChangeMesh;
    self->fileName.Construct();
    __as__Q25x_std6stringFPCc(&self->fileName, fileName);
    return self;
}

// CLinkEventToChangeMesh::Apply
static inline bool HasMode(const CActor* actor) {
    bool has = true;
    if (!actor->mode)
        has = false;
    return has;
}
static inline bool IsModeLocked(const CActor* actor) {
    bool locked = false;
    if (HasMode(actor) && actor->mode->locked)
        locked = true;
    return locked;
}

void Apply__22CLinkEventToChangeMeshCFP6CActorP6CActorP6CActor(const CLinkEventToChangeMesh* self, CActor*, CActor*, CActor* target) {
    if (!IsModeLocked(target)) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DCE4, self->fileName.data);
        typedef void (*ChangeMesh)(char*, const char*, int);
        const VirtualEntry<ChangeMesh>& entry = reinterpret_cast<VirtualEntry<ChangeMesh>*>(target->virtualTable)[45];
        entry.call(reinterpret_cast<char*>(target) + entry.adjustment, self->fileName.data, 1);
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DCF8, self->fileName.data);
    }
}

// CLinkEventToChangeMesh::ParseProperty
int ParseProperty__22CLinkEventToChangeMeshFR15CTextFileParser(CLinkEventToChangeMesh* self, CTextFileParser* parser) {
    int result = 0;
    const VirtualEntry<ParserReadString>& entry = reinterpret_cast<VirtualEntry<ParserReadString>*>(parser->virtualTable)[51];
    if (entry.call(reinterpret_cast<char*>(parser) + entry.adjustment, lbl_8025DD28, &self->fileName))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeCounter::CLinkEventToChangeCounter
CLinkEventToChangeCounter* __ct__25CLinkEventToChangeCounterFv(CLinkEventToChangeCounter* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__25CLinkEventToChangeCounter;
    self->action = 0;
    self->counter = 0;
    self->value = 0;
    return self;
}

// CLinkEventToChangeCounter::ParseProperty
int ParseProperty__25CLinkEventToChangeCounterFR15CTextFileParser(CLinkEventToChangeCounter* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__25CLinkEventToChangeCounter)) {
        result = 1;
        const VirtualEntry<ParserCompare>& compare = reinterpret_cast<VirtualEntry<ParserCompare>*>(parser->virtualTable)[11];
        if (compare.call(reinterpret_cast<char*>(parser) + compare.adjustment, lbl_8025D5F4))
            self->action++;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CLinkEventToChangeTimeOfDay::CLinkEventToChangeTimeOfDay
CLinkEventToChangeTimeOfDay* __ct__27CLinkEventToChangeTimeOfDayFv(CLinkEventToChangeTimeOfDay* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9818;
    self->action = 0;
    self->day = 0;
    self->hour = 0;
    self->minute = 0;
    self->second = 0.0f;
    return self;
}

// CLinkEventToChangeTimeOfDay::ParseProperty
int ParseProperty__27CLinkEventToChangeTimeOfDayFR15CTextFileParser(CLinkEventToChangeTimeOfDay* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__27CLinkEventToChangeTimeOfDay))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToMerge::CLinkEventToMerge
CLinkEventToMerge* __ct__17CLinkEventToMergeFv(CLinkEventToMerge* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__17CLinkEventToMerge;
    self->type = 0;
    return self;
}

// CLinkEventToMerge::Apply
static inline bool CanMerge(const CActor* actor) {
    bool can = true;
    if (!(actor->flags & 0x80))
        can = false;
    return can;
}

void Apply__17CLinkEventToMergeCFP6CActorP6CActorP6CActor(const CLinkEventToMerge* self, CActor*, CActor* source, CActor* target) {
    if (source && target && CanMerge(source)) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DECC, source->name);
        typedef void (*Merge)(char*, CActor*, bool);
        const VirtualEntry<Merge>& entry = reinterpret_cast<VirtualEntry<Merge>*>(source->virtualTable)[98];
        entry.call(reinterpret_cast<char*>(source) + entry.adjustment, target, self->type == 0);
    }
}

// CLinkEventToMerge::ParseProperty
int ParseProperty__17CLinkEventToMergeFR15CTextFileParser(CLinkEventToMerge* self, CTextFileParser* parser) {
    int result = 0;
    int type = 0;
    const VirtualEntry<ParserReadInt>& entry = reinterpret_cast<VirtualEntry<ParserReadInt>*>(parser->virtualTable)[46];
    if (entry.call(reinterpret_cast<char*>(parser) + entry.adjustment, lbl_8025DEE4, &type)) {
        self->type = type;
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CLinkEventToConnectChannels::CLinkEventToConnectChannels
CLinkEventToConnectChannels* __ct__27CLinkEventToConnectChannelsFv(CLinkEventToConnectChannels* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__27CLinkEventToConnectChannels;
    __ct__19CMachinePartFormulaFv(&self->formula);
    return self;
}

// CLinkEventToConnectChannels::Apply
void Apply__27CLinkEventToConnectChannelsCFP6CActorP6CActorP6CActor(const CLinkEventToConnectChannels* self, CActor*, CActor* source, CActor* target) {
    if (source && target) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025DEFC, source->name);
        ConnectMachineParts__18CMachineConnectionFR6CActorR6CActoriiQ218CMachineConnection14ConnectionTypeRC19CMachinePartFormula(source, target, -1, -1, 0, &self->formula);
    }
}

// CLinkEventToConnectChannels::ParseProperty
int ParseProperty__27CLinkEventToConnectChannelsFR15CTextFileParser(CLinkEventToConnectChannels* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__27CLinkEventToConnectChannels)
        || ParseProperty__19CMachinePartFormulaFR15CTextFileParser(&self->formula, parser))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CLinkEventToDisconnectChannels::CLinkEventToDisconnectChannels
CLinkEventToDisconnectChannels* __ct__30CLinkEventToDisconnectChannelsFv(CLinkEventToDisconnectChannels* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9788;
    self->count = 0;
    self->channel = 0;
    return self;
}

// CLinkEventToDisconnectChannels::ParseProperty
int ParseProperty__30CLinkEventToDisconnectChannelsFR15CTextFileParser(CLinkEventToDisconnectChannels* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__30CLinkEventToDisconnectChannels)) {
        result = 1;
        if (self->count == 0)
            self->count = 4;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CLinkEventToAttach::CLinkEventToAttach
CLinkEventToAttach* __ct__18CLinkEventToAttachFv(CLinkEventToAttach* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9758;
    self->sourceHotPoint.Construct();
    self->targetHotPoint.Construct();
    self->action = 0;
    self->type = 0;
    self->option = 0;
    return self;
}

// CLinkEventToAttach::ParseProperty
int ParseProperty__18CLinkEventToAttachFR15CTextFileParser(CLinkEventToAttach* self, CTextFileParser* parser) {
    int result = 0;
    int type = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CLinkEventToAttach)) {
        result = 1;
    } else {
        const VirtualEntry<ParserReadInt>& entry = reinterpret_cast<VirtualEntry<ParserReadInt>*>(parser->virtualTable)[46];
        if (entry.call(reinterpret_cast<char*>(parser) + entry.adjustment, lbl_8025DEE4, &type)) {
            result = 1;
            self->type = type + 1;
        } else {
            result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
        }
    }
    return result;
}

// CLinkEventToChangeChannel::CLinkEventToChangeChannel
CLinkEventToChangeChannel* __ct__25CLinkEventToChangeChannelFv(CLinkEventToChangeChannel* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__25CLinkEventToChangeChannel;
    __ct__Q223CChannelChangeBehaviour11CChangeInfoFv(self->channel);
    self->value = 0.0f;
    self->mode = 0;
    return self;
}

// CLinkEventToChangeChannel::ParseProperty
int ParseProperty__25CLinkEventToChangeChannelFR15CTextFileParser(CLinkEventToChangeChannel* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__25CLinkEventToChangeChannel)
        || ParseProperty__Q223CChannelChangeBehaviour11CChangeInfoFR15CTextFileParser(self->channel, parser))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CLinkEventToSpawnActor::CLinkEventToSpawnActor
CLinkEventToSpawnActor* __ct__22CLinkEventToSpawnActorFv(CLinkEventToSpawnActor* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__22CLinkEventToSpawnActor;
    self->name.data = m_EmptyData__Q25x_std6string;
    self->actor.data = m_EmptyData__Q25x_std6string;
    self->positionKind = 0;
    self->offset.Zero();
    self->rotationKind = 0;
    self->rotation.ZeroRotation();
    self->velocityKind = 0;
    self->velocity.Zero();
    self->option = 0;
    return self;
}

// CLinkEventToSpawnActor::ParseProperty
int ParseProperty__22CLinkEventToSpawnActorFR15CTextFileParser(CLinkEventToSpawnActor* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__22CLinkEventToSpawnActor))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToSpawnParticle::ParseProperty
int ParseProperty__25CLinkEventToSpawnParticleFR15CTextFileParser(CLinkEventToSpawnParticle* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__25CLinkEventToSpawnParticle))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToBounceParticle::CLinkEventToBounceParticle
CLinkEventToBounceParticle* __ct__26CLinkEventToBounceParticleFv(CLinkEventToBounceParticle* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__26CLinkEventToBounceParticle;
    self->normalMultiplier = 0.0f;
    self->tangentMultiplier = 0.0f;
    return self;
}

// CLinkEventToBounceParticle::Apply: only particles bounce.
void Apply__26CLinkEventToBounceParticleCFP6CActorP6CActorP6CActor(const CLinkEventToBounceParticle*, CActor*, CActor*, CActor*) {
}

// CLinkEventToBounceParticle::Apply
void Apply__26CLinkEventToBounceParticleCFP9CParticle(const CLinkEventToBounceParticle* self, CParticle* particle) {
    if (particle) {
        const CCollision* collision = Level__9CParticle(particle)->m_collision;
        if (collision)
            BounceEvent__9CParticleFPC10CCollisionff(particle, collision, self->normalMultiplier, self->tangentMultiplier);
    }
}

// CLinkEventToBounceParticle::ParseProperty
int ParseProperty__26CLinkEventToBounceParticleFR15CTextFileParser(CLinkEventToBounceParticle* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__26CLinkEventToBounceParticle))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToShakeScreen::CLinkEventToShakeScreen
CLinkEventToShakeScreen* __ct__23CLinkEventToShakeScreenFv(CLinkEventToShakeScreen* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__23CLinkEventToShakeScreen;
    self->time = 1.0f;
    self->inTime = 0.0f;
    self->outTime = 0.0f;
    self->magnitude = 0.5f;
    self->radius = 0.0f;
    self->edgeMagnitude = 0.0f;
    self->frequency = 1.0f;
    return self;
}

// CLinkEventToShakeScreen::Apply
void Apply__23CLinkEventToShakeScreenCFP6CActorP6CActorP6CActor(const CLinkEventToShakeScreen* self, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025E548);
    if (source)
        ActivateScreenShake__6CLevelFfUiUifffRC7vector3fff(source->level, self->time, self->shakeType, self->shakeDirections, self->magnitude,
                    self->edgeMagnitude, self->radius, source->position, self->frequency, self->inTime, self->outTime);
}

// CLinkEventToShakeScreen::Apply
void Apply__23CLinkEventToShakeScreenCFP9CParticle(const CLinkEventToShakeScreen* self, CParticle* particle) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_8025E558);
    if (particle) {
        CLevel* level = Level__9CParticle(particle);
        ActivateScreenShake__6CLevelFfUiUifffRC7vector3fff(level, self->time, self->shakeType, self->shakeDirections, self->magnitude, self->edgeMagnitude,
                    self->radius, particle->Position(), self->frequency, self->inTime, self->outTime);
    }
}

// CLinkEventToShakeScreen::ParseProperty
int ParseProperty__23CLinkEventToShakeScreenFR15CTextFileParser(CLinkEventToShakeScreen* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__23CLinkEventToShakeScreen))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToRumble::CLinkEventToRumble
CLinkEventToRumble* __ct__18CLinkEventToRumbleFv(CLinkEventToRumble* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CLinkEventToRumble;
    self->time = 1.0f;
    self->who = 0;
    return self;
}

// CLinkEventToRumble::Apply
void Apply__18CLinkEventToRumbleCFP6CActorP6CActorP6CActor(const CLinkEventToRumble* self, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025E5E8);
    if (!source)
        return;
    switch (self->who) {
    case 0:
        fn_80051CA0(source->level, source, self->intensity, self->time, self->radius, self->edgeMultiplier);
        break;
    case 1:
        ActivateRumble__6CActorFff(source, self->intensity, self->time);
        break;
    case 2:
        if (m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause > 0)
            fn_80051CC4(source->level, m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause - 1, self->intensity, self->time);
        break;
    }
}

// CLinkEventToRumble::ParseProperty
int ParseProperty__18CLinkEventToRumbleFR15CTextFileParser(CLinkEventToRumble* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CLinkEventToRumble))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToActivateRumbles::CLinkEventToActivateRumbles
CLinkEventToActivateRumbles* __ct__27CLinkEventToActivateRumblesFv(CLinkEventToActivateRumbles* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A95D8;
    self->action = 0;
    return self;
}

// CLinkEventToActivateRumbles::ParseProperty
int ParseProperty__27CLinkEventToActivateRumblesFR15CTextFileParser(CLinkEventToActivateRumbles* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__27CLinkEventToActivateRumbles))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToDamage::CLinkEventToDamage
CLinkEventToDamage* __ct__18CLinkEventToDamageFv(CLinkEventToDamage* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CLinkEventToDamage;
    self->hotPointName.Construct();
    self->damage = 1.0f;
    self->who = 0;
    self->kind = 0;
    return self;
}

// CLinkEventToDamage::ParseProperty
int ParseProperty__18CLinkEventToDamageFR15CTextFileParser(CLinkEventToDamage* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CLinkEventToDamage))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToFlashScreen::CLinkEventToFlashScreen
CLinkEventToFlashScreen* __ct__23CLinkEventToFlashScreenFv(CLinkEventToFlashScreen* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__23CLinkEventToFlashScreen;
    self->time = 1.0f;
    self->fadeInTime = 0.1f;
    self->fadeOutTime = 0.1f;
    self->radius = 0.0f;
    return self;
}

// CLinkEventToFlashScreen::Apply
void Apply__23CLinkEventToFlashScreenCFP6CActorP6CActorP6CActor(const CLinkEventToFlashScreen* self, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025E830);
    if (source)
        ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(source->level, self->red, self->green, self->blue, self->alpha, self->time, self->fadeInTime,
                    self->fadeOutTime, self->radius, source->position, 0);
}

// CLinkEventToFlashScreen::Apply
void Apply__23CLinkEventToFlashScreenCFP9CParticle(const CLinkEventToFlashScreen* self, CParticle* particle) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_8025E840);
    if (particle) {
        CLevel* level = Level__9CParticle(particle);
        ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(level, self->red, self->green, self->blue, self->alpha, self->time, self->fadeInTime,
                    self->fadeOutTime, self->radius, particle->Position(), 0);
    }
}

// CLinkEventToFlashScreen::ParseProperty
int ParseProperty__23CLinkEventToFlashScreenFR15CTextFileParser(CLinkEventToFlashScreen* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__23CLinkEventToFlashScreen))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToForceImpulse::CLinkEventToForceImpulse
CLinkEventToForceImpulse* __ct__24CLinkEventToForceImpulseFv(CLinkEventToForceImpulse* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9548;
    self->force.x = 10.0f;
    self->force.y = 10.0f;
    self->force.z = 0.0f;
    self->radius = 0.0f;
    self->centerScale = 1.0f;
    self->edgeScale = 0.0f;
    self->types = 0;
    self->verticalDirection = 0;
    self->nudgeKind = 0;
    self->nudgePower = 0.0f;
    return self;
}
}

void CLinkEventToForceImpulse::Apply(CActor*, CActor* source, CActor* target) const {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025E968);
    if (source)
        Apply__24CLinkEventToForceImpulseCFP6CActorP6CLevelRC7vector3(this, source, source->level, source->position);
}

extern "C" {
// CLinkEventToForceImpulse::Apply
void Apply__24CLinkEventToForceImpulseCFP9CParticle(const CLinkEventToForceImpulse* self, CParticle* particle) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_8025E970);
    if (particle)
        Apply__24CLinkEventToForceImpulseCFP6CActorP6CLevelRC7vector3(self, 0, Level__9CParticle(particle), particle->Position());
}

// CLinkEventToForceImpulse::ParseProperty
int ParseProperty__24CLinkEventToForceImpulseFR15CTextFileParser(CLinkEventToForceImpulse* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CLinkEventToForceImpulse))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToSetHotPoint::CLinkEventToSetHotPoint
CLinkEventToSetHotPoint* __ct__23CLinkEventToSetHotPointFv(CLinkEventToSetHotPoint* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__23CLinkEventToSetHotPoint;
    self->name.Construct();
    return self;
}

// CLinkEventToSetHotPoint::Apply
struct LocalString {
    char* data;
    LocalString() : data(m_EmptyData__Q25x_std6string) {}
    const char* Text() const { return data; }
    ~LocalString() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};

void Apply__23CLinkEventToSetHotPointCFP6CActorP6CActorP6CActor(const CLinkEventToSetHotPoint* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025E9BC, self->name.data,
                                     self->state ? lbl_8025E9D0 : lbl_8025E9D4);
    LocalString message;
    x_format__Q25x_std6stringFPCce(reinterpret_cast<LinkString*>(&message), lbl_8025E9D8, self->name.data, self->state ? lbl_8025E9F0 : lbl_8025E9F4);
    SpawnActor__6CLevelFP6CActorP6CActor(target->level, __ct__18CTimedDebugMessageFPCcf(__nw__FUi(0x340), message.Text(), 2.0f), 0);
}

// CLinkEventToSetHotPoint::ParseProperty
int ParseProperty__23CLinkEventToSetHotPointFR15CTextFileParser(CLinkEventToSetHotPoint* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__23CLinkEventToSetHotPoint))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeTexture::CLinkEventToChangeTexture
CLinkEventToChangeTexture* __ct__25CLinkEventToChangeTextureFv(CLinkEventToChangeTexture* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__25CLinkEventToChangeTexture;
    return self;
}

// CLinkEventToChangeTexture::Apply
void Apply__25CLinkEventToChangeTextureCFP6CActorP6CActorP6CActor(const CLinkEventToChangeTexture*, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025EA08);
    LogWarning__5CGameFPCce(_g_Game, lbl_8025EA10);
}

// CLinkEventToChangeTexture::ParseProperty
int ParseProperty__25CLinkEventToChangeTextureFR15CTextFileParser(CLinkEventToChangeTexture* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__25CLinkEventToChangeTexture))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeHistoryItem::CLinkEventToChangeHistoryItem
CLinkEventToChangeHistoryItem* __ct__29CLinkEventToChangeHistoryItemFv(CLinkEventToChangeHistoryItem* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__29CLinkEventToChangeHistoryItem;
    __ct__12CHistoryItemFv(&self->item);
    self->function = 0;
    self->value = 0;
    self->option = 0;
    return self;
}

// CLinkEventToChangeHistoryItem::ParseProperty
int ParseProperty__29CLinkEventToChangeHistoryItemFR15CTextFileParser(CLinkEventToChangeHistoryItem* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__29CLinkEventToChangeHistoryItem)
        || ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(&self->item, parser, lbl_8025EC98, lbl_8025ECA0))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CCopyHistoryLinkEvent::CCopyHistoryLinkEvent
CCopyHistoryLinkEvent* __ct__21CCopyHistoryLinkEventFv(CCopyHistoryLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__21CCopyHistoryLinkEvent;
    __ct__12CHistoryItemFv(&self->source);
    __ct__12CHistoryItemFv(&self->target);
    self->secondSource = 0;
    return self;
}

// CCopyHistoryLinkEvent::ParseProperty
int ParseProperty__21CCopyHistoryLinkEventFR15CTextFileParser(CCopyHistoryLinkEvent* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__21CCopyHistoryLinkEvent)
        || ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(&self->source, parser, lbl_8025ECE8, lbl_8025ECEC)
        || ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(&self->target, parser, lbl_8025ECF0, lbl_8025ECF4))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CLinkEventToGotoAnimationFrame::CLinkEventToGotoAnimationFrame
CLinkEventToGotoAnimationFrame* fn_8006E2D4(CLinkEventToGotoAnimationFrame* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9458;
    self->time = 0.0f;
    return self;
}

// CLinkEventToGotoAnimationFrame::Apply (symbols.txt has another name for it)
void ExistingFullScreenEffect(const CLinkEventToGotoAnimationFrame*, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D7A4);
}

// CLinkEventToGotoAnimationFrame::ParseProperty
int fn_8006E354(CLinkEventToGotoAnimationFrame* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025ECF8))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CPerformanceGroupLinkEvent::CPerformanceGroupLinkEvent
CPerformanceGroupLinkEvent* fn_8006E3B0(CPerformanceGroupLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__26CPerformanceGroupLinkEvent;
    self->name.Construct();
    self->action = 0;
    return self;
}

// CPerformanceGroupLinkEvent::~CPerformanceGroupLinkEvent
void __dt__26CPerformanceGroupLinkEventFv(CPerformanceGroupLinkEvent* self, int flags) {
    self->virtualTable = __vt__26CPerformanceGroupLinkEvent;
    self->name.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CPerformanceGroupLinkEvent::Apply
void Apply__26CPerformanceGroupLinkEventCFP6CActorP6CActorP6CActor(const CPerformanceGroupLinkEvent* self, CActor*, CActor*, CActor* target) {
    CLevel* level = target->level;
    CGame* game = _g_Game;
    switch (self->action) {
    case 0:
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_8025ED18, self->name.data);
        PlayPerformanceGroup__6CLevelFPCc(level, self->name.data);
        break;
    case 1:
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_8025ED30, self->name.data);
        StopPerformanceGroup__6CLevelFPCc(level, self->name.data);
        break;
    }
}

// CPerformanceGroupLinkEvent::ParseProperty
int ParseProperty__26CPerformanceGroupLinkEventFR15CTextFileParser(CPerformanceGroupLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__26CPerformanceGroupLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToFinger::CLinkEventToFinger
CLinkEventToFinger* __ct__18CLinkEventToFingerFv(CLinkEventToFinger* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CLinkEventToFinger;
    self->name.Construct();
    self->level.Construct();
    self->option = 0;
    self->kind = 0;
    return self;
}

// CLinkEventToFinger::~CLinkEventToFinger
void __dt__18CLinkEventToFingerFv(CLinkEventToFinger* self, int flags) {
    self->virtualTable = __vt__18CLinkEventToFinger;
    self->level.Destroy();
    self->name.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToFinger::ParseProperty
int ParseProperty__18CLinkEventToFingerFR15CTextFileParser(CLinkEventToFinger* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CLinkEventToFinger)) {
        result = 1;
        const VirtualEntry<ParserCompare>& compare = reinterpret_cast<VirtualEntry<ParserCompare>*>(parser->virtualTable)[11];
        if (compare.call(reinterpret_cast<char*>(parser) + compare.adjustment, lbl_8025EE44))
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, &self->level);
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CLinkEventToNotify::CLinkEventToNotify
CLinkEventToNotify* __ct__18CLinkEventToNotifyFv(CLinkEventToNotify* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CLinkEventToNotify;
    self->message.Construct();
    self->kind = 0;
    self->value = 0.0f;
    return self;
}

// CLinkEventToNotify::~CLinkEventToNotify
void __dt__18CLinkEventToNotifyFv(CLinkEventToNotify* self, int flags) {
    self->virtualTable = __vt__18CLinkEventToNotify;
    self->message.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToNotify::Apply
static inline const char* TextOrNull(const LinkString& string) {
    if (string.Length() == 0)
        return 0;
    return string.data;
}

void Apply__18CLinkEventToNotifyCFP6CActorP6CActorP6CActor(const CLinkEventToNotify* self, CActor* sender, CActor* source, CActor* target) {
    CActor* subject = 0;
    switch (self->kind) {
    case 0:
        subject = sender;
        break;
    case 1:
        if (source->link)
            subject = __opP6CActor__Ct8safe_ptr1Z6CActor(source->link + 0x24);
        break;
    }
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025EE98);
    const char* message = TextOrNull(self->message);
    typedef void (*Notify)(char*, CActor*, CActor*, const char*, float);
    const VirtualEntry<Notify>& entry = reinterpret_cast<VirtualEntry<Notify>*>(target->virtualTable)[43];
    entry.call(reinterpret_cast<char*>(target) + entry.adjustment, source, subject, message, self->value);
}

// CLinkEventToNotify::ParseProperty
int ParseProperty__18CLinkEventToNotifyFR15CTextFileParser(CLinkEventToNotify* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CLinkEventToNotify))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangePath::CLinkEventToChangePath
CLinkEventToChangePath* __ct__22CLinkEventToChangePathFv(CLinkEventToChangePath* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__22CLinkEventToChangePath;
    self->newPath.Construct();
    self->action = 0;
    self->node = 0;
    return self;
}

// CLinkEventToChangePath::~CLinkEventToChangePath
void __dt__22CLinkEventToChangePathFv(CLinkEventToChangePath* self, int flags) {
    self->virtualTable = __vt__22CLinkEventToChangePath;
    self->newPath.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToChangePath::ParseProperty
int ParseProperty__22CLinkEventToChangePathFR15CTextFileParser(CLinkEventToChangePath* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__22CLinkEventToChangePath))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeCamera::~CLinkEventToChangeCamera
void __dt__24CLinkEventToChangeCameraFv(CLinkEventToChangeCamera* self, int flags) {
    self->virtualTable = __vt__24CLinkEventToChangeCamera;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToChangeCamera::ParseProperty
int ParseProperty__24CLinkEventToChangeCameraFR15CTextFileParser(CLinkEventToChangeCamera* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CLinkEventToChangeCamera))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CPortalLinkEvent::CPortalLinkEvent
CPortalLinkEvent* __ct__16CPortalLinkEventFv(CPortalLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__16CPortalLinkEvent;
    self->action = 0;
    return self;
}

// CPortalLinkEvent::~CPortalLinkEvent
void __dt__16CPortalLinkEventFv(CPortalLinkEvent* self, int flags) {
    self->virtualTable = __vt__16CPortalLinkEvent;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CPortalLinkEvent::ParseProperty
int ParseProperty__16CPortalLinkEventFR15CTextFileParser(CPortalLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__16CPortalLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeLevel::CLinkEventToChangeLevel
CLinkEventToChangeLevel* __ct__23CLinkEventToChangeLevelFv(CLinkEventToChangeLevel* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__23CLinkEventToChangeLevel;
    self->levelName.Construct();
    self->entryName.Construct();
    self->action = 0;
    self->option = 0;
    return self;
}

// CLinkEventToChangeLevel::~CLinkEventToChangeLevel
void __dt__23CLinkEventToChangeLevelFv(CLinkEventToChangeLevel* self, int flags) {
    self->virtualTable = __vt__23CLinkEventToChangeLevel;
    self->entryName.Destroy();
    self->levelName.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToChangeLevel::ParseProperty
int ParseProperty__23CLinkEventToChangeLevelFR15CTextFileParser(CLinkEventToChangeLevel* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__23CLinkEventToChangeLevel)) {
        result = 1;
        const VirtualEntry<ParserCompare>& compare = reinterpret_cast<VirtualEntry<ParserCompare>*>(parser->virtualTable)[11];
        if (compare.call(reinterpret_cast<char*>(parser) + compare.adjustment, lbl_8025F5AC))
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, &self->levelName);
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CActorGroupLinkEvent::CActorGroupLinkEvent
CActorGroupLinkEvent* __ct__20CActorGroupLinkEventFv(CActorGroupLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__20CActorGroupLinkEvent;
    self->group.Construct();
    self->action = 0;
    return self;
}

// CActorGroupLinkEvent::~CActorGroupLinkEvent
void __dt__20CActorGroupLinkEventFv(CActorGroupLinkEvent* self, int flags) {
    self->virtualTable = __vt__20CActorGroupLinkEvent;
    self->group.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CActorGroupLinkEvent::ParseProperty
int ParseProperty__20CActorGroupLinkEventFR15CTextFileParser(CActorGroupLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__20CActorGroupLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CTimeWarpLinkEvent::CTimeWarpLinkEvent
CTimeWarpLinkEvent* __ct__18CTimeWarpLinkEventFv(CTimeWarpLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CTimeWarpLinkEvent;
    self->duration = 0.0f;
    self->change = 0.0f;
    self->offset = 0.0f;
    return self;
}

// CTimeWarpLinkEvent::~CTimeWarpLinkEvent
void __dt__18CTimeWarpLinkEventFv(CTimeWarpLinkEvent* self, int flags) {
    self->virtualTable = __vt__18CTimeWarpLinkEvent;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CTimeWarpLinkEvent::Apply
void Apply__18CTimeWarpLinkEventCFP6CActorP6CActorP6CActor(const CTimeWarpLinkEvent* self, CActor*, CActor* source, CActor*) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_8025F66C);
    ActivateTimeWarp__6CLevelFfff(source->level, self->duration, self->change, self->offset);
}

// CTimeWarpLinkEvent::ParseProperty
int ParseProperty__18CTimeWarpLinkEventFR15CTextFileParser(CTimeWarpLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CTimeWarpLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeController::CLinkEventToChangeController
CLinkEventToChangeController* __ct__28CLinkEventToChangeControllerFv(CLinkEventToChangeController* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__28CLinkEventToChangeController;
    self->targetAction = 0;
    self->playerAction = 0;
    self->controller = 0;
    return self;
}

// CLinkEventToChangeController::ParseProperty
int ParseProperty__28CLinkEventToChangeControllerFR15CTextFileParser(CLinkEventToChangeController* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__28CLinkEventToChangeController)) {
        result = 1;
        if (self->controller > 8)
            self->controller = -1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CFocusLinkEvent::CFocusLinkEvent
CFocusLinkEvent* __ct__15CFocusLinkEventFv(CFocusLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__15CFocusLinkEvent;
    self->action = 0;
    self->option = 0;
    self->time = 0.0f;
    self->controller = 0;
    return self;
}

// CFocusLinkEvent::ParseProperty
int ParseProperty__15CFocusLinkEventFR15CTextFileParser(CFocusLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__15CFocusLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToMove::CLinkEventToMove
CLinkEventToMove* __ct__16CLinkEventToMoveFv(CLinkEventToMove* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__16CLinkEventToMove;
    __ct__Q214CMoveBehaviour9CMoveInfoFv(self->move);
    self->hotPoint.Construct();
    return self;
}

// CLinkEventToMove::~CLinkEventToMove
void __dt__16CLinkEventToMoveFv(CLinkEventToMove* self, int flags) {
    self->virtualTable = __vt__16CLinkEventToMove;
    self->hotPoint.Destroy();
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToMove::ParseProperty
int ParseProperty__16CLinkEventToMoveFR15CTextFileParser(CLinkEventToMove* self, CTextFileParser* parser) {
    if (ParseProperty__Q214CMoveBehaviour9CMoveInfoFR15CTextFileParser(self->move, parser)
        || GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__16CLinkEventToMove))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CVelocityLinkEvent::CVelocityLinkEvent
CVelocityLinkEvent* __ct__18CVelocityLinkEventFv(CVelocityLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CVelocityLinkEvent;
    self->action = 0;
    self->to = 0;
    self->parameter = 0;
    self->time = 0.0f;
    self->speed = 0.0f;
    self->ok = 0;
    self->velocity.Set(0.0f);
    self->option = 0;
    return self;
}

// CVelocityLinkEvent::~CVelocityLinkEvent
void __dt__18CVelocityLinkEventFv(CVelocityLinkEvent* self, int flags) {
    self->virtualTable = __vt__18CVelocityLinkEvent;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CVelocityLinkEvent::ParseProperty
int ParseProperty__18CVelocityLinkEventFR15CTextFileParser(CVelocityLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CVelocityLinkEvent)) {
        result = 1;
        const VirtualEntry<ParserCompare>& compare = reinterpret_cast<VirtualEntry<ParserCompare>*>(parser->virtualTable)[11];
        if (compare.call(reinterpret_cast<char*>(parser) + compare.adjustment, lbl_8025FA64))
            self->action++;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CLinkEventToTurn::CLinkEventToTurn
CLinkEventToTurn* __ct__16CLinkEventToTurnFv(CLinkEventToTurn* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__16CLinkEventToTurn;
    __ct__Q214CTurnBehaviour9CTurnInfoFv(&self->turn);
    return self;
}

// CLinkEventToTurn::~CLinkEventToTurn
void __dt__16CLinkEventToTurnFv(CLinkEventToTurn* self, int flags) {
    self->virtualTable = __vt__16CLinkEventToTurn;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

// CLinkEventToTurn::Apply
void Apply__16CLinkEventToTurnCFP6CActorP6CActorP6CActor(const CLinkEventToTurn* self, CActor* sender, CActor* source, CActor* target) {
    CActor* actor;
    CActor* towards;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025FB30);
    GetActors__Q214CTurnBehaviour9CTurnInfoCFRP6CActorRP6CActorP6CActorP6CActorP6CActor(&self->turn, &actor, &towards, sender, source, target);
    if (actor) {
        if (self->turn.time <= 0.0f) {
            Turn__Q214CTurnBehaviour9CTurnInfoCFR6CActorPC6CActor(&self->turn, actor, towards);
        } else {
            CBehaviour* behaviour = __ct__14CTurnBehaviourFRCQ214CTurnBehaviour9CTurnInfoP6CActorP6CActor(__nw__19CGameClassAllocatorUi(0x84), &self->turn, actor, towards);
            AddBehaviour__6CActorFP10CBehaviouri(actor, behaviour, 1);
        }
    }
}

// CLinkEventToTurn::ParseProperty
int ParseProperty__16CLinkEventToTurnFR15CTextFileParser(CLinkEventToTurn* self, CTextFileParser* parser) {
    if (fn_80113490(&self->turn, parser)
        || GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__16CLinkEventToTurn))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CPublicSettingsLinkEvent::CPublicSettingsLinkEvent
CPublicSettingsLinkEvent* __ct__24CPublicSettingsLinkEventFv(CPublicSettingsLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__24CPublicSettingsLinkEvent;
    return self;
}

// CPublicSettingsLinkEvent::~CPublicSettingsLinkEvent
void __dt__24CPublicSettingsLinkEventFv(CPublicSettingsLinkEvent* self, int flags) {
    self->virtualTable = __vt__24CPublicSettingsLinkEvent;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}

void CPublicSettingsLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    unsigned int settings = target->settings;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025FB48);
    if (on)
        settings |= on;
    if (off)
        settings &= ~off;
    SetPublicSettings__6CActorFUi(target, settings);
}

extern "C" {
// CPublicSettingsLinkEvent::ParseProperty
int ParseProperty__24CPublicSettingsLinkEventFR15CTextFileParser(CPublicSettingsLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CPublicSettingsLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CMaterialLinkEvent::CMaterialLinkEvent
CMaterialLinkEvent* __ct__18CMaterialLinkEventFv(CMaterialLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CMaterialLinkEvent;
    self->materialName.Construct();
    self->actions = 0;
    self->alpha = 0.0f;
    self->frame = 0;
    return self;
}

// CMaterialLinkEvent::Apply
void Apply__18CMaterialLinkEventCFP6CActorP6CActorP6CActor(const CMaterialLinkEvent* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025FBE0, self->materialName.data);
    int material = MaterialIndex__6CActorCFPCc(target, self->materialName.data);
    if (material < 0) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8025FBEC, self->materialName.data);
        return;
    }
    if (self->actions & 1)
        SetMaterialVisibility__6CActorFif(target, material, self->alpha);
    if (self->actions & 2)
        SetMaterialPlayAndHoldAtFrame__6CActorFii(target, material, self->frame);
}

// CMaterialLinkEvent::ParseProperty
int ParseProperty__18CMaterialLinkEventFR15CTextFileParser(CMaterialLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CMaterialLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeFog::CLinkEventToChangeFog
CLinkEventToChangeFog* __ct__21CLinkEventToChangeFogFv(CLinkEventToChangeFog* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9158;
    __ct__4CFogFv(self->fog);
    self->action = 0;
    return self;
}

// CLinkEventToChangeFog::ParseProperty
int ParseProperty__21CLinkEventToChangeFogFR15CTextFileParser(CLinkEventToChangeFog* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025FC10)
        || ParseProperty__4CFogFR15CTextFileParser(self->fog, parser))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CLinkEventToProcessSound::CLinkEventToProcessSound
CLinkEventToProcessSound* __ct__24CLinkEventToProcessSoundFv(CLinkEventToProcessSound* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__24CLinkEventToProcessSound;
    self->channel = 2;
    self->volume = 0.0f;
    self->function = 0;
    return self;
}

// CLinkEventToProcessSound::ParseProperty
int ParseProperty__24CLinkEventToProcessSoundFR15CTextFileParser(CLinkEventToProcessSound* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CLinkEventToProcessSound))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeSoundProperties::CLinkEventToChangeSoundProperties
CLinkEventToChangeSoundProperties* __ct__33CLinkEventToChangeSoundPropertiesFv(CLinkEventToChangeSoundProperties* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__33CLinkEventToChangeSoundProperties;
    self->soundId = 0;
    self->variable = 0;
    self->value = 0;
    return self;
}

// CLinkEventToChangeSoundProperties::Apply
void Apply__33CLinkEventToChangeSoundPropertiesCFP6CActorP6CActorP6CActor(const CLinkEventToChangeSoundProperties* self, CActor*, CActor*, CActor*) {
    void* instance = AAA_GetDefaultAudioInstance(self->soundId);
    if (instance) {
        int code = AAA_SetInstanceVariance(instance, self->variable, self->value);
        if (code < 0)
            LogWarning__5CGameFPCce(_g_Game, lbl_8025FCC0, self->soundId, self->variable, self->value, code);
    }
}

// CLinkEventToChangeSoundProperties::ParseProperty
int ParseProperty__33CLinkEventToChangeSoundPropertiesFR15CTextFileParser(CLinkEventToChangeSoundProperties* self, CTextFileParser* parser) {
    int result = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__33CLinkEventToChangeSoundProperties);
    if (!result)
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventToChangeKeySequence::CLinkEventToChangeKeySequence
CLinkEventToChangeKeySequence* __ct__29CLinkEventToChangeKeySequenceFv(CLinkEventToChangeKeySequence* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__29CLinkEventToChangeKeySequence;
    self->sequence.Construct();
    self->action = 0;
    return self;
}

// CLinkEventToChangeKeySequence::ParseProperty
int ParseProperty__29CLinkEventToChangeKeySequenceFR15CTextFileParser(CLinkEventToChangeKeySequence* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__29CLinkEventToChangeKeySequence))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventRegisterToSpringManager::CLinkEventRegisterToSpringManager
CLinkEventRegisterToSpringManager* __ct__33CLinkEventRegisterToSpringManagerFv(CLinkEventRegisterToSpringManager* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__33CLinkEventRegisterToSpringManager;
    self->mass = 1.0f;
    self->damping = 0.4f;
    self->springId = 0;
    return self;
}

// CLinkEventRegisterToSpringManager::Apply
void Apply__33CLinkEventRegisterToSpringManagerCFP6CActorP6CActorP6CActor(const CLinkEventRegisterToSpringManager* self, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025FDE0);
    RegisterActor__14CSpringManagerFP6CActoriff(target, source, self->springId, self->damping, self->mass);
}

// CLinkEventRegisterToSpringManager::ParseProperty
int ParseProperty__33CLinkEventRegisterToSpringManagerFR15CTextFileParser(CLinkEventRegisterToSpringManager* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__33CLinkEventRegisterToSpringManager))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CVideoStreamLinkEvent::CVideoStreamLinkEvent
CVideoStreamLinkEvent* __ct__21CVideoStreamLinkEventFv(CVideoStreamLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__21CVideoStreamLinkEvent;
    self->videoName.Construct();
    self->action = 0;
    self->volume = 1.0f;
    self->function = 0;
    return self;
}

// CVideoStreamLinkEvent::ParseProperty
int ParseProperty__21CVideoStreamLinkEventFR15CTextFileParser(CVideoStreamLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__21CVideoStreamLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CCalculatorLinkEvent::CCalculatorLinkEvent
CCalculatorLinkEvent* __ct__20CCalculatorLinkEventFv(CCalculatorLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__20CCalculatorLinkEvent;
    self->expression.Construct();
    __ct__12CHistoryItemFv(&self->item);
    self->unknown34 = 0;
    self->unknown40 = 0;
    self->unknown44 = 0;
    return self;
}

// CMemoryUnitLinkEvent::CMemoryUnitLinkEvent
CMemoryUnitLinkEvent* __ct__20CMemoryUnitLinkEventFv(CMemoryUnitLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__20CMemoryUnitLinkEvent;
    __ct__12CHistoryItemFv(&self->item);
    self->fileName.Construct();
    self->unit = 0;
    self->action = 0;
    self->value = 0;
    return self;
}
}

void CMemoryUnitLinkEvent::SetActions(int newAction, const char* newFileName) {
    action = newAction;
    __as__Q25x_std6stringFPCc(&fileName, newFileName);
}

extern "C" {
// Forgets the pending action of the memory unit if this event asked for it.
void RemoveMemoryUnitCallbacks__20CMemoryUnitLinkEventFP6CLevel(CLinkEvent* self) {
    CGame::MemoryUnitState* state = _g_Game->memoryUnit;
    if (state->current && *state->current == self)
        state->pending = 0;
}

// CMemoryUnitLinkEvent::ParseProperty
int ParseProperty__20CMemoryUnitLinkEventFR15CTextFileParser(CMemoryUnitLinkEvent* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__20CMemoryUnitLinkEvent)
        || ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(&self->item, parser, lbl_8025FF14, lbl_8025FF18))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CWidgetSubstitutionLinkEvent::CWidgetSubstitutionLinkEvent
CWidgetSubstitutionLinkEvent* __ct__28CWidgetSubstitutionLinkEventFv(CWidgetSubstitutionLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A8FA8;
    __ct__17CTextSubstitutionFv(&self->substitution);
    self->actions = 0;
    return self;
}
}

static inline bool IsWidget(CActor* actor) {
    typedef const int* (*TypeInfo)(char*);
    const VirtualEntry<TypeInfo>& entry = reinterpret_cast<VirtualEntry<TypeInfo>*>(actor->virtualTable)[1];
    const int* type = entry.call(reinterpret_cast<char*>(actor) + entry.adjustment);
    const int* wanted = m_dynamic_cast_info__7CWidget;
    return wanted == type
        || (type
            && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                wanted, *type));
}

void CWidgetSubstitutionLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CWidget* widget = target && IsWidget(target) ? reinterpret_cast<CWidget*>(target) : 0;
    if (!widget) {
        LogWarning__5CGameFPCce(_g_Game, lbl_802600A4);
        return;
    }
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_802600DC);
    if (actions & 2)
        ClearSubstitutions__7CWidgetFv(reinterpret_cast<CActor*>(widget));
    if (actions & 1) {
        CTextSubstitution* copy = new CTextSubstitution(substitution);
        widget->AddTextSubstitution(copy);
    }
}

extern "C" {
// CWidgetSubstitutionLinkEvent::ParseProperty
int ParseProperty__28CWidgetSubstitutionLinkEventFR15CTextFileParser(CWidgetSubstitutionLinkEvent* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_802600F0)
        || ParseProperty__17CTextSubstitutionFR15CTextFileParser(&self->substitution, parser))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

CLinkEventLightningStrike* __ct__25CLinkEventLightningStrikeFv(void* memory);

// CLinkEventLightningStrike::Make
CLinkEventLightningStrike* Make__25CLinkEventLightningStrikeFv() {
    return __ct__25CLinkEventLightningStrikeFv(__nw__19CGameClassAllocatorUi(sizeof(CLinkEventLightningStrike)));
}

// CLinkEventLightningStrike::CLinkEventLightningStrike
CLinkEventLightningStrike* __ct__25CLinkEventLightningStrikeFv(void* memory) {
    CLinkEventLightningStrike* self = static_cast<CLinkEventLightningStrike*>(memory);
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__25CLinkEventLightningStrike;
    self->shapeName.Construct();
    self->texturePath.Construct();
    self->particleName.Construct();
    self->swayScale = lbl_80268ACC;
    self->swayVariance = lbl_80268AD0;
    self->segmentLength = lbl_80268AD4;
    self->segmentLengthVariance = lbl_80268AD8;
    self->maximumBranchFactor = lbl_80268ADC;
    self->lifeTime = -1;
    self->minimumSegmentsPerBolt = lbl_80268AE0;
    self->maximumSegmentsPerBolt = lbl_80268AE4;
    self->minimumSubBoltSegments = lbl_80268AE8;
    self->maximumSubBoltSegments = lbl_80268AEC;
    self->singleBolt = 0;
    self->turnOn = 1;
    return self;
}

// CLinkEventLightningStrike::ParseProperty
int ParseProperty__25CLinkEventLightningStrikeFR15CTextFileParser(CLinkEventLightningStrike* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__25CLinkEventLightningStrike))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLanguageLinkEvent::CLanguageLinkEvent
CLanguageLinkEvent* __ct__18CLanguageLinkEventFv(CLanguageLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__18CLanguageLinkEvent;
    self->actions = 0;
    self->language = 0;
    return self;
}

// CLanguageLinkEvent::~CLanguageLinkEvent
void __dt__18CLanguageLinkEventFv(CLanguageLinkEvent* self, int flags) {
    self->virtualTable = __vt__18CLanguageLinkEvent;
    __dt__10CLinkEventFv(self, 0);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}

void CLanguageLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    if ((actions & 1) && language) {
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_80260290, Info__9LanguagesFQ29Languages12LanguageType(language)->name);
        game->SetLanguage(language);
    }
}

extern "C" {
// CLanguageLinkEvent::ParseProperty
int ParseProperty__18CLanguageLinkEventFR15CTextFileParser(CLanguageLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CLanguageLinkEvent))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CInstanceValueLinkEvent::CInstanceValueLinkEvent
CInstanceValueLinkEvent* __ct__23CInstanceValueLinkEventFv(CInstanceValueLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A9848;
    self->action = 0;
    self->value = 0;
    return self;
}

// CInstanceValueLinkEvent::ParseProperty
int ParseProperty__23CInstanceValueLinkEventFR15CTextFileParser(CInstanceValueLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__23CInstanceValueLinkEvent)) {
        result = 1;
        const VirtualEntry<ParserCompare>& compare = reinterpret_cast<VirtualEntry<ParserCompare>*>(parser->virtualTable)[11];
        if (compare.call(reinterpret_cast<char*>(parser) + compare.adjustment, lbl_8025D5F4))
            self->action++;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}

// CLinkEventToSetSoundMode::CLinkEventToSetSoundMode
CLinkEventToSetSoundMode* __ct__24CLinkEventToSetSoundModeFv(CLinkEventToSetSoundMode* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__24CLinkEventToSetSoundMode;
    self->mode = 2;
    self->function = 0;
    self->headphonesActive = 0;
    return self;
}

// CLinkEventToSetSoundMode::Apply
static inline const float& InstanceValue(const CLevel* level, int index) { return reinterpret_cast<const float*>(level->m_calculator)[index]; }

void Apply__24CLinkEventToSetSoundModeCFP6CActorP6CActorP6CActor(const CLinkEventToSetSoundMode* self, CActor*, CActor*, CActor* target) {
    if (!target)
        return;
    CLevel* level = target->level;
    if (!level)
        return;
    int mode = 2;
    if (self->function == 0)
        mode = self->mode;
    else if (self->function >= 0) {
        if (self->function <= 5)
            mode = (int)InstanceValue(level, self->function);
    }
    switch (mode) {
    case 0:
        AAA_SetSpeakerConfiguration(0, self->headphonesActive != 0);
        OSSetSoundMode(0);
        break;
    case 1:
        AAA_SetSpeakerConfiguration(1, self->headphonesActive != 0);
        OSSetSoundMode(1);
        break;
    case 2:
        AAA_SetSpeakerConfiguration(2, self->headphonesActive != 0);
        OSSetSoundMode(1);
        break;
    default:
        AAA_SetSpeakerConfiguration(2, self->headphonesActive != 0);
        OSSetSoundMode(1);
        break;
    }
}

// CLinkEventToSetSoundMode::ParseProperty
int ParseProperty__24CLinkEventToSetSoundModeFR15CTextFileParser(CLinkEventToSetSoundMode* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CLinkEventToSetSoundMode))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// CLinkEventMorphExpression::CLinkEventMorphExpression
CLinkEventMorphExpression* __ct__25CLinkEventMorphExpressionFv(CLinkEventMorphExpression* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__25CLinkEventMorphExpression;
    self->name.data = m_EmptyData__Q25x_std6string;
    self->expression.Clear();
    self->action = 0;
    self->expression.target = -1;
    self->expression.source = 1;
    self->expression.weights[0] = 0.0f;
    self->expression.weights[1] = 0.0f;
    self->expression.weights[2] = 0.0f;
    self->expression.weights[3] = 0.0f;
    return self;
}

// CTextLinkEvent::CTextLinkEvent
CTextLinkEvent* __ct__14CTextLinkEventFv(CTextLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = __vt__14CTextLinkEvent;
    __ct__7CTextIdFv(&self->text);
    self->actions = 0;
    return self;
}

// CTextLinkEvent::Apply
void Apply__14CTextLinkEventCFP6CActorP6CActorP6CActor(const CTextLinkEvent* self, CActor*, CActor*, CActor*) {
    CTextGroup* group = Group__11CTextGroupsCFs(_g_Game->textGroups, self->text.group);
    if ((self->actions & 2) && group)
        group->Unload();
    if ((self->actions & 1) && group)
        Load__10CTextGroupFPCc(group, 0);
}

// CTextLinkEvent::ParseProperty
int ParseProperty__14CTextLinkEventFR15CTextFileParser(CTextLinkEvent* self, CTextFileParser* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80260624)
        || ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(&self->text, parser, lbl_8025FFF4, lbl_8025FFFC))
        return 1;
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}

// CFollowingParticlesLinkEvent::CFollowingParticlesLinkEvent
CFollowingParticlesLinkEvent* fn_800707DC(CFollowingParticlesLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->virtualTable = lbl_802A8EB8;
    self->action = 0;
    return self;
}

// CFollowingParticlesLinkEvent::Apply
void fn_80070820(const CFollowingParticlesLinkEvent* self, CActor*, CActor*, CActor* target) {
    if (self->action == 0)
        EndFollowingParticles__6CActorFv(target);
}

// CFollowingParticlesLinkEvent::ParseProperty
int fn_80070850(CFollowingParticlesLinkEvent* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80260644))
        result = 1;
    else
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    return result;
}

// Runs the static initializers of the original file (fn_8006AFA8 is in its first part).
void fn_800708AC() {
    fn_8006AFA8(1, 0xFFFF);
}
}
