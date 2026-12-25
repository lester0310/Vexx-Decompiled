// Vexx (GJXP51) - Span Area 1: fn_801704b4
// Address: 0x801704B4 - 0x80170598 (size 0xE4)
// Symbol: PoleClimbSetup__13CPlayerObjectFR6CActor (PoleClimbSetup__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A270;
extern const float lbl_8027A274;
extern const float lbl_8027A278;

}

void CPlayerObject::PoleClimbSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    float c = lbl_8027A270;
    CBasicPhysics* physics = self->m_physics;
    vector3* a = &physics->m_velocity;
    vector3* b = &self->m_movement;
    a->z = c;
    a->y = c;
    a->x = c;
    b->z = c;
    b->y = c;
    b->x = c;

    int mode = 0;
    CActorMode* obj = self->m_mode.Get();
    if (obj != 0) {
        mode = obj->m_previous;
    }
    if (mode == 77) {
        self->m_movingHand = 0;
        self->Mesh()->SetCurrentAnimationTime(lbl_8027A274);
    } else {
        self->m_movingHand = 1;
        self->Mesh()->SetCurrentAnimationTime(lbl_8027A278);
    }
}
