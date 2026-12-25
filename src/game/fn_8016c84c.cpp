// MATCHING: 73/73 instructions (292 bytes)

#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7A50;
extern const float lbl_8027A0E4;
void fn_801986F0(CPlayerObject*);
float x_sqrt__Ff(float);
}

void CPlayerObject::SkidAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    char stack_pad[5];
    (void)stack_pad;

    if (self->m_timeSinceLanding < lbl_802A7A50)
        self->m_physics->m_friction =
            lbl_8027A0E4;

    fn_801986F0(self);

    CBasicPhysics* p = self->m_physics;
    float limit = self->m_parameters.unknown688;
    const vector3* pos = p ? &p->m_velocity : &CActor::m_ZeroVector;
    float len = x_sqrt__Ff(pos->x * pos->x + pos->y * pos->y +
                           pos->z * pos->z);

    if (len <= limit) {
        int flag = 1;
        int st = 0;
        CActorMode* q = self->m_mode.Get();
        if (q)
            st = q->m_current;
        if (st == 25 && self->CanStandFromCrouch() == 0)
            flag = 0;
        if (flag) {
            self->SetMode(self->ModeAfterSkidComplete());
            return;
        }
    }

    if (self->unknown2124 == 0)
        self->Fall(1);
}
