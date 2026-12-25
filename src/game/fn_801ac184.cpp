// Vexx (GJXP51) - Span Area 1: fn_801ac184
// Address: 0x801AC184 - 0x801AC20C (size 0x88)
// Symbol: __dt__13CJinxedCameraFv (__dt__13CJinxedCameraFv)

extern "C" {
extern void* __vt__13CJinxedCamera;
void EndBehaviors__13CJinxedCameraFv(void*);
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dt__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__Fv(void*, int);
void __dt__18CThirdPersonCameraFv(void*, int);
void fn_801ACCFC(void*);

void __dt__13CJinxedCameraFv(char* self, int flag) {
    *(void**)(self + 0x260) = &__vt__13CJinxedCamera;
    EndBehaviors__13CJinxedCameraFv(self);
    destroy_safe_actor_pointer(self + 0x7D4, 2);
    destroy_safe_actor_pointer(self + 0x7B0, 2);
    destroy_safe_actor_pointer(self + 0x7A4, 2);
    __dt__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__Fv(self + 0x778, 2);
    __dt__18CThirdPersonCameraFv(self, 0);
    if (flag & 1) {
        fn_801ACCFC(self);
    }
}
}
