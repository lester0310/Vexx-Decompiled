

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A4BC;

}

float CPlayerObject::BounceBack(CActor& a1, const CCollision& a2) {
    float result = lbl_8027A4BC;
    if (!unknown2128) {
        result = CActor::BounceBack(a1, a2);
    } else {
        int* m2;
        int* m = reinterpret_cast<int*>(m_mode.Get());
        // Keep the guarded reads distinct, as in player_swim_paddle.
        m2 = m;
        m = 0;
        m = m2;
        int v1 = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m;
        int v2;
        if (v1 == 86 ||
            ((v2 = 0), (m = 0), (!isNull ? (v2 = *m2) : 0), (m = (int*)v1), v2 == 87)) {
            vector3 normal, proj;
            vector3* d = &normal;
            const vector3* src = &a2.m_contact.m_normal;
            normal = *src;
            vector3* n = d;
            d = 0;
            CBasicPhysics* phys = m_physics;
            const vector3* vel = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
            float dot = vel->x * normal.x + vel->y * n->y + vel->z * n->z;
            if (dot < lbl_8027A4BC) {
                if (!m_physics)
                    AddPhysics();
                proj.y = n->y * dot;
                proj.z = n->z * dot;
                proj.x = normal.x * dot;
                CBasicPhysics* body = m_physics;
                vector3* p = &body->m_velocity;
                body->m_velocity.x -= proj.x;
                p->y -= proj.y;
                p->z -= proj.z;
            }
            return CActor::BounceBack(a1, a2);
        }
    }
    return result;
}
