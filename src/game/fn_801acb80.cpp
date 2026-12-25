// Vexx (GJXP51)
extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);
void fn_80215418(void* actor);

void PlayerLanded__13CJinxedCameraFv(char* self) {
    void* ptr = self + 0x7A4;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(ptr) != 0) {
        void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(ptr);
        fn_80215418(actor);
    }
}
}
