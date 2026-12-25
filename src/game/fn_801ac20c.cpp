// Vexx (GJXP51) - Span Area 1: fn_801ac20c
// Address: 0x801AC20C - 0x801AC27C (size 0x70)
// Symbol: Initialize__13CJinxedCameraFv (Initialize__13CJinxedCameraFv)

extern "C" {
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void SetActions__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_FPCQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_7CActioni(void*, const void*, int);
extern const float lbl_80280FE0;
extern const char lbl_80280DF0[];

void Initialize__13CJinxedCameraFv(char* self) {
    int zero = 0;
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x7A4, 0);
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x7B0, 0);
    *(int*)(self + 0x7BC) = zero;
    float fzero = lbl_80280FE0;
    *(float*)(self + 0x798) = fzero;
    *(float*)(self + 0x79C) = fzero;
    SetActions__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_FPCQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_7CActioni(self + 0x764, lbl_80280DF0, 4);
    *(int*)(self + 0x7E0) = zero;
}
}
