// Vexx (GJXP51) - Span Area 1: fn_80194f38
// Address: 0x80194F38 - 0x8019501C (size 0xE4)
// Symbol: CrouchedSkidAdvance__13CPlayerObjectFR6CActorf (CrouchedSkidAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD8C;
extern const float lbl_8027CD90;

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void* self, int index);

}

void CPlayerObject::CrouchedSkidAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerObject::SkidAdvance(*self, time);
    if (self->CanStandFromCrouch() == 0) {
        if (self->m_physics == 0) {
            self->AddPhysics();
        }
        CBasicPhysics* physics = self->m_physics;
        float c = lbl_8027CD8C;
        vector3* a = &physics->m_velocity;
        a->z = c;
        a->y = c;
        a->x = c;
    }

    CBasicPhysics* physics = self->m_physics;
    const vector3* velocity = physics != 0 ? &physics->m_velocity : &CActor::m_ZeroVector;
    float lengthSquared = velocity->x * velocity->x
        + velocity->y * velocity->y
        + velocity->z * velocity->z;
    if (lengthSquared < lbl_8027CD90) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 7) != 0) {
            if (self->m_animationMode != 0x18) {
                self->PlayAnyModeAnimationFrom(0x18);
                self->m_animationMode = 0x18;
            }
        }
    }
}
