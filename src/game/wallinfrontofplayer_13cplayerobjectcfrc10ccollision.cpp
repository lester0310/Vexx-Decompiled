

#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_COLL_SPHERE_FEET_RADIUS; // 0.3f
extern const float fPLAYER_MAX_STEP_HEIGHT; // 0.36f
extern float lbl_8031E3AC;

float x_sqrt__Ff(float x);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision* hit, const void* actor, int flags, const vector3* start, const vector3* dir, float radius
);

inline float AbsF(float x) { return (x < 0.0f) ? -x : x; }

}

int CPlayerObject::WallInFrontOfPlayer(const CCollision& col) const {
    CCollision hit;
    const vector3& pos = m_position;
    vector3 start = pos;
    float val = AbsF(lbl_8031E3AC);
    float radius = fPLAYER_COLL_SPHERE_FEET_RADIUS;
    start.y = (start.y - (val + radius)) + (fPLAYER_MAX_STEP_HEIGHT + 0.05f);

    vector3 dir = col.m_contact.m_touchPoint;
    vector3 unused; // unused 16-byte local: reproduces the retail frame (playbook "unused local")
    float reach = radius + 0.25f;
    dir.x -= pos.x;
    dir.z -= pos.z;
    dir.y = 0.0f;

    float dist = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    float scale;
    if (dist > 0.0f)
        scale = reach / dist;
    else
        scale = 0.0f;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;

    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        m_level, &hit, this, 3, &start, &dir, 0.0f);
}
