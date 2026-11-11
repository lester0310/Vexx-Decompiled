// Vexx (GJXP51) - Span Area 1: fn_801aca94
// Address: 0x801ACA94 - 0x801ACAF4 (size 0x60)
// Symbol: fn_801ACA94 (fn_801ACA94)

extern "C" {
extern float lbl_80280FF8;
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);

bool fn_801ACA94(char* self) {
    void* ptr = self + 0x7A4;
    bool r = false;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(ptr) != 0) {
        void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(ptr);
        r = *(float*)((char*)actor + 0x2F8) != lbl_80280FF8;
    }
    return r;
}
}
