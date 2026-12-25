

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A740; // 0.0f
extern const float lbl_8027A744; // 1.0f
extern const vector3 vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION;

void SetGravityEffect__6CActorf(void* actor, float val);

static inline float rotationY(CPlayerObject* self) {
    radian3 angles = self->m_rotation.Angles();

    return angles.y;
}

}

void CPlayerObject::DropCarriedActor() {
    radian3 rot;
    float zero = lbl_8027A740;
    rot.x = zero;
    radian3* r = &rot;
    r->y = zero;
    r->z = zero;

    rot.y = rotationY(this);

    vector3 position;
    const vector3* myPos = &m_position;
    m_carried->SetRotations(rot);

    CActor* carried = m_carried;
    vector3 dir = WorldDirection(vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION);

    position.x = m_position.x + dir.x;
    position.y = myPos->y + dir.y;
    position.z = myPos->z + dir.z;
    carried->SetPosition(position);

    m_carried->SetCollides(1);
    SetGravityEffect__6CActorf(m_carried, lbl_8027A744);
    m_carried->AddPublicSetting(static_cast<CActor::PublicSettingType>(0x8000));

    {
        HandleCause(23, 0, m_carried);
    }
    {
        CActor* c = m_carried;
        c->HandleCause(24, 0, this);
    }

    m_carried = 0;
    m_isCarrying = 0;
    m_privateSettings &= ~0x01000000U;
}
