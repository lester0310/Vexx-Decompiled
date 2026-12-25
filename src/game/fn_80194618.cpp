// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
int fn_801782D8();
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);

}

void CPlayerObject::UnderwaterIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (fn_801782D8() == 0) {
        void* cam = self->GetJinxedCamera();
        if (cam != 0) {
            UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 1);
        }
    }
}
