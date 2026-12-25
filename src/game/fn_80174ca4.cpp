// Vexx (GJXP51) - fn_80174ca4
// Address: 0x80174CA4 - 0x801752F4 (size 0x650)
// Symbol: GrabLedge__13CPlayerObjectFP6CActorRC10CCollision
//
// PS2 name: CPlayerObject::GrabLedge (medium). Built with -mps-float.
// Owns .rodata 0x8027A464-0x8027A47C, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" float x_1oversqrt__Ff(float);

struct color {
    unsigned char r, g, b, a;

    color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        b = b_;
        g = g_;
        r = r_;
    }
};

struct CLevel;

extern "C" {
extern const vector3 vPLAYER_COLL_SPHERE_GRABTEST_POS; // offset of the grabbing hands
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CActor*, int flags, const vector3& start, const vector3& move, float radius);
void UNREF_color(const color&); // UNREF<color>, renamed by tools/sym_fixups.json
vector3 TargetEdge__10CCollisionCFi(const CCollision*, int edge); // direction of an edge
int fn_801EAE7C(void*, const vector3& from, const vector3& to);
void fn_80174920(CPlayerObject*);
vector3 fn_8017416C(const CPlayerObject*); // where the player hangs
}

// Debug drawing, compiled out.
static inline bool IsDifferent(const vector3& a, const vector3& b) { return a.x != b.x || a.y != b.y || a.z != b.z; }

static inline void Unused(color c) { UNREF_color(c); }

static inline void DrawSphere(const vector3&, float, color c) { Unused(c); }

static inline const vector3& PositionOf(const CCollision* part) { return part->m_contact.m_touchPoint; }

static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline bool Normalize(vector3& v) {
    float lengthSquared = v.LengthSquared();
    if (lengthSquared >= 1e-07f) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
        v *= lengthSquared;
        return true;
    }
    float bigX = v.x * 1e+06f;
    float bigY = v.y * 1e+06f;
    float bigZ = v.z * 1e+06f;
    lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (lengthSquared >= 1e-07f) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared);
        v.Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
        return true;
    }
    return false;
}

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline CBasicPhysics& PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return *actor->m_physics;
}

// Grabs the ledge that was hit, when the way to it is free, there is room below, and both hands find an edge.
int CPlayerObject::GrabLedge(CActor* , const CCollision& hit) {
    if (Velocity(this).y > 0.0f || m_grabDelay > 0.0f || m_powerup == 2) {
        return 0;
    }
    vector3 start = m_position;
    start += vPLAYER_COLL_SPHERE_GRABTEST_POS;
    vector3 move = PositionOf(&hit);
    move -= start;
    CCollision blocking;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, blocking, this, 3, start, move, 0.0f)) {
        if (hit.m_target != blocking.m_target || IsDifferent(blocking.FaceNormal(), hit.FaceNormal())) {
            return 0;
        }
    }
    vector3 top = m_position;
    top.y = PositionOf(&hit).y;
    CCollision below;
    const float radius = 0.1f;
    vector3 down(0.0f, -1.6f, 0.0f);
    DrawSphere(top, radius, color(0, 0, 255, 0));
    DrawSphere(top + down, radius, color(0, 255, 0, 0));
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, below, this, 3, top, down, radius) && below.m_material && !IsCollisionClimbable(below)) {
        SetCollides(1);
        return 0;
    }
    SetCollides(0);
    if (hit.m_face || hit.m_targetEdge >= 0) {
        vector3 raw = TargetEdge__10CCollisionCFi(&hit, hit.m_targetEdge);
        vector3 edge = raw;
        if (Normalize(edge)) {
            vector3 side = PositionOf(&hit) - m_position;
            Normalize(side);
            // turn a quarter in the ground plane
            float x = side.x;
            side.x = -side.z;
            side.z = x;
            if (side.Dot(edge) < 0.0f) {
                Negate(edge);
            }
            vector3 half = edge * 0.3f;
            if (!fn_801EAE7C(&m_grip.m_left, PositionOf(&hit) - half, PositionOf(&hit) + half)) {
                SetCollides(1);
                return 0;
            }
        }
    }
    if (JinxCanStandHere(0.0f)) {
        SetCollides(1);
        return 0;
    }
    SetCollides(1);
    fn_80174920(this);
    SetPosition(fn_8017416C(this));
    Clear(PhysicsOf(this).m_velocity);
    Clear(m_movement);
    SetMode(38);
    unknown2832 = 1;
    unknown2836 = 1;
    return 1;
}
