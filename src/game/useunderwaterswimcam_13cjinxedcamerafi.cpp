// NONMATCHING: 208/212 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ### useunderwaterswimcam_13cjinxedcamerafi — 52/53 (compiled 208 vs retail 212)

#include "game/follow_camera.hpp"

extern "C" {
extern const float lbl_80280F90;
extern const float lbl_80280F94;
extern const float lbl_80280F98;
extern const float lbl_80280F9C;
extern const float lbl_80280FA0;
extern const float lbl_80280FA4;

void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);
}

extern "C" void UseUnderwaterSwimCam__13CJinxedCameraFi(char* self, int flag) {
    char* focus = self + 0x7A4;

    if (__opP6CActor__Ct8safe_ptr1Z6CActor(focus) == 0)
        return;

    if (flag) {
        vector3 v;
        v.X = lbl_80280F90;
        v.Y = lbl_80280F90;
        v.Z = lbl_80280F94;

        ((CFreeFollowCameraBehavior*)__opP6CActor__Ct8safe_ptr1Z6CActor(focus))
            ->MaintainVectorRelativeToFocusActor(v, lbl_80280F98,
                                                 lbl_80280F9C, lbl_80280FA0);

        v.X = lbl_80280F90;
        v.Y = lbl_80280F90;
        v.Z = lbl_80280FA4;

        ((CFreeFollowCameraBehavior*)__opP6CActor__Ct8safe_ptr1Z6CActor(focus))
            ->MaintainLookatVectorRelativeToFocusActor(v);
    } else {
        ((CFreeFollowCameraBehavior*)__opP6CActor__Ct8safe_ptr1Z6CActor(focus))
            ->HaltMaintainingRelativeVector();
        ((CFreeFollowCameraBehavior*)__opP6CActor__Ct8safe_ptr1Z6CActor(focus))
            ->HaltMaintainingLookatRelativeVector();
    }
}
