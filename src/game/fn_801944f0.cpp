// Vexx (GJXP51) - Span Area 1: fn_801944f0

#include "game/player.hpp"

extern "C" {
extern float lbl_8027CD34;
void SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(void* self, float value);

}

void CPlayerObject::WaterSurfaceIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    char* obj = (char*)self->GetJinxedCamera();
    char* vtable = *(char**)(obj + 0x260);
    short offset = *(short*)(vtable + 0x368);
    void (*method)(void*, float, float) =
        *(void (**)(void*, float, float))(vtable + 0x36C);
    method(obj + offset, lbl_8027CD34, lbl_8027CD34);
    SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(self->GetJinxedCamera(), lbl_8027CD34);
}
