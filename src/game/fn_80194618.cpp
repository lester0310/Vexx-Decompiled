// Vexx (GJXP51)
extern "C" {
int fn_801782D8();
void* fn_80197AB0(void*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);

void fn_80194618(void* self) {
    if (fn_801782D8() == 0) {
        void* cam = fn_80197AB0(self);
        if (cam != 0) {
            UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 1);
        }
    }
}
}
