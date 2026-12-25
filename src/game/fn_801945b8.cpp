// Vexx (GJXP51) - Span Area 1: fn_801945b8

extern "C" {
extern float lbl_8027CD44;
void* GetJinxedCamera__13CPlayerObjectFv(void* self);
void SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(void* self, float value);

void WaterSurfaceSwimExit__13CPlayerObjectFR6CActor(char* self) {
    char* obj = (char*)GetJinxedCamera__13CPlayerObjectFv(self);
    char* vtable = *(char**)(obj + 0x260);
    short offset = *(short*)(vtable + 0x368);
    void (*method)(void*, float, float) =
        *(void (**)(void*, float, float))(vtable + 0x36C);
    method(obj + offset, lbl_8027CD44, lbl_8027CD44);
    SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(GetJinxedCamera__13CPlayerObjectFv(self), lbl_8027CD44);
}
}
