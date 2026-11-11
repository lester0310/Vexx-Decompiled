
extern "C" {
extern void* lbl_802B9FD0;
extern const float lbl_80281168;
extern const float lbl_8028116C;

void* fn_80116A0C(void* self);
void fn_802547A8(void* member, void* arg);
void fn_801ADEB0(void* self);

void* fn_801ADE40(char* self) {
    fn_80116A0C(self);
    float f1 = lbl_80281168;
    void* vt = &lbl_802B9FD0;
    *(float*)(self + 0x2d0) = f1;
    *(void**)(self + 0x260) = vt;
    char stack_dummy[8];
    *(int*)(self + 0x2f4) = 0;
    *(float*)(self + 0x2d4) = lbl_8028116C;
    fn_802547A8(self + 0x2f8, stack_dummy);
    fn_801ADEB0(self);
    return self;
}
}
