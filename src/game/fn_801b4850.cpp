// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281EF0;
void fn_801B0D64(void*);

void fn_801B4850(char* self) {
    fn_801B0D64(self);
    *(int*)(self + 0x678) = 0;
    float val = lbl_80281EF0;
    *(float*)(self + 0x66c) = *(float*)(self + 0x664) = *(float*)(self + 0x660) = val;
}
}
