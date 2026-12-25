// CActor: activation, timer state and the collision sphere.
#include "game/actor.hpp"

extern const float lbl_80267C4C, lbl_80267C50;

static inline int CollidesAlready(const CActor* actor) {
    if (!(actor->m_privateSettings & 32)) return 0;
    return 1;
}

void CActor::SetActive(int isActive) {
    int old = m_isActive;
    m_isActive = isActive;
    if (isActive != old) {
        if (isActive) SuppressParticles(0);
        else SuppressParticles(1);
    }
    if (m_timers.IsSet()) {
        if (m_timers.IsNull()) AddTimers();
        m_timers->m_hide = !isActive ? lbl_80267C50 : lbl_80267C4C;
    }
    SetUpdateGridPlacement();
    SetRenderGridPlacement();
}

void CActor::SetCollision(float radius, int isSphere) {
    if (!m_collision.Get()) m_collision.Set(new CCollisionGeometry);
    m_collision->Clear();
    if (isSphere) m_collision->AddSpherePart(radius);
    m_collision->m_radius = radius;
    if ((m_collidesWith | m_ignores) && !CollidesAlready(this)) SetCollides(1);
    RefreshWorldSphere();
}
