

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float x);
}

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

void CPlayerObject::ManageVelocityOverride(float dt) {
    vector3 scaled;
    float zero = 0.0f;
    float timer = m_velocityOverrideTime;
    if (!(timer > zero))
        return;

    timer -= dt;
    m_velocityOverrideTime = timer;
    if (m_velocityOverrideKind != 0) {
        if (timer <= zero) {
            Zero(*(&m_velocityOverride), zero);
            m_velocityOverrideKind = 0;
        } else {
            vector3* v = &m_velocityOverride;
            float newLen = v->Length() - m_velocityOverrideDeceleration * dt;
            float curLen = v->Length();
            if (curLen > zero) {
                curLen = newLen / curLen;
            } else {
                curLen = zero;
            }
            float x = v->x * curLen;
            float y = v->y * curLen;
            float z = v->z * curLen;
            v->x = x;
            v->y = y;
            v->z = z;
        }
    }

    if (m_velocityOverrideTime > 0.0f) {
        vector3* vel = &m_velocityOverride;
        vector3* pos = &m_movement;
        scaled.x = vel->x * dt;
        scaled.y = vel->y * dt;
        scaled.z = vel->z * dt;
        pos->x += scaled.x;
        vector3* p = &scaled;
        float y = pos->y + p->y;
        float z = pos->z + p->z;
        pos->y = y;
        pos->z = z;
    }
}
