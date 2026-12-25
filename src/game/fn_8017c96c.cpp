// Vexx (GJXP51) - 0x8017C96C - 0x8017CC58 (size 0x2EC)
//
// Probes the wall in four places (eye, right, left, foot) and accepts it for a
// grab only when every probe hits.
// PS2 name: CPlayerObject::FeelAboutForWallGrabSuitability(const CCollision&) const
// Built with -mps-float. Owns .rodata 0x8027A6E0-0x8027A6E8, so the float
// constants must stay literals.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

struct CActor;

struct CLevel;

extern "C" {
extern const vector3 lbl_8031E3A8; // foot offset
extern const vector3 lbl_8031E3C0; // eye offset
extern float lbl_802A7A24;         // player radius

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CPlayerObject*, int, const vector3&, const vector3&, float);
}

static inline const vector3& PositionOf(const CPlayerObject* player) { return player->m_position; }

static inline CLevel* LevelOf(const CPlayerObject* player) { return player->m_level; }

static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline void SetLength(vector3& v, float length) {
    float current = v.Length();
    float scale;
    if (current > 0.0f)
        scale = length / current;
    else
        scale = 0.0f;
    v *= scale;
}

int CPlayerObject::FeelAboutForWallGrabSuitability(const CCollision& collision) const {
    CCollision hit;
    vector3 start;
    vector3 direction = collision.m_normal;
    Negate(direction);
    SetLength(direction, 0.75f);
    float radius = 0.0f;
    start = lbl_8031E3C0;
    start += PositionOf(this);
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, hit, this, 3, start, direction, radius)) {
        return 0;
    }
    start = RightwardInWorld();
    start *= lbl_802A7A24;
    start += PositionOf(this);
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, hit, this, 3, start, direction, radius)) {
        return 0;
    }
    start = LeftwardInWorld();
    start *= lbl_802A7A24;
    start += PositionOf(this);
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, hit, this, 3, start, direction, radius)) {
        return 0;
    }
    start = lbl_8031E3A8;
    start += PositionOf(this);
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, hit, this, 3, start, direction, radius)) {
        return 0;
    }
    return 1;
}
