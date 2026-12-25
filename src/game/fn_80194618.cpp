// Vexx (GJXP51)
extern "C" {
int fn_801782D8();
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);

void UnderwaterIdleSetup__13CPlayerObjectFR6CActor(void* self) {
    if (fn_801782D8() == 0) {
        void* cam = GetJinxedCamera__13CPlayerObjectFv(self);
        if (cam != 0) {
            UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 1);
        }
    }
}
}
