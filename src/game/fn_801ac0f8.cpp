// Vexx (GJXP51) - Span Area 1: fn_801ac0f8
// Address: 0x801AC0F8 - 0x801AC184 (size 0x8C)
// Symbol: __ct__13CJinxedCameraFPCcPCcPCc (__ct__13CJinxedCameraFPCcPCcPCc)

extern "C" {
extern void* lbl_802B9C28;
extern const float lbl_80280FDC;

void fn_80119FB8(void*);
void* fn_801ACD80(void*);
void fn_80254174(void*);
void __t8safe_ptr1Z6CActor(void*);
void fn_801AC20C(void*);

void* __ct__13CJinxedCameraFPCcPCcPCc(char* self) {
    fn_80119FB8(self);
    *(void**)(self + 608) = &lbl_802B9C28;
    fn_801ACD80(self + 1872);
    fn_80254174(self + 1892);
    __t8safe_ptr1Z6CActor(self + 1956);
    __t8safe_ptr1Z6CActor(self + 1968);
    float zero = lbl_80280FDC;
    float* p = (float*)(self + 1984);
    p[0] = zero;
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    p[4] = zero;
    __t8safe_ptr1Z6CActor(self + 2004);
    fn_801AC20C(self);
    return self;
}
}
