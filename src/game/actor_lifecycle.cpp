// CActor: messages, the end of an actor, timers, links and the times of its events.
#include "game/actor.hpp"

extern const float lbl_80267C8C, lbl_80267C90, lbl_80267C94, lbl_80267C98;

int CActor::HandleMessage(CActor*, int, const void*, const void*) { return 0; }

void CActor::End() {
    EndFollowingParticles();
    if (!m_hasEnded) {
        m_isActive = 0;
        m_hasEnded = 1;
        if (m_level) m_level->EndActor(this);
        fn_800D6524();
    }
}

void CActor::SetTimer(float time) {
    if (!m_timers.Get()) AddTimers();
    m_timers->m_time = time;
}

// Both retail functions return immediately.
void CActor::HandleTimer() {}
void CActor::HandleTimerN(int) {}

void CActor::AddLinks() {
    if (!m_links.Get()) m_links.Set(new CLinks);
}

static inline CMesh* MeshOf(const CActor* actor) {
    if (actor->m_geometry) return actor->m_geometry->Mesh();
    return 0;
}

void* CActor::GetCurrentAnimationFile() {
    return MeshOf(this)->GetCurrentAnimationFile();
}

float CActor::PreviousAnimationTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_previousAnimation : lbl_80267C8C;
}
float CActor::CurrentAnimationTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_currentAnimation : lbl_80267C90;
}
float CActor::PreviousActorTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_previousTime : lbl_80267C94;
}
float CActor::CurrentActorTime() const {
    return m_timeEvents.Get() ? m_timeEvents->m_currentTime : lbl_80267C98;
}
int CActor::ProcessingAnimationTimeLinks() const {
    return m_timeEvents.Get() ? m_timeEvents->m_mode == 2 : 0;
}
