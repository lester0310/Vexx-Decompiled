extern "C" {
extern const float lbl_80281E98;
extern const float lbl_80281E9C;
float fn_801D3288(void*);
void fn_801B18CC(void*);

void fn_801B36A0(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int mode = 0;
    if (pMode != 0)
        mode = *pMode;

    if (mode == 24) {
        char* sub = self + 0x5E4;
        float val = *(float*)(sub + 0xC);
        val = (val < lbl_80281E98) ? fn_801D3288(sub) : val;
        if (val < lbl_80281E9C)
            *(int*)(self + 0x634) = 1;
    } else {
        fn_801B18CC(self);
    }
}
}
