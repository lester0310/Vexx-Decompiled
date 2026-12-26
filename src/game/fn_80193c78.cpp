// Vexx (GJXP51) - Span Area 1: fn_80193c78
// Address: 0x80193C78 - 0x80193CC4 (size 0x4C)
// Symbol: FirstPersonWaterExit__13CPlayerObjectFR6CActor (FirstPersonWaterExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD00;
extern const float lbl_8027CD04;

void FirstPersonOff__13CJinxedCameraFv(void *camera);
float x_ModAngle2__Ff(float angle);

}

void CPlayerObject::FirstPersonWaterExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    void *camera = self->GetJinxedCamera();

    FirstPersonOff__13CJinxedCameraFv(camera);
    self->m_yawStep = lbl_8027CD00;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(lbl_8027CD04);
}
