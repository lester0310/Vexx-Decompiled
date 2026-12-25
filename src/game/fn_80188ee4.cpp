

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C300;
extern const vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;

static inline void ZeroXZY(vector3& v, float f) {
    v.x = f;
    v.y = f;
    v.z = f;
}

}

void CPlayerObject::ClimbLeapCatchSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_climb.m_isClimbing = 1;
    if (self->m_physics == 0)
        self->AddPhysics();
    ZeroXZY(*(&self->m_physics->m_velocity), lbl_8027C300);
    self->unknown14328[1] = 0;

    int prevMode = 0;
    CActorMode* pMode = self->m_mode.Get();
    if (pMode != 0)
        prevMode = pMode->m_previous;

    if (prevMode == 48) {
        switch (self->m_climb.m_leapDirection) {
        case 0x10000:
        case 0x90000:
            self->PlayAnyModeAnimationFrom(168);
            break;
        case 0x20000:
        case 0xA0000:
            self->PlayAnyModeAnimationFrom(171);
            break;
        case 0x40000:
        case 0x50000:
        case 0x60000:
        case 0x80000:
            self->PlayAnyModeAnimationFrom(165);
            break;
        }
    } else {
        self->PlayAnyModeAnimationFrom(165);
    }

    self->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
}
