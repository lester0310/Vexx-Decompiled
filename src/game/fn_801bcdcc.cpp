// Vexx (GJXP51)
extern "C" {
extern void* lbl_802C0038;
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void fn_801DB500(void*, int);

void fn_801BCDCC(char* self, int flag) {
    *(void**)(self + 0x260) = &lbl_802C0038;
    destroy_safe_actor_pointer(self + 0x598, 2);
    fn_801DB500(self, flag);
}
}
