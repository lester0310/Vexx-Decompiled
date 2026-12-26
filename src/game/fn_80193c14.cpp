// Vexx (GJXP51) - Span Area 1: fn_80193c14
// Address: 0x80193C14 - 0x80193C78 (size 0x64)
// Symbol: FirstPersonExit__13CPlayerObjectFR6CActor (FirstPersonExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CCF8;
extern const float lbl_8027CCFC;

void FirstPersonOff__13CJinxedCameraFv(void *camera);
float x_ModAngle2__Ff(float angle);

}

void CPlayerObject::FirstPersonExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float value = fPLAYER_MAX_STEP_HEIGHT;
    void *camera;

    self->SetStepping(0, value, value);
    camera = self->GetJinxedCamera();
    FirstPersonOff__13CJinxedCameraFv(camera);
    self->m_yawStep = lbl_8027CCF8;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(lbl_8027CCFC);
}
