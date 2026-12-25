// Vexx (GJXP51) - Span Area 1: fn_801ac2b8
// Address: 0x801AC2B8 - 0x801AC348 (size 0x90)
// Symbol: EndBehaviors__13CJinxedCameraFv (EndBehaviors__13CJinxedCameraFv)

extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void* __rf__17safe_ptrCFv(void*);

void EndBehaviors__13CJinxedCameraFv(char* self) {
    char* sp1 = self + 0x7A4;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(sp1) != 0) {
        char* act = (char*)__rf__17safe_ptrCFv(sp1);
        char* vtable = *(char**)(act + 0x260);
        short offset = *(short*)(vtable + 0x1B8);
        typedef void (*Fn)(void*);
        Fn fn = *(Fn*)(vtable + 0x1BC);
        fn(act + offset);
    }

    char* sp2 = self + 0x7B0;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(sp2) != 0) {
        char* act = (char*)__rf__17safe_ptrCFv(sp2);
        char* vtable = *(char**)(act + 0x260);
        short offset = *(short*)(vtable + 0x1B8);
        typedef void (*Fn)(void*);
        Fn fn = *(Fn*)(vtable + 0x1BC);
        fn(act + offset);
    }
}
}
