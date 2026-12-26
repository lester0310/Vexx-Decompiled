// Vexx (GJXP51) - link events, third part: the functions that make the events, and the small events. 0x8006AFA8 - 0x8006C578.
// Owns .rodata 0x8026068C-0x802606B4. PredefinedLinkEvents.cpp of the original has all four parts.
#include "game/predefined_link_events_parts.hpp"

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
extern const CProperty m_MemberProperties__15CTimerLinkEvent[];
extern const CProperty m_MemberProperties__20CLinkEventToActivate[];
extern const CProperty m_MemberProperties__24CLinkEventToCallFunction[];
}

inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }

// 0x8006AFA8 (48 bytes)
extern "C" void fn_8006AFA8(int initialize, int priority) {
    if (priority != 0xFFFF) return;
    if (initialize != 0) {
        CLinkEventToPlaySound::m_TotalSoundEvents[0] = 0;
        CLinkEventToPlaySound::m_TotalSoundEvents[1] = 0;
    }
}

CLinkEvent* CLinkEventToDestroy::Make() { return new CLinkEventToDestroy; }
CLinkEvent* CLinkEventToIntroduce::Make() { return new CLinkEventToIntroduce; }
CLinkEvent* CTextLinkEvent::Make() { return new CTextLinkEvent; }
CLinkEvent* CTimerLinkEvent::Make() { return new CTimerLinkEvent; }
CLinkEvent* CLinkEventToReset::Make() { return new CLinkEventToReset; }
CLinkEvent* CLinkEventToPlayAnimation::Make() { return new CLinkEventToPlayAnimation(-1); }
CLinkEvent* CLinkEventToPlaySound::Make() { return new CLinkEventToPlaySound; }
CLinkEvent* CLinkEventToChangeMode::Make() { return new CLinkEventToChangeMode; }
CLinkEvent* CLinkEventToTriggerName::Make() { return new CLinkEventToTriggerName; }
CLinkEvent* CLinkEventToSetShadowParameters::Make() { return new CLinkEventToSetShadowParameters; }
CLinkEvent* CLinkEventToDisplayMessage::Make() { return new CLinkEventToDisplayMessage; }
CLinkEvent* CLinkEventToChangeMesh::Make() { return new CLinkEventToChangeMesh(0); }
CLinkEvent* CLinkEventToChangeCounter::Make() { return new CLinkEventToChangeCounter; }
CLinkEvent* CInstanceValueLinkEvent::Make() { return new CInstanceValueLinkEvent; }
CLinkEvent* CLinkEventToChangeTimeOfDay::Make() { return new CLinkEventToChangeTimeOfDay; }
CLinkEvent* CLinkEventToMerge::Make() { return new CLinkEventToMerge; }
CLinkEvent* CLinkEventToConnectChannels::Make() { return new CLinkEventToConnectChannels; }
CLinkEvent* CLinkEventToDisconnectChannels::Make() { return new CLinkEventToDisconnectChannels; }
CLinkEvent* CLinkEventToAttach::Make() { return new CLinkEventToAttach; }
CLinkEvent* CLinkEventToChangeChannel::Make() { return new CLinkEventToChangeChannel; }
CLinkEvent* CLinkEventToSpawnActor::Make() { return new CLinkEventToSpawnActor; }
CLinkEvent* CLinkEventToSpawnParticle::Make() { return new CLinkEventToSpawnParticle; }
CLinkEvent* CLinkEventToBounceParticle::Make() { return new CLinkEventToBounceParticle; }
CLinkEvent* CLinkEventToShakeScreen::Make() { return new CLinkEventToShakeScreen; }
CLinkEvent* CLinkEventToRumble::Make() { return new CLinkEventToRumble; }
CLinkEvent* CLinkEventToActivateRumbles::Make() { return new CLinkEventToActivateRumbles; }
CLinkEvent* CLinkEventToDamage::Make() { return new CLinkEventToDamage; }
CLinkEvent* CLinkEventToFlashScreen::Make() { return new CLinkEventToFlashScreen; }
CLinkEvent* CLinkEventToForceImpulse::Make() { return new CLinkEventToForceImpulse; }
CLinkEvent* CLinkEventToSetHotPoint::Make() { return new CLinkEventToSetHotPoint; }
CLinkEvent* CLinkEventToChangeTexture::Make() { return new CLinkEventToChangeTexture; }
CLinkEvent* CCopyHistoryLinkEvent::Make() { return new CCopyHistoryLinkEvent; }
CLinkEvent* CLinkEventToGotoAnimationFrame::Make() { return new CLinkEventToGotoAnimationFrame; }
CLinkEvent* CPerformanceGroupLinkEvent::Make() { return new CPerformanceGroupLinkEvent; }
CLinkEvent* CLinkEventToFinger::Make() { return new CLinkEventToFinger; }
CLinkEvent* CLinkEventToNotify::Make() { return new CLinkEventToNotify; }
CLinkEvent* CLinkEventToChangePath::Make() { return new CLinkEventToChangePath; }
CLinkEvent* CLinkEventToChangeCamera::Make() { return new CLinkEventToChangeCamera; }
CLinkEvent* CPortalLinkEvent::Make() { return new CPortalLinkEvent; }
CLinkEvent* CLinkEventToChangeLevel::Make() { return new CLinkEventToChangeLevel; }
CLinkEvent* CActorGroupLinkEvent::Make() { return new CActorGroupLinkEvent; }
CLinkEvent* CTimeWarpLinkEvent::Make() { return new CTimeWarpLinkEvent; }
CLinkEvent* CLinkEventToChangeController::Make() { return new CLinkEventToChangeController; }
CLinkEvent* CFocusLinkEvent::Make() { return new CFocusLinkEvent; }
CLinkEvent* CLinkEventToMove::Make() { return new CLinkEventToMove; }
CLinkEvent* CLinkEventToTurn::Make() { return new CLinkEventToTurn; }
CLinkEvent* CPublicSettingsLinkEvent::Make() { return new CPublicSettingsLinkEvent; }
CLinkEvent* CMaterialLinkEvent::Make() { return new CMaterialLinkEvent; }
CLinkEvent* CLinkEventToChangeFog::Make() { return new CLinkEventToChangeFog; }
CLinkEvent* CLinkEventToProcessSound::Make() { return new CLinkEventToProcessSound; }
CLinkEvent* CLinkEventToChangeSoundProperties::Make() { return new CLinkEventToChangeSoundProperties; }
CLinkEvent* CLinkEventToChangeKeySequence::Make() { return new CLinkEventToChangeKeySequence; }
CLinkEvent* CLinkEventRegisterToSpringManager::Make() { return new CLinkEventRegisterToSpringManager; }
CLinkEvent* CVideoStreamLinkEvent::Make() { return new CVideoStreamLinkEvent; }
CLinkEvent* CCalculatorLinkEvent::Make() { return new CCalculatorLinkEvent; }
CLinkEvent* CVelocityLinkEvent::Make() { return new CVelocityLinkEvent; }
CLinkEvent* CWidgetLinkEvent::Make() { return new CWidgetLinkEvent; }
CLinkEvent* CWidgetSubstitutionLinkEvent::Make() { return new CWidgetSubstitutionLinkEvent; }
CLinkEvent* CMemoryUnitLinkEvent::Make() { return new CMemoryUnitLinkEvent; }
CLinkEvent* CLanguageLinkEvent::Make() { return new CLanguageLinkEvent; }
CLinkEvent* CLinkEventToSetSoundMode::Make() { return new CLinkEventToSetSoundMode; }
CLinkEvent* CLinkEventMorphExpression::Make() { return new CLinkEventMorphExpression; }
CLinkEvent* CFollowingParticlesLinkEvent::Make() { return new CFollowingParticlesLinkEvent; }

CLinkEventToCallFunction::CLinkEventToCallFunction(ActorCall call) {
    ClearCalls();
    m_call = call;
}

CLinkEventToCallFunction::CLinkEventToCallFunction(ActorCallWithValue call) {
    ClearCalls();
    m_callWithValue = call;
}

void CLinkEventToCallFunction::ClearCalls() {
    m_call = 0;
    m_callWithValue = 0;
}

int CLinkEventToCallFunction::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__24CLinkEventToCallFunction))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

void CLinkEventToCallFunction::Apply(CActor*, CActor*, CActor* target) const {
    if (m_call != 0) (target->*m_call)();
    if (m_callWithValue != 0) (target->*m_callWithValue)(m_value);
}

void CLinkEventToDestroy::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025D574);
    if (HasAny(target->m_kinds, 0x4000))
        _g_Game->LogWarning(lbl_8025D57C, target->m_name);
    else
        target->End();
}

void CLinkEventToDestroy::Apply(CParticle* particle) const {
    if (m_flags & 1)
        particle->SetIsAlive(0);
    else
        particle->KillButWaitForChildren();
}

void CLinkEventToIntroduce::Apply(CActor*, CActor* source, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025D5C0, source->m_name);
    source->SendMessageTo(target, 2, 0, 0);
}

CLinkEventToStartOrStopTimer::CLinkEventToStartOrStopTimer(int starts) {
    m_starts = starts;
    m_seconds = 0.0f;
}

inline float LargerOf(const float& a, const float& b) { return a >= b ? a : b; }

void CLinkEventToStartOrStopTimer::Apply(CActor*, CActor*, CActor* target) const {
    float seconds = 0.0f;
    if (m_starts) {
        _g_Game->NarrateLink(target, lbl_8025D5D4, m_seconds);
        seconds = LargerOf(m_seconds, 0.0001f);
    } else {
        _g_Game->NarrateLink(target, lbl_8025D5E8);
    }
    target->SetTimer(seconds);
}

int CLinkEventToStartOrStopTimer::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (CLinkEvent::ParseProperty(parser)) {
        result = 1;
        // The base class reads the time as the delay of the event.
        if (delay != 0.0f) {
            m_seconds = delay;
            delay = 0.0f;
        }
    }
    return result;
}

CTimerLinkEvent::CTimerLinkEvent() {
    m_action = kSet;
    m_seconds = 0.0f;
}

int CTimerLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties__15CTimerLinkEvent))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToActivate::CLinkEventToActivate(int isActive) {
    m_isActive = isActive;
    m_seconds = 0.0f;
    m_continuesPending = 0;
}

int CLinkEventToActivate::ParseProperty(CTextFileParser& parser) {
    int result;
    if (parser.GetProperty(this, m_MemberProperties__20CLinkEventToActivate)) {
        result = 1;
        if (parser == lbl_8025D550 && m_continuesPending) _g_Game->LogWarning(lbl_8025D6E4);
    } else {
        result = CLinkEvent::ParseProperty(parser);
    }
    return result;
}

void CLinkEventToActivate::Apply(CActor*, CActor*, CActor* target) const {
    if (m_isActive) {
        _g_Game->NarrateLink(target, lbl_8025D738);
        target->SetActive(1);
    } else {
        _g_Game->NarrateLink(target, lbl_8025D740);
        if (m_seconds > 0.0f)
            target->SetHideTime(m_seconds);
        else
            target->SetHideTime(-1.0f);
    }
}

CLinkEventToChangeVisibility::CLinkEventToChangeVisibility(int isVisible) { m_isVisible = isVisible; }

void CLinkEventToChangeVisibility::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, m_isVisible ? lbl_8025D748 : lbl_8025D754);
    target->SetRendered(m_isVisible);
}

CLinkEventToChangeCollision::CLinkEventToChangeCollision(int collides) { m_collides = collides; }

void CLinkEventToChangeCollision::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, m_collides ? lbl_8025D760 : lbl_8025D770);
    target->SetCollides(m_collides);
}

CLinkEventToTurnOnOrOff::CLinkEventToTurnOnOrOff(int isOn) { m_isOn = isOn; }

void CLinkEventToTurnOnOrOff::Apply(CActor*, CActor*, CActor* target) const {
    if (m_isOn) {
        _g_Game->NarrateLink(target, lbl_8025D780);
        target->TurnOn();
    } else {
        _g_Game->NarrateLink(target, lbl_8025D784);
        target->TurnOff();
    }
}

CLinkEventToReset::CLinkEventToReset() {}

void CLinkEventToReset::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025D788);
    target->Reset();
}

CLinkEventToPlayAnimation::CLinkEventToPlayAnimation(int animation) { m_animation = animation; }

void CLinkEventToPlayAnimation::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, lbl_8025D790, m_animation);
    target->SetAnimation(m_animation, 1.0f, Anim::kDefaultPlayMode, CMesh::kDefaultBlend, 0.0f, 0, 0);
}

int CLinkEventToPlayAnimation::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.Get(lbl_8025D7A4, &m_animation))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}

CLinkEventToPlaySound::~CLinkEventToPlaySound() { --m_TotalSoundEvents[0]; }
