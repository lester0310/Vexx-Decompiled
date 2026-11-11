// Vexx (GJXP51)
extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);

void fn_801ACC84(char* self, float arg1) {
    volatile int pad;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(self + 0x7a4) != 0) {
        char* actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(self + 0x7a4);
        *(float*)(actor + 0x714) = arg1;
    }
}
}
