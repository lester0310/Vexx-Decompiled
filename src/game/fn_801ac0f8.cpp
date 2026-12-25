// Vexx (GJXP51) - Span Area 1: fn_801ac0f8
// Address: 0x801AC0F8 - 0x801AC184 (size 0x8C)
// Symbol: __ct__13CJinxedCameraFPCcPCcPCc (__ct__13CJinxedCameraFPCcPCcPCc)

extern "C" {
extern void* __vt__13CJinxedCamera;
extern const float lbl_80280FDC;

void __ct__18CThirdPersonCameraFPCcPCcPCc(void*);
void* __ct__23CJinxedCameraParametersFv(void*);
void __ct__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_Fv(void*);
void __t8safe_ptr1Z6CActor(void*);
void Initialize__13CJinxedCameraFv(void*);

void* __ct__13CJinxedCameraFPCcPCcPCc(char* self) {
    __ct__18CThirdPersonCameraFPCcPCcPCc(self);
    *(void**)(self + 608) = &__vt__13CJinxedCamera;
    __ct__23CJinxedCameraParametersFv(self + 1872);
    __ct__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_Fv(self + 1892);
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
    Initialize__13CJinxedCameraFv(self);
    return self;
}
}
