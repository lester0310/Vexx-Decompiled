

#include "game/player.hpp"

extern "C" {
void fn_801979FC(CPlayerObject*);

}

void CPlayerObject::FallAdvance(CActor& actor, float f1) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float f13 = self->unknown644;
    float f0 = self->m_parameters.fTimeBeforePanicBegin;

    if (f13 >= f0) {
        CBasicPhysics* v = self->m_physics;
        const vector3* vec = (v != 0) ? &v->m_velocity : &CActor::m_ZeroVector;
        if (vec->y < self->m_parameters.fMinFallVelocityToTriggerDamage) {
            int state = self->m_animationMode;
            if (state == 0 || state == 86) {
                self->m_animationMode = 110;
                self->PlayAnyModeAnimationFrom(110);
            }
        }
    }

    if (self->m_animationMode == 110) {
        CBasicPhysics* v = self->m_physics;
        const vector3* vec = (v != 0) ? &v->m_velocity : &CActor::m_ZeroVector;
        if (vec->y > self->m_parameters.fMinFallVelocityToTriggerDamage) {
            self->m_animationMode = 30;
            self->PlayAnyModeAnimationFrom(30);
        }
    }

    if (self->ShouldBeginGliding()) {
        fn_801979FC(self);
    }

    if (self->unknown2668 & 1) {
        self->CalculateAirborneMovement(f1, 0);
    }

    if (self->unknown105 & 32) {
        self->EnterWater();
    }
}
