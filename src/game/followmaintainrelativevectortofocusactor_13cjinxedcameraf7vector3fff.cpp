// Vexx (GJXP51)
#include "game/view.hpp"

extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);
void MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff(void*, const vector3&, float, float, float);

void FollowMaintainRelativeVectorToFocusActor__13CJinxedCameraF7vector3fff(char* self, vector3 v, float f1, float f2, float f3) {
    float stack_pad[6];
    (void)stack_pad;
    char* focus = self + 0x7A4;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(focus) != 0) {
        MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff(
            __opP6CActor__Ct8safe_ptr1Z6CActor(focus), v, f1, f2, f3);
    }
}
}
