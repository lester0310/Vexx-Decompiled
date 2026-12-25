// Vexx (GJXP51) - 0x8016E2C8 - 0x8016E51C (size 0x254)
//
// Hangs the player 0.7 below the middle of the two points being gripped and
// clears the collision settings.
// Owns .rodata 0x8027A18C-0x8027A194, so the float constants must stay literals.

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

static inline const CTwoActorGrip& Grip(const CPlayerObject* player) { return player->m_grip; }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

extern "C" void fn_8016E2C8(CPlayerObject* self) {
    vector3 position = (Left(&Grip(self)) + Right(&Grip(self))) * 0.5f;
    position.y -= 0.7f;
    self->SetPosition(position);
    self->m_privateSettings |= 2;
    self->m_settings &= ~0x20;
    self->RemovePublicSetting(static_cast<CActor::PublicSettingType>(0x40000));
}
