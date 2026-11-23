// NONMATCHING: 31/33 instructions (size 124/132)
// BLOCKER: Scheduling / volatile FPR f1 cross-call preservation

extern "C" {
extern const float lbl_80281E98;
extern const float lbl_80281E9C;

void fn_801D3288(void*);
void fn_801B18CC(void*);

void fn_801B36A0(char* self) {
    int val = 0;
    void* sub = *(void**)(self + 0x144);
    if (sub != 0) {
        val = *(int*)sub;
    }
    if (val == 0x18) {
        char* v = self + 0x5e4;
        float f1 = *(float*)(v + 0xc);
        if (f1 < lbl_80281E98) {
            fn_801D3288(v);
        } else if (f1 < lbl_80281E9C) {
            *(int*)(self + 0x634) = 1;
        }
    } else {
        fn_801B18CC(self);
    }
}
}
