// Vexx (GJXP51) - Span Area 1: fn_801746a0
// Address: 0x801746A0 - 0x80174920 (size 0x280)
// Symbol: MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f
// PS2 name suggestion (medium): CPlayerObject::MovePlayerWhileShimmyingOrClimbing
//
// MATCHED 160/160: CActor::LocalToWorld performs the dirty-flag UpdateTransform
// check inline and calls Transform(m_transform, point) directly rather than going
// through an extra WorldMatrix() accessor, reproducing retail's matrix-multiply
// schedule and FPR allocation.

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A450; // 0.0f
}

static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline vector3 Transform(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0], m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline const matrix4* Parent(const CActor* actor) { return actor->m_parent != 0 ? actor->m_parent->Refresh() : 0; }

static inline void LocalToWorld(CActor* actor, vector3& out, const vector3& v) {
    vector3 point = v;
    if (actor->m_oldParts != 0) {
        actor->RecomputeMatrices(Parent(actor));
        actor->m_oldParts = 0;
    }
    out = Transform(actor->m_objectToWorld, point);
}

int CPlayerObject::MovePlayerWhileShimmyingOrClimbing(vector3 target, float distance) {
    vector3 start = PositionOf(this);
    vector3 world;
    vector3 step = target;
    vector3 out;
    vector3 local(lbl_8027A450, lbl_8027A450, distance);
    step -= PositionOf(this);
    LocalToWorld(this, world, local);
    out = world;
    out -= PositionOf(this);
    if (Move(out, 0, 0) &&
        Move(step, 0, 0)) {
        Negate(out);
        Move(out, 0, 0);
        return 1;
    }
    SetPosition(start);
    return 0;
}
