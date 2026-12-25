// Vexx (GJXP51) - CPlayerObject::CheckForGroundJustBelowFeet
// Address: 0x8017AEC8 - 0x8017B454 (size 0x58C)
// Symbol: CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision
//
// Built with -mps-float. Owns .rodata 0x8027A674-0x8027A684, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

struct CLevel;

extern "C" {
extern float fPLAYER_COLL_SPHERE_FEET_RADIUS; // foot radius, 0.3
extern float fPLAYER_MAX_STEP_HEIGHT; // foot height, 0.36
extern float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y; // smallest normal y of walkable ground
extern float lbl_8031E3AC; // height of the player's origin
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CActor*, int flags, const vector3& start, const vector3& move, float radius);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
}

static inline float Abs(float value) { return value < 0.0f ? -value : value; }

static inline bool IsSteep(const vector3& normal) {
    float slope = Abs(normal.y);
    bool steep = false;
    if (slope < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) {
        steep = true;
    }
    return steep;
}

static inline vector3 Cross(const vector3& v_, const vector3& v) { return vector3(v_.y * v.z - v_.z * v.y, v_.z * v.x - v_.x * v.z, v_.x * v.y - v_.y * v.x); }

static inline bool SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}

// Looks for walkable ground a little way down the slope of the given collision. When there is some, stores
// the new collision and, in the mode 0x80000, moves the player onto it.
int CPlayerObject::CheckForGroundJustBelowFeet(CCollision& collision) {
    int found = 0;
    CCollision ground;
    const float gap = 0.03f;
    float distance = fPLAYER_MAX_STEP_HEIGHT + fPLAYER_COLL_SPHERE_FEET_RADIUS + gap;
    vector3 normal = collision.m_contact.m_normal;
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 across = Cross(up, normal);
    vector3 downhill = Cross(across, normal);
    if (HasAnyModeFlags(0x80000)) {
        vector3 start = normal;
        SetLength(start, fPLAYER_COLL_SPHERE_FEET_RADIUS);
        const vector3& foot = collision.m_contact.m_touchPoint;
        start += foot;
        vector3 lift = normal;
        SetLength(lift, 0.02f);
        vector3 move = downhill;
        move += lift;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, ground, this, 3, start, move, fPLAYER_COLL_SPHERE_FEET_RADIUS)) {
            bool steep = IsSteep(ground.FaceNormal());
            if (!steep) {
                vector3 position = SourcePosition__10CCollisionCFv(&ground);
                position.y += Abs(lbl_8031E3AC);
                SetPosition(position);
                collision = ground;
                found = 1;
            }
        }
    } else {
        vector3 lift = normal;
        SetLength(lift, gap);
        vector3 start = collision.m_contact.m_touchPoint;
        start += lift;
        vector3 move = downhill;
        SetLength(move, distance);
        move += lift;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, ground, this, 3, start, move, 0.0f)) {
            bool steep = IsSteep(ground.FaceNormal());
            if (!steep) {
                collision = ground;
                found = 1;
            }
        }
    }
    return found;
}
