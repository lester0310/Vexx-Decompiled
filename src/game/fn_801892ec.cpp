// Vexx (GJXP51) - 0x801892EC - 0x801895C8 (size 0x2DC)
//
// Leap state: looks behind the player for a wall, and when one is found pulls
// the player onto it and turns to face along its normal.
// PS2 name: CPlayerObject::LeapFindAndHugWall()
// Owns .rodata 0x8027C318-0x8027C324, so the float constants must stay literals.

#include "game/player.hpp"

struct CLevel;

extern "C" {
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
float x_atan2__Fff(float y, float x);
}

static inline vector3 Rotate(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z, m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z,
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z);
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline const matrix4* Parent(const CActor* actor) { return actor->m_parent != 0 ? actor->m_parent->Refresh() : 0; }

static inline const matrix4& Transform(CActor* actor) {
    if (actor->m_oldParts != 0) {
        actor->RecomputeMatrices(Parent(actor));
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics != 0 ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline void SetVelocity(CActor* actor, const vector3& velocity) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    actor->m_physics->m_velocity = velocity;
    actor->m_oldParts |= 2;
}

static inline radian3& Angles(CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        actor->m_rotation.m_isQuaternion = 0;
        actor->m_rotation.m_angles = CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

int CPlayerObject::LeapFindAndHugWall() {
    CCollision hit;
    const float radius = 0.2f;
    vector3 v(0.0f, 0.0f, -1.6f);
    v = Rotate(Transform(this), v);
    vector3 position = PositionOf(this);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, hit, this, 3,
                                                                                                position, v, radius) && IsCollisionClimbable(hit)) {
        vector3 source = SourcePosition__10CCollisionCFv(&hit);
        v = source - position;
        SetVelocity(this, Velocity(this) + v * 2.0f);
        radian3& angles = Angles(this);
        vector3 normal = hit.FaceNormal();
        angles.y = x_atan2__Fff(normal.x, normal.z);
        return 1;
    }
    return 0;
}
