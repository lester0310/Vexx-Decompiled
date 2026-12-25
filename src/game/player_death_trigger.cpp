#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C2B0;
extern const float lbl_8027C2B4;
extern const float lbl_8027C2B8;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mask, const void* origin,
    const void* direction, float radius);
}

int CPlayerObject::JinxCanStandHere(float f) {
    const float* radius = &lbl_8027C2B0;
    float a = f;
    CCollision collision;
    CCollision* col = &collision;
    vector3 origin = m_position;
    vector3 direction;
    const float* one = &lbl_8027C2B4;

    if (a < lbl_8027C2B8)
        a = -a;

    vector3* pd = &direction;
    direction.x = lbl_8027C2B8;
    direction.y = *one - a;
    pd->z = lbl_8027C2B8;

    CLevel* level = m_level;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, this, 3, &origin, pd, *radius)
        && col->m_material)
        return IsCollisionClimbable(*col) == 0;

    return false;
}
