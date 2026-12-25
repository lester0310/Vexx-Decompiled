

#include "game/player.hpp"

extern "C" {
extern const vector3 lbl_8031E3C0;
extern const vector3 vPLAYER_COLL_SPHERE_MIDDLE_POS;
extern const float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern const float lbl_8027BFB0;
extern const float lbl_8027BFB8;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, CCollision&, const void*, int, const vector3&, const vector3&, float);
float x_sqrt__Ff(float);

}

int CPlayerObject::CanStandFromCrouch() {
    CCollision hit;
    vector3 delta = lbl_8031E3C0 - vPLAYER_COLL_SPHERE_MIDDLE_POS;
    int blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        m_level, hit, this, 2, m_position, delta, fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    if (blocked) {
        vector3 back = BackwardInWorld();
        float speed = lbl_8027BFB0;
        float len = x_sqrt__Ff(back.x * back.x + back.y * back.y + back.z * back.z);
        back *= len > 0.0f ? speed / len : 0.0f;
        SetVelocityOverride(back, lbl_8027BFB8, 1);
    }
    return !blocked;
}
