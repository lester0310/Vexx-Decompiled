// Vexx (GJXP51) - Span Area 1: fn_8017e50c
// Address: 0x8017E50C - 0x8017E6E0 (size 0x1D4)
// Symbol: ThrowCarriedActor__13CPlayerObjectFv

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A738; // 0.0f
extern const float lbl_8027A73C;
extern const vector3 vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION;
extern const vector3 vPLAYER_CARRIED_ACTOR_INITIAL_THROW_VELOCITY;

void SetGravityEffect__6CActorf(void* self, float gravity);

}

void CPlayerObject::ThrowCarriedActor() {
    radian3 angles;
    radian3* a = &angles;
    angles.x = lbl_8027A738;
    a->y = lbl_8027A738;
    a->z = lbl_8027A738;

    angles.y = m_rotation.Angles().y;
    m_carried->SetRotations(angles);
    const vector3& position = m_position;
    m_carried->SetPosition(position + WorldDirection(vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION));

    CActor* target = m_carried;
    if (target->m_physics == 0) {
        target->AddPhysics();
    }
    vector3& velocity = target->m_physics->m_velocity;
    velocity = WorldDirection(vPLAYER_CARRIED_ACTOR_INITIAL_THROW_VELOCITY);

    m_carried->SetCollides(1);
    m_carried->m_privateSettings &= ~0x2000;
    m_carried->AddPublicSetting(static_cast<CActor::PublicSettingType>(0x8000));
    SetGravityEffect__6CActorf(m_carried, lbl_8027A73C);

    HandleCause(23, 0, m_carried);
    m_carried->HandleCause(24, 0, this);
    m_carried = 0;
    m_isCarrying = 0;
    m_privateSettings &= ~0x01000000U;
}
