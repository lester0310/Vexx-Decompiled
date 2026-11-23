struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80280F90;
extern const float lbl_80280F94;
extern const float lbl_80280F98;
extern const float lbl_80280F9C;
extern const float lbl_80280FA0;
extern const float lbl_80280FA4;

void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);
void MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff(void*, const vector3&, float, float, float);
void MaintainLookatVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3(void*, const vector3&);
void HaltMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(void*);
void HaltMaintainingLookatRelativeVector__25CFreeFollowCameraBehaviorFv(void*);

void UseUnderwaterSwimCam__13CJinxedCameraFi(char* self, int flag) {
    char* focus = self + 0x7A4;

    if (__opP6CActor__Ct8safe_ptr1Z6CActor(focus) == 0)
        return;

    if (flag) {
        struct {
            vector3 v;
            int pad[2];
        } local;
        vector3* pV = &local.v;
        local.v.x = lbl_80280F90;
        pV->z = lbl_80280F94;
        pV->y = lbl_80280F90;
        MaintainVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3fff(
            __opP6CActor__Ct8safe_ptr1Z6CActor(focus), *pV, lbl_80280F98, lbl_80280F9C, lbl_80280FA0);

        local.v.x = lbl_80280F90;
        pV->y = lbl_80280F90;
        pV->z = lbl_80280FA4;
        MaintainLookatVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFRC7vector3(
            __opP6CActor__Ct8safe_ptr1Z6CActor(focus), *pV);
    } else {
        HaltMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(__opP6CActor__Ct8safe_ptr1Z6CActor(focus));
        HaltMaintainingLookatRelativeVector__25CFreeFollowCameraBehaviorFv(__opP6CActor__Ct8safe_ptr1Z6CActor(focus));
    }
}
}