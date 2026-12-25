// Vexx (GJXP51) - 0x8017416C - 0x801744CC (size 0x360)
//
// Returns the offset that keeps the player hanging midway between the two
// actors being gripped.
// Owns .rodata 0x8027A448-0x8027A44C, so 0.5f must stay a literal.

#include "game/player.hpp"

static inline vector3 Transform(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0], m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
}

static inline const matrix4* Parent(const CActor* actor) { return actor->m_parent != 0 ? actor->m_parent->Refresh() : 0; }

static inline const matrix4& WorldMatrix(CActor* actor) {
    if (actor->m_oldParts != 0) {
        actor->RecomputeMatrices(Parent(actor));
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}

static inline vector3 Left(const CTwoActorGrip* part) { return Transform(WorldMatrix(part->m_left), part->m_leftOffset); }

static inline vector3 Right(const CTwoActorGrip* part) { return Transform(WorldMatrix(part->m_right), part->m_rightOffset); }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

extern "C" vector3 fn_8017416C(CPlayerObject* self) {
    vector3 middle = (Left(&self->m_grip) + Right(&self->m_grip)) * 0.5f;
    vector3 result = middle + Transform(WorldMatrix(self), self->unknown14316) - PositionOf(self);
    return result;
}
