// CActor: death and healing.
#include "game/actor.hpp"

void CActor::HandleTriggeredLinkEvent(unsigned char, CActor*) {}
void CActor::HandleDeath() { HandleCause(22, 0, 0); }

static inline float smaller(float x, float y) { return x <= y ? x : y; }
static inline CActorHealth* HealthOf(const CActor* actor) {
    if (!actor->m_health.Get()) return 0;
    return actor->m_health.Get();
}
static inline float MaximumHealthOf(const CActor* actor) {
    return actor->m_health.Get() ? actor->m_health->m_maximumHealth : 0.0f;
}

void CActor::GainHealth(float amount, int isLimited, const CCollision*) {
    if (!m_isActive || !HealthOf(this) || !(amount > 0.0f)) return;
    CActorHealth* health = m_health.Get();
    health->m_health += amount;
    if (isLimited) health->m_health = smaller(health->m_health, MaximumHealthOf(this));
}
