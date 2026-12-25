

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, vector3*, vector3*, float);

}

void CPlayerObject::UpdateBattleCamTargets() {
    int ok = 0;
    if (HasAnyModeFlags(0x40000)) {
        CCollision hit;
        vector3 pos = m_position;
        vector3 dir = ForwardInWorld();
        float radius = 0.5f;
        float length = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        float scale = length > 0.0f ? radius / length : 0.0f;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;
        vector3* p = &pos;
        vector3* d = &dir;
        float zero = 0.0f;
        if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                m_level, &hit, this, 3, p, d, zero)) {
            pos = m_position;
            pos.x += dir.x;
            pos.y += dir.y;
            pos.z += dir.z;
            d->y = -1.5f;
            dir.x = zero;
            d->z = zero;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    m_level, &hit, this, 3, p, d, zero)) {
                if (!SurfaceIsWall(hit.m_contact.m_normal)) goto done;
            }
            ok = 1;
        }
    }
done:
    if (ok) {
        unknown2380 = 1;
        if (!m_physics) AddPhysics();
        CBasicPhysics* physics = m_physics;
        vector3* vel = &physics->m_velocity;
        vel->z = 0.0f;
        vel->y = 0.0f;
        physics->m_velocity.x = 0.0f;
    }
}
