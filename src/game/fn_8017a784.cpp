// Symbol: GroundClearanceToGlide__13CPlayerObjectFv (GroundClearanceToGlide__13CPlayerObjectFv)
// Matches: 39/39 (100.0%)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A650;
extern const float lbl_8031E3AC;
extern const float fPLAYER_COLL_SPHERE_FEET_RADIUS;
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const vector3*, const vector3*, float);

}

int CPlayerObject::GroundClearanceToGlide() {
    CCollision col;
    vector3 a;
    const float* const pA = &lbl_8027A650;
    a.x = *pA;
    a.y = -m_parameters.fGlidingMinGroundClearance;
    vector3* pa = &a;
    const float* const pB = &lbl_8031E3AC;
    float f12 = *pB;
    const float* pDir = &m_position.x;
    CCollision* pCol = &col;
    pa->z = *pA;

    if (f12 < *pA) {
        f12 = -f12;
    }

    vector3 dir;
    dir.x = m_position.x;
    dir.y = pDir[1] - (f12 + fPLAYER_COLL_SPHERE_FEET_RADIUS);
    dir.z = pDir[2];

    return !FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        m_level, pCol, this, 3, &dir, pa, *pA);
}
