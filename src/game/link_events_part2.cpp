// Vexx (GJXP51) - link events, last part: constructors, parsers and the smaller events. 0x8006C578 - 0x800708D8.
// PredefinedLinkEvents.cpp of the original has all four parts.
#include "game/predefined_link_events_parts.hpp"

extern "C" {
extern const CProperty lbl_8025DB2C[];
extern const CProperty lbl_8025ECF8[];
extern const CProperty lbl_8025FC10[];
extern const CProperty lbl_802600F0[];
extern const CProperty lbl_80260624[];
extern const CProperty lbl_80260644[];
extern const CProperty m_MemberProperties__15CFocusLinkEvent[];
extern const CProperty m_MemberProperties__16CLinkEventToMove[];
extern const CProperty m_MemberProperties__16CLinkEventToTurn[];
extern const CProperty m_MemberProperties__16CPortalLinkEvent[];
extern const CProperty m_MemberProperties__18CLanguageLinkEvent[];
extern const CProperty m_MemberProperties__18CLinkEventToAttach[];
extern const CProperty m_MemberProperties__18CLinkEventToDamage[];
extern const CProperty m_MemberProperties__18CLinkEventToFinger[];
extern const CProperty m_MemberProperties__18CLinkEventToNotify[];
extern const CProperty m_MemberProperties__18CLinkEventToRumble[];
extern const CProperty m_MemberProperties__18CMaterialLinkEvent[];
extern const CProperty m_MemberProperties__18CTimeWarpLinkEvent[];
extern const CProperty m_MemberProperties__18CVelocityLinkEvent[];
extern const CProperty m_MemberProperties__20CActorGroupLinkEvent[];
extern const CProperty m_MemberProperties__20CMemoryUnitLinkEvent[];
extern const CProperty m_MemberProperties__21CCopyHistoryLinkEvent[];
extern const CProperty m_MemberProperties__21CVideoStreamLinkEvent[];
extern const CProperty m_MemberProperties__22CLinkEventToChangeMode[];
extern const CProperty m_MemberProperties__22CLinkEventToChangePath[];
extern const CProperty m_MemberProperties__22CLinkEventToSpawnActor[];
extern const CProperty m_MemberProperties__23CInstanceValueLinkEvent[];
extern const CProperty m_MemberProperties__23CLinkEventToChangeLevel[];
extern const CProperty m_MemberProperties__23CLinkEventToFlashScreen[];
extern const CProperty m_MemberProperties__23CLinkEventToSetHotPoint[];
extern const CProperty m_MemberProperties__23CLinkEventToShakeScreen[];
extern const CProperty m_MemberProperties__24CLinkEventToChangeCamera[];
extern const CProperty m_MemberProperties__24CLinkEventToForceImpulse[];
extern const CProperty m_MemberProperties__24CLinkEventToProcessSound[];
extern const CProperty m_MemberProperties__24CLinkEventToSetSoundMode[];
extern const CProperty m_MemberProperties__24CPublicSettingsLinkEvent[];
extern const CProperty m_MemberProperties__25CLinkEventLightningStrike[];
extern const CProperty m_MemberProperties__25CLinkEventToChangeChannel[];
extern const CProperty m_MemberProperties__25CLinkEventToChangeCounter[];
extern const CProperty m_MemberProperties__25CLinkEventToChangeTexture[];
extern const CProperty m_MemberProperties__25CLinkEventToSpawnParticle[];
extern const CProperty m_MemberProperties__26CLinkEventToBounceParticle[];
extern const CProperty m_MemberProperties__26CLinkEventToDisplayMessage[];
extern const CProperty m_MemberProperties__26CPerformanceGroupLinkEvent[];
extern const CProperty m_MemberProperties__27CLinkEventToActivateRumbles[];
extern const CProperty m_MemberProperties__27CLinkEventToChangeTimeOfDay[];
extern const CProperty m_MemberProperties__27CLinkEventToConnectChannels[];
extern const CProperty m_MemberProperties__28CLinkEventToChangeController[];
extern const CProperty m_MemberProperties__29CLinkEventToChangeHistoryItem[];
extern const CProperty m_MemberProperties__29CLinkEventToChangeKeySequence[];
extern const CProperty m_MemberProperties__30CLinkEventToDisconnectChannels[];
extern const CProperty m_MemberProperties__31CLinkEventToSetShadowParameters[];
extern const CProperty m_MemberProperties__33CLinkEventRegisterToSpringManager[];
extern const CProperty m_MemberProperties__33CLinkEventToChangeSoundProperties[];
extern const char lbl_8025D4E0[];
extern const char lbl_8025D5F4[];
extern const char lbl_8025D7A4[];
extern const char lbl_8025DB18[];
extern const char lbl_8025DB4C[];
extern const char lbl_8025DB60[];
extern const char lbl_8025DB74[];
extern const char lbl_8025DB80[];
extern const char lbl_8025DBD4[];
extern const char lbl_8025DBF8[];
extern const char lbl_8025DCDC[];
extern const char lbl_8025DCE4[];
extern const char lbl_8025DCF8[];
extern const char lbl_8025DD28[];
extern const char lbl_8025DECC[];
extern const char lbl_8025DEE4[];
extern const char lbl_8025DEFC[];
extern const char lbl_8025E548[];
extern const char lbl_8025E558[];
extern const char lbl_8025E5E8[];
extern const char lbl_8025E830[];
extern const char lbl_8025E840[];
extern const char lbl_8025E968[];
extern const char lbl_8025E970[];
extern const char lbl_8025E9BC[];
extern const char lbl_8025E9D0[];
extern const char lbl_8025E9D4[];
extern const char lbl_8025E9D8[];
extern const char lbl_8025E9F0[];
extern const char lbl_8025E9F4[];
extern const char lbl_8025EA08[];
extern const char lbl_8025EA10[];
extern const char lbl_8025EC98[];
extern const char lbl_8025ECA0[];
extern const char lbl_8025ECE8[];
extern const char lbl_8025ECEC[];
extern const char lbl_8025ECF0[];
extern const char lbl_8025ECF4[];
extern const char lbl_8025ED18[];
extern const char lbl_8025ED30[];
extern const char lbl_8025EE44[];
extern const char lbl_8025EE98[];
extern const char lbl_8025F5AC[];
extern const char lbl_8025F66C[];
extern const char lbl_8025FA64[];
extern const char lbl_8025FB30[];
extern const char lbl_8025FB48[];
extern const char lbl_8025FBE0[];
extern const char lbl_8025FBEC[];
extern const char lbl_8025FCC0[];
extern const char lbl_8025FDE0[];
extern const char lbl_8025FF14[];
extern const char lbl_8025FF18[];
extern const char lbl_8025FFF4[];
extern const char lbl_8025FFFC[];
extern const char lbl_802600A4[];
extern const char lbl_802600DC[];
extern const char lbl_80260290[];
extern const float lbl_80268ACC, lbl_80268AD0, lbl_80268AD4, lbl_80268AD8;                // of CLightning: the values of a new one
extern const int lbl_80268ADC, lbl_80268AE0, lbl_80268AE4, lbl_80268AE8, lbl_80268AEC;

void x_format__Q25x_std6stringFPCce(x_std::string* result, const char* format, ...);
void* AAA_GetDefaultAudioInstance(int soundId);
int AAA_SetInstanceVariance(void* instance, int variable, int value);
void AAA_SetSpeakerConfiguration(int configuration, int headphones);
void OSSetSoundMode(int stereo);
void fn_8006AFA8(int initialize, int priority);
extern struct {
    char unknown0[32];
    int m_showsShadows;  // 32
} Rendering__13DebugSettings;
}

static inline void SetVector(vector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}
static inline void SetVector(radian3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}
static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
static inline void SetAll(vector3& v, float value) { v.x = v.y = v.z = value; }

CLinkEventToChangeMode::CLinkEventToChangeMode() {
    m_who = 0;
    m_usesParent = 0;
    m_defaultMode = lbl_8025D4E0;
}

int CLinkEventToChangeMode::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__22CLinkEventToChangeMode))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToTriggerName::CLinkEventToTriggerName() {}

void CLinkEventToTriggerName::Apply(CActor*, CActor* source, CActor* target) const {
    const char* name = m_name.c_str();
    _g_Game->NarrateLink(target, lbl_8025DB18, name);
    target->HandleCause(6, source, name);
}

int CLinkEventToTriggerName::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, lbl_8025DB2C))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToSetShadowParameters::CLinkEventToSetShadowParameters() {
    m_action = 0;
    m_upperLimit = 0.0f;
    m_lowerLimit = 0.0f;
}

// CLinkEventToSetShadowParameters::Apply
static inline void SetLimits(CShadowManager* shadows, float upper, float lower) {
    shadows->m_upperLimit = upper;
    shadows->m_lowerLimit = lower;
}

void CLinkEventToSetShadowParameters::Apply(CActor*, CActor*, CActor* target) const {
    CShadowManager* shadows = _g_pMaterialManager->m_shadows;
    if (!shadows)
        return;
    switch (m_action) {
    case 0:
        SetLimits(shadows, m_upperLimit, m_lowerLimit);
        _g_Game->NarrateLink(target, lbl_8025DB4C);
        break;
    case 1:
        shadows->ResetLimits();
        _g_Game->NarrateLink(target, lbl_8025DB60);
        break;
    case 2:
        Rendering__13DebugSettings.m_showsShadows = 1;
        _g_Game->NarrateLink(target, lbl_8025DB74);
        break;
    case 3:
        Rendering__13DebugSettings.m_showsShadows = 0;
        _g_Game->NarrateLink(target, lbl_8025DB80);
        break;
    }
}

int CLinkEventToSetShadowParameters::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__31CLinkEventToSetShadowParameters))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToDisplayMessage::CLinkEventToDisplayMessage() {
    m_time = 5.0f;
    m_scale = 1.0f;
    m_screenX = 0.0f;
    m_screenY = 0.0f;
    m_horizontal = 0;
    m_vertical = 0;
}

void CLinkEventToDisplayMessage::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025DBD4, m_time, m_text.c_str());
    CLevel* level = target->m_level;
    level->SpawnActor(new CTextMessage(m_text.c_str(), m_time, m_scale, m_font, m_horizontal,
                    m_screenX, m_screenY, m_vertical), 0);
}

void CLinkEventToDisplayMessage::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, lbl_8025DBF8, m_time, m_text.c_str());
    CLevel* level = particle->Level();
    level->SpawnActor(new CTextMessage(m_text.c_str(), m_time, m_scale, m_font, m_horizontal, m_screenX, m_screenY, m_vertical), 0);
}

int CLinkEventToDisplayMessage::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__26CLinkEventToDisplayMessage)) {
        result = 1;
    } else {
        if (parser == lbl_8025DCDC) {
            result = 1;
            CFonts* fonts = _g_Game->m_fonts;
            m_font = fonts->Add(parser.Value());
        } else {
            result = CLinkEvent::ParseProperty(parser);
        }
    }
    return result;
}

CLinkEventToChangeMesh::CLinkEventToChangeMesh(const char* fileName) {
    m_fileName = fileName;
}

// CLinkEventToChangeMesh::Apply
static inline bool HasMode(const CActor* actor) {
    bool has = true;
    if (!actor->m_mode.Get())
        has = false;
    return has;
}
static inline bool IsModeLocked(const CActor* actor) {
    bool locked = false;
    if (HasMode(actor) && actor->m_mode->m_isLocked)
        locked = true;
    return locked;
}

void CLinkEventToChangeMesh::Apply(CActor*, CActor*, CActor* target) const {
    if (!IsModeLocked(target)) {
        _g_Game->NarrateLink(target, lbl_8025DCE4, m_fileName.c_str());
        target->LoadGeometry(m_fileName.c_str(), 1);
    } else {
        _g_Game->NarrateLink(target, lbl_8025DCF8, m_fileName.c_str());
    }
}

int CLinkEventToChangeMesh::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.Get(lbl_8025DD28, &m_fileName))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeCounter::CLinkEventToChangeCounter() {
    m_action = 0;
    m_counter = 0;
    m_value = 0;
}

int CLinkEventToChangeCounter::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__25CLinkEventToChangeCounter)) {
        result = 1;
        if (parser == lbl_8025D5F4)
            m_action++;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CLinkEventToChangeTimeOfDay::CLinkEventToChangeTimeOfDay() {
    m_action = 0;
    m_days = 0;
    m_hours = 0;
    m_minutes = 0;
    m_seconds = 0.0f;
}

int CLinkEventToChangeTimeOfDay::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__27CLinkEventToChangeTimeOfDay))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToMerge::CLinkEventToMerge() {
    m_type = 0;
}

// CLinkEventToMerge::Apply
static inline bool CanMerge(const CActor* actor) {
    bool can = true;
    if (!(actor->m_kinds & 0x80))
        can = false;
    return can;
}

void CLinkEventToMerge::Apply(CActor*, CActor* source, CActor* target) const {
    if (source && target && CanMerge(source)) {
        _g_Game->NarrateLink(target, lbl_8025DECC, source->m_name);
        static_cast<CRegion*>(source)->Merge(target, m_type == 0);
    }
}

int CLinkEventToMerge::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int type = 0;
    if (parser.Get(lbl_8025DEE4, &type)) {
        m_type = type;
        result = 1;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CLinkEventToConnectChannels::CLinkEventToConnectChannels() {}

void CLinkEventToConnectChannels::Apply(CActor*, CActor* source, CActor* target) const {
    if (source && target) {
        _g_Game->NarrateLink(target, lbl_8025DEFC, source->m_name);
        CMachineConnection::ConnectMachineParts(*source, *target, -1, -1, CMachineConnection::kChannels, m_formula);
    }
}

int CLinkEventToConnectChannels::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties__27CLinkEventToConnectChannels)
        || m_formula.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CLinkEventToDisconnectChannels::CLinkEventToDisconnectChannels() {
    m_actions = 0;
    m_channel = 0;
}

int CLinkEventToDisconnectChannels::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__30CLinkEventToDisconnectChannels)) {
        result = 1;
        if (m_actions == 0)
            m_actions = 4;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CLinkEventToAttach::CLinkEventToAttach() {
    m_action = 0;
    m_type = 0;
    m_options = 0;
}

int CLinkEventToAttach::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int type = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CLinkEventToAttach)) {
        result = 1;
    } else {
        if (parser.Get(lbl_8025DEE4, &type)) {
            result = 1;
            m_type = type + 1;
        } else {
            result = CLinkEvent::ParseProperty(parser);
        }
    }
    return result;
}

CLinkEventToChangeChannel::CLinkEventToChangeChannel() {
    m_random = 0.0f;
    m_calculatorChannel = 0;
}

int CLinkEventToChangeChannel::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties__25CLinkEventToChangeChannel)
        || m_change.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CLinkEventToSpawnActor::CLinkEventToSpawnActor() {
    m_offsetKind = 0;
    Clear(m_offset);
    m_angleKind = 0;
    SetVector(m_angles, 0.0f, 0.0f, 0.0f);
    m_velocityKind = 0;
    Clear(m_velocity);
    m_options = 0;
}

int CLinkEventToSpawnActor::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__22CLinkEventToSpawnActor))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

int CLinkEventToSpawnParticle::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__25CLinkEventToSpawnParticle))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToBounceParticle::CLinkEventToBounceParticle() {
    m_normalFactor = 0.0f;
    m_tangentFactor = 0.0f;
}

// CLinkEventToBounceParticle::Apply: only particles bounce.
void CLinkEventToBounceParticle::Apply(CActor*, CActor*, CActor*) const {}

void CLinkEventToBounceParticle::Apply(CParticle* particle) const {
    if (particle) {
        const CCollision* collision = particle->Level()->m_collision;
        if (collision)
            particle->BounceEvent(collision, m_normalFactor, m_tangentFactor);
    }
}

int CLinkEventToBounceParticle::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__26CLinkEventToBounceParticle))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToShakeScreen::CLinkEventToShakeScreen() {
    m_time = 1.0f;
    m_inTime = 0.0f;
    m_outTime = 0.0f;
    m_magnitude = 0.5f;
    m_radius = 0.0f;
    m_edgeMagnitude = 0.0f;
    m_frequency = 1.0f;
}

void CLinkEventToShakeScreen::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025E548);
    if (source)
        source->m_level->ActivateScreenShake(m_time, m_kind, m_directions, m_magnitude, m_edgeMagnitude, m_radius, source->m_position, m_frequency, m_inTime, m_outTime);
}

void CLinkEventToShakeScreen::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, lbl_8025E558);
    if (particle) {
        CLevel* level = particle->Level();
        level->ActivateScreenShake(m_time, m_kind, m_directions, m_magnitude, m_edgeMagnitude, m_radius, particle->Position(), m_frequency, m_inTime, m_outTime);
    }
}

int CLinkEventToShakeScreen::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__23CLinkEventToShakeScreen))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToRumble::CLinkEventToRumble() {
    m_time = 1.0f;
    m_who = 0;
}

void CLinkEventToRumble::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025E5E8);
    if (!source)
        return;
    switch (m_who) {
    case 0:
        source->m_level->ActivateRumble(source, m_intensity, m_time, m_radius, m_edgeFactor);
        break;
    case 1:
        source->ActivateRumble(m_intensity, m_time);
        break;
    case 2:
        if (CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause > 0)
            source->m_level->ActivateRumble(CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause - 1, m_intensity, m_time);
        break;
    }
}

int CLinkEventToRumble::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CLinkEventToRumble))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToActivateRumbles::CLinkEventToActivateRumbles() {
    m_action = 0;
}

int CLinkEventToActivateRumbles::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__27CLinkEventToActivateRumbles))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToDamage::CLinkEventToDamage() {
    m_damage = 1.0f;
    m_who = 0;
    m_kind = 0;
}

int CLinkEventToDamage::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CLinkEventToDamage))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToFlashScreen::CLinkEventToFlashScreen() {
    m_time = 1.0f;
    m_inTime = 0.1f;
    m_outTime = 0.1f;
    m_radius = 0.0f;
}

void CLinkEventToFlashScreen::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025E830);
    if (source)
        source->m_level->ActivateScreenFlash(m_red, m_green, m_blue, m_alpha, m_time, m_inTime, m_outTime, m_radius, source->m_position, 0);
}

void CLinkEventToFlashScreen::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, lbl_8025E840);
    if (particle) {
        CLevel* level = particle->Level();
        level->ActivateScreenFlash(m_red, m_green, m_blue, m_alpha, m_time, m_inTime, m_outTime, m_radius, particle->Position(), 0);
    }
}

int CLinkEventToFlashScreen::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__23CLinkEventToFlashScreen))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToForceImpulse::CLinkEventToForceImpulse() {
    m_force.x = 10.0f;
    m_force.y = 10.0f;
    m_force.z = 0.0f;
    m_radius = 0.0f;
    m_centerFactor = 1.0f;
    m_edgeFactor = 0.0f;
    m_types = 0;
    m_direction = 0;
    m_nudge = 0;
    m_nudgeStrength = 0.0f;
}

void CLinkEventToForceImpulse::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025E968);
    if (source)
        Apply(source, source->m_level, source->m_position);
}

void CLinkEventToForceImpulse::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, lbl_8025E970);
    if (particle)
        Apply(0, particle->Level(), particle->Position());
}

int CLinkEventToForceImpulse::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__24CLinkEventToForceImpulse))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToSetHotPoint::CLinkEventToSetHotPoint() {}

void CLinkEventToSetHotPoint::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025E9BC, m_name.c_str(), m_isOn ? lbl_8025E9D0 : lbl_8025E9D4);
    x_std::string message;
    x_format__Q25x_std6stringFPCce(&message, lbl_8025E9D8, m_name.c_str(), m_isOn ? lbl_8025E9F0 : lbl_8025E9F4);
    target->m_level->SpawnActor(new CTimedDebugMessage(message.c_str(), 2.0f), 0);
}

int CLinkEventToSetHotPoint::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__23CLinkEventToSetHotPoint))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeTexture::CLinkEventToChangeTexture() {}

void CLinkEventToChangeTexture::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025EA08);
    _g_Game->LogWarning(lbl_8025EA10);
}

int CLinkEventToChangeTexture::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__25CLinkEventToChangeTexture))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeHistoryItem::CLinkEventToChangeHistoryItem() {
    m_action = 0;
    m_value = 0;
    m_options = 0;
}

int CLinkEventToChangeHistoryItem::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties__29CLinkEventToChangeHistoryItem)
        || m_item.ParseProperty(parser, lbl_8025EC98, lbl_8025ECA0))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CCopyHistoryLinkEvent::CCopyHistoryLinkEvent() {
    m_last = 0;
}

int CCopyHistoryLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties__21CCopyHistoryLinkEvent)
        || m_first.ParseProperty(parser, lbl_8025ECE8, lbl_8025ECEC)
        || m_to.ParseProperty(parser, lbl_8025ECF0, lbl_8025ECF4))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CLinkEventToGotoAnimationFrame::CLinkEventToGotoAnimationFrame() {
    m_time = 0.0f;
}

void CLinkEventToGotoAnimationFrame::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025D7A4);
}

int CLinkEventToGotoAnimationFrame::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, lbl_8025ECF8))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CPerformanceGroupLinkEvent::CPerformanceGroupLinkEvent() {
    m_action = 0;
}

CPerformanceGroupLinkEvent::~CPerformanceGroupLinkEvent() {}

void CPerformanceGroupLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    CGame* game = _g_Game;
    switch (m_action) {
    case 0:
        game->NarrateLink(target, lbl_8025ED18, m_name.c_str());
        level->PlayPerformanceGroup(m_name.c_str());
        break;
    case 1:
        game->NarrateLink(target, lbl_8025ED30, m_name.c_str());
        level->StopPerformanceGroup(m_name.c_str());
        break;
    }
}

int CPerformanceGroupLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__26CPerformanceGroupLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToFinger::CLinkEventToFinger() {
    m_options = 0;
    m_kind = 0;
}

CLinkEventToFinger::~CLinkEventToFinger() {}

int CLinkEventToFinger::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CLinkEventToFinger)) {
        result = 1;
        if (parser == lbl_8025EE44)
            _g_Game->ChangeToDataFileName(m_level);
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CLinkEventToNotify::CLinkEventToNotify() {
    m_kind = 0;
    m_range = 0.0f;
}

CLinkEventToNotify::~CLinkEventToNotify() {}

static inline const char* TextOrNull(const x_std::string& text) {
    if (text.length() == 0) return 0;
    return text.c_str();
}

void CLinkEventToNotify::Apply(CActor* sender, CActor* source, CActor* target) const {
    CActor* subject = 0;
    switch (m_kind) {
    case 0:
        subject = sender;
        break;
    case 1:
        if (source->m_associates.Get()) subject = source->m_associates->m_fingered.Get();
        break;
    }
    _g_Game->NarrateLink(target, lbl_8025EE98);
    const char* message = TextOrNull(m_message);
    target->HandleHey(*source, subject, message, m_range);
}

int CLinkEventToNotify::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CLinkEventToNotify))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangePath::CLinkEventToChangePath() {
    m_actions = 0;
    m_node = 0;
}

CLinkEventToChangePath::~CLinkEventToChangePath() {}

int CLinkEventToChangePath::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__22CLinkEventToChangePath))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeCamera::~CLinkEventToChangeCamera() {}

int CLinkEventToChangeCamera::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__24CLinkEventToChangeCamera))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CPortalLinkEvent::CPortalLinkEvent() {
    m_actions = 0;
}

CPortalLinkEvent::~CPortalLinkEvent() {}

int CPortalLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__16CPortalLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeLevel::CLinkEventToChangeLevel() {
    m_actions = 0;
    m_options = 0;
}

CLinkEventToChangeLevel::~CLinkEventToChangeLevel() {}

int CLinkEventToChangeLevel::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__23CLinkEventToChangeLevel)) {
        result = 1;
        if (parser == lbl_8025F5AC)
            _g_Game->ChangeToDataFileName(m_level);
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CActorGroupLinkEvent::CActorGroupLinkEvent() {
    m_actions = 0;
}

CActorGroupLinkEvent::~CActorGroupLinkEvent() {}

int CActorGroupLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__20CActorGroupLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CTimeWarpLinkEvent::CTimeWarpLinkEvent() {
    m_duration = 0.0f;
    m_change = 0.0f;
    m_offset = 0.0f;
}

CTimeWarpLinkEvent::~CTimeWarpLinkEvent() {}

void CTimeWarpLinkEvent::Apply(CActor*, CActor* source, CActor*) const {
    _g_Game->NarrateLink(0, lbl_8025F66C);
    source->m_level->ActivateTimeWarp(m_duration, m_change, m_offset);
}

int CTimeWarpLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CTimeWarpLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeController::CLinkEventToChangeController() {
    m_action = 0;
    m_playerAction = 0;
    m_controller = 0;
}

int CLinkEventToChangeController::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__28CLinkEventToChangeController)) {
        result = 1;
        if (m_controller > 8)
            m_controller = -1;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CFocusLinkEvent::CFocusLinkEvent() {
    m_action = 0;
    m_options = 0;
    m_tolerance = 0.0f;
    m_controller = 0;
}

int CFocusLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__15CFocusLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToMove::CLinkEventToMove() {}

CLinkEventToMove::~CLinkEventToMove() {}

int CLinkEventToMove::ParseProperty(CTextFileParser& parser) {
    if (m_move.ParseProperty(parser)
        || parser.GetProperty(this, m_MemberProperties__16CLinkEventToMove))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CVelocityLinkEvent::CVelocityLinkEvent() {
    m_who = 0;
    m_target = 0;
    m_kind = 0;
    m_time = 0.0f;
    m_speed = 0.0f;
    m_space = 0;
    SetAll(m_offset, 0.0f);
    m_options = 0;
}

CVelocityLinkEvent::~CVelocityLinkEvent() {}

int CVelocityLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CVelocityLinkEvent)) {
        result = 1;
        if (parser == lbl_8025FA64)
            m_who++;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CLinkEventToTurn::CLinkEventToTurn() {}

CLinkEventToTurn::~CLinkEventToTurn() {}

void CLinkEventToTurn::Apply(CActor* sender, CActor* source, CActor* target) const {
    CActor* actor;
    CActor* towards;
    _g_Game->NarrateLink(target, lbl_8025FB30);
    m_turn.GetActors(actor, towards, sender, source, target);
    if (actor) {
        if (m_turn.m_time <= 0.0f) {
            m_turn.Turn(*actor, towards);
        } else {
            CTurnBehaviour* behaviour = new CTurnBehaviour(m_turn, actor, towards);
            actor->AddBehaviour(behaviour, 1);
        }
    }
}

int CLinkEventToTurn::ParseProperty(CTextFileParser& parser) {
    if (m_turn.ParseProperty(parser)
        || parser.GetProperty(this, m_MemberProperties__16CLinkEventToTurn))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CPublicSettingsLinkEvent::CPublicSettingsLinkEvent() {}

CPublicSettingsLinkEvent::~CPublicSettingsLinkEvent() {}

void CPublicSettingsLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    unsigned int settings = target->m_settings;
    _g_Game->NarrateLink(target, lbl_8025FB48);
    if (m_on)
        settings |= m_on;
    if (m_off)
        settings &= ~m_off;
    target->SetPublicSettings(settings);
}

int CPublicSettingsLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__24CPublicSettingsLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CMaterialLinkEvent::CMaterialLinkEvent() {
    m_actions = 0;
    m_alpha = 0.0f;
    m_frame = 0;
}

void CMaterialLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025FBE0, m_material.c_str());
    int material = target->MaterialIndex(m_material.c_str());
    if (material < 0) {
        _g_Game->LogWarning(lbl_8025FBEC, m_material.c_str());
        return;
    }
    if (m_actions & 1)
        target->SetMaterialVisibility(material, m_alpha);
    if (m_actions & 2)
        target->SetMaterialPlayAndHoldAtFrame(material, m_frame);
}

int CMaterialLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CMaterialLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeFog::CLinkEventToChangeFog() {
    m_changes = 0;
}

int CLinkEventToChangeFog::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, lbl_8025FC10)
        || m_fog.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CLinkEventToProcessSound::CLinkEventToProcessSound() {
    m_categories = 2;
    m_volume.m_value = 0.0f;
    m_volume.m_channel = 0;
}

int CLinkEventToProcessSound::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__24CLinkEventToProcessSound))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeSoundProperties::CLinkEventToChangeSoundProperties() {
    m_soundId = 0;
    m_variable = 0;
    m_value = 0;
}

void CLinkEventToChangeSoundProperties::Apply(CActor*, CActor*, CActor*) const {
    void* instance = AAA_GetDefaultAudioInstance(m_soundId);
    if (instance) {
        int code = AAA_SetInstanceVariance(instance, m_variable, m_value);
        if (code < 0)
            _g_Game->LogWarning(lbl_8025FCC0, m_soundId, m_variable, m_value, code);
    }
}

int CLinkEventToChangeSoundProperties::ParseProperty(CTextFileParser& parser) {
    int result = parser.GetProperty(this, m_MemberProperties__33CLinkEventToChangeSoundProperties);
    if (!result)
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToChangeKeySequence::CLinkEventToChangeKeySequence() {
    m_changes = 0;
}

int CLinkEventToChangeKeySequence::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__29CLinkEventToChangeKeySequence))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventRegisterToSpringManager::CLinkEventRegisterToSpringManager() {
    m_mass = 1.0f;
    m_damping = 0.4f;
    m_springId = 0;
}

void CLinkEventRegisterToSpringManager::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025FDE0);
    CSpringManager::RegisterActor(target, source, m_springId, m_damping, m_mass);
}

int CLinkEventRegisterToSpringManager::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__33CLinkEventRegisterToSpringManager))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CVideoStreamLinkEvent::CVideoStreamLinkEvent() {
    m_action = 0;
    m_volume.m_value = 1.0f;
    m_volume.m_channel = 0;
}

int CVideoStreamLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__21CVideoStreamLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CCalculatorLinkEvent::CCalculatorLinkEvent() {
    m_input = 0;
    m_counter = 0;
    m_channel = 0;
}

CMemoryUnitLinkEvent::CMemoryUnitLinkEvent() {
    m_source = 0;
    m_action = 0;
    m_unit = 0;
}

void CMemoryUnitLinkEvent::SetActions(int action, const char* fileName) {
    m_action = action;
    m_fileName = fileName;
}

// Forgets the action of the memory unit that is still running when the level that asked for it goes away
void CMemoryUnitLinkEvent::RemoveMemoryUnitCallbacks(CLevel* level) {
    CMemoryUnitManager* units = _g_Game->m_memoryUnits;
    if (units->m_context && *units->m_context == level) units->m_isPending = 0;
}

int CMemoryUnitLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties__20CMemoryUnitLinkEvent)
        || m_item.ParseProperty(parser, lbl_8025FF14, lbl_8025FF18))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CWidgetSubstitutionLinkEvent::CWidgetSubstitutionLinkEvent() {
    m_actions = 0;
}

static inline bool IsWidget(CActor* actor) {
    const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* wanted = &CWidget::m_dynamic_cast_info;
    return wanted == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent));
}

void CWidgetSubstitutionLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CWidget* widget = target && IsWidget(target) ? static_cast<CWidget*>(target) : 0;
    if (!widget) {
        _g_Game->LogWarning(lbl_802600A4);
        return;
    }
    _g_Game->NarrateLink(target, lbl_802600DC);
    if (m_actions & 2)
        widget->ClearSubstitutions();
    if (m_actions & 1) {
        CTextSubstitution* copy = new CTextSubstitution(m_substitution);
        widget->AddTextSubstitution(copy);
    }
}

int CWidgetSubstitutionLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, lbl_802600F0)
        || m_substitution.ParseProperty(parser))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CLinkEvent* CLinkEventLightningStrike::Make() { return new CLinkEventLightningStrike; }

CLinkEventLightningStrike::CLinkEventLightningStrike() {
    m_waveHeight = lbl_80268ACC;
    m_spread = lbl_80268AD0;
    m_length = lbl_80268AD4;
    m_lengthSpread = lbl_80268AD8;
    m_minimumSteps = lbl_80268ADC;
    m_lifetime = -1;
    m_minimumLifetime = lbl_80268AE0;
    m_maximumLifetime = lbl_80268AE4;
    m_minimumNodes = lbl_80268AE8;
    m_maximumNodes = lbl_80268AEC;
    m_hasBranches = 0;
    m_starts = 1;
}

int CLinkEventLightningStrike::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__25CLinkEventLightningStrike))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLanguageLinkEvent::CLanguageLinkEvent() {
    m_actions = 0;
    m_language = 0;
}

CLanguageLinkEvent::~CLanguageLinkEvent() {}

void CLanguageLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    if ((m_actions & 1) && m_language) {
        game->NarrateLink(target, lbl_80260290, Languages::Info(Languages::LanguageType(m_language))->m_name);
        game->SetLanguage(m_language);
    }
}

int CLanguageLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CLanguageLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CInstanceValueLinkEvent::CInstanceValueLinkEvent() {
    m_action = 0;
    m_value = 0;
}

int CInstanceValueLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__23CInstanceValueLinkEvent)) {
        result = 1;
        if (parser == lbl_8025D5F4)
            m_action++;
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

CLinkEventToSetSoundMode::CLinkEventToSetSoundMode() {
    m_mode = 2;
    m_function = 0;
    m_usesHeadphones = 0;
}

void CLinkEventToSetSoundMode::Apply(CActor*, CActor*, CActor* target) const {
    if (!target)
        return;
    CLevel* level = target->m_level;
    if (!level)
        return;
    int mode = 2;
    if (m_function == 0)
        mode = m_mode;
    else if (m_function >= 0) {
        if (m_function <= 5)
            mode = static_cast<int>(level->m_calculator->Channel(m_function));
    }
    switch (mode) {
    case 0:
        AAA_SetSpeakerConfiguration(0, m_usesHeadphones != 0);
        OSSetSoundMode(0);
        break;
    case 1:
        AAA_SetSpeakerConfiguration(1, m_usesHeadphones != 0);
        OSSetSoundMode(1);
        break;
    case 2:
        AAA_SetSpeakerConfiguration(2, m_usesHeadphones != 0);
        OSSetSoundMode(1);
        break;
    default:
        AAA_SetSpeakerConfiguration(2, m_usesHeadphones != 0);
        OSSetSoundMode(1);
        break;
    }
}

int CLinkEventToSetSoundMode::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__24CLinkEventToSetSoundMode))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventMorphExpression::CLinkEventMorphExpression() {
    m_morph.Clear();
    m_isPrepared = 0;
    m_morph.m_morph = -1;
    m_morph.m_mode = 1;
    m_morph.m_strength = 0.0f;
    m_morph.m_times[0] = 0.0f;
    m_morph.m_times[1] = 0.0f;
    m_morph.m_times[2] = 0.0f;
}

CTextLinkEvent::CTextLinkEvent() {
    m_actions = 0;
}

void CTextLinkEvent::Apply(CActor*, CActor*, CActor*) const {
    CTextGroup* group = _g_Game->m_textGroups->Group(m_text.m_group);
    if ((m_actions & 2) && group)
        group->Unload();
    if ((m_actions & 1) && group)
        group->Load(0);
}

int CTextLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, lbl_80260624)
        || m_text.ParseProperty(parser, lbl_8025FFF4, lbl_8025FFFC))
        return 1;
    return CLinkEvent::ParseProperty(parser);
}

CFollowingParticlesLinkEvent::CFollowingParticlesLinkEvent() {
    m_action = 0;
}

void CFollowingParticlesLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    if (m_action == 0)
        target->EndFollowingParticles();
}

int CFollowingParticlesLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, lbl_80260644))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

// Runs the static initializers of the original file (fn_8006AFA8 is in its first part).
extern "C" void fn_800708AC() {
    fn_8006AFA8(1, 0xFFFF);
}
