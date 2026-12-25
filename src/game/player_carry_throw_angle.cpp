// MATCHING: 79/79 instructions (316 bytes)

#include "game/player.hpp"

struct PosFrame {
    vector3 pos;
    char pad[5];
};

extern "C" {
extern const float lbl_8027C1C0;
extern const float lbl_8027C1C4;
extern const float lbl_8031E3AC;
extern const float fPLAYER_COLL_SPHERE_FEET_RADIUS;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mask, const vector3* origin,
    const vector3* direction, float radius);

}

void CPlayerObject::SnapToNearbyGround() {
    float radius = lbl_8027C1C0;

    CCollision collision;
    CCollision* col = &collision;
    vector3 direction;
    vector3* pDir = &direction;
    direction.x = radius;
    pDir->y = lbl_8027C1C4;
    pDir->z = radius;

    PosFrame posFrame;

    CLevel* level = m_level;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, this, 3, &m_position,
            pDir, radius) != 0) {
        posFrame.pos = col->m_contact.m_touchPoint;
        const float* pA = &lbl_8031E3AC;
        float a = *pA;
        if (a < radius) {
            a = -a;
        }
        posFrame.pos.y += a + fPLAYER_COLL_SPHERE_FEET_RADIUS;

        SetPosition(posFrame.pos);

        m_ground = *col;
        m_groundCollision = &m_ground;
        unknown2124 = 1;
    }
}
