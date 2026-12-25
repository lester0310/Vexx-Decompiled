// Vexx (GJXP51) - 0x80174920 - 0x80174BB0 (size 0x290)
//
// Turns the player to face away from the ledge being gripped. When the two grip
// points are too close to give a direction, the current heading is used.
// Owns .rodata 0x8027A454-0x8027A45C, so the float constants must stay literals.

#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7A78; // shortest usable edge

float x_atan2__Fff(float y, float x);
}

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

static inline const CTwoActorGrip& Grip(const CPlayerObject* player) { return player->m_grip; }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

extern "C" void fn_80174920(CPlayerObject* self) {
    radian3 rotations;
    vector3 edge = Right(&Grip(self)) - Left(&Grip(self));
    float angle;
    if (edge.LengthSquared() < lbl_802A7A78 * lbl_802A7A78) {
        angle = Rotations(self).y;
    } else {
        angle = x_atan2__Fff(edge.x, edge.z);
    }
    angle -= 1.5707964f;
    rotations.Set(0.0f, angle, 0.0f);
    self->SetRotations(rotations);
}
