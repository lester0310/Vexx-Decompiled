// Vexx (GJXP51) - Span Area 1: fn_80193c14
// Address: 0x80193C14 - 0x80193C78 (size 0x64)
// Symbol: FirstPersonExit__13CPlayerObjectFR6CActor (FirstPersonExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CCF8;
extern const float lbl_8027CCFC;

void fn_801AB574(void *camera);
float x_ModAngle2__Ff(float angle);

}

void CPlayerObject::FirstPersonExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float value = lbl_802A7A3C;
    void *camera;

    self->SetStepping(0, value, value);
    camera = self->GetJinxedCamera();
    fn_801AB574(camera);
    self->m_yawStep = lbl_8027CCF8;
    self->m_headLimits.m_min.x = x_ModAngle2__Ff(lbl_8027CCFC);
}
