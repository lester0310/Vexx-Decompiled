// Vexx (GJXP51) - Span Area 1: fn_80193cc4
// Address: 0x80193CC4 - 0x80193D54 (size 0x90)
// Symbol: FlyExit__13CPlayerObjectFR6CActor (FlyExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD08;

}

void CPlayerObject::FlyExit(CActor& owner) {
    CPlayerObject* actor = static_cast<CPlayerObject*>(&owner);
    float *physics;
    void *camera;

    if (actor->m_physics == 0)
        actor->AddPhysics();

    physics = (float *)actor->m_physics;
    {
        float *v = (float *)((char *)physics + 0x1C);
        v[2] = lbl_8027CD08;
        v[1] = lbl_8027CD08;
        *(float *)((char *)physics + 0x1C) = lbl_8027CD08;
    }
    actor->SetCollides(1);
    actor->m_settings |= 0x20;

    camera = actor->GetBlendedCamera();
    if (camera != 0) {
        camera = actor->GetBlendedCamera();
        *(unsigned int *)((char *)camera + 0x5C4) &= ~0x2;
    }
}
