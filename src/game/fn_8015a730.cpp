// Vexx (GJXP51) - Span Area 1: fn_8015a730
extern "C" {
void fn_8015C4D8(void*);
void fn_8015EE2C(void*, float);
extern const float lbl_8027517C;
}

extern "C" void DismissCounters__8CGameHUDFv(char* self, void* arg) {
    char* obj1 = *(char**)(self + 0x284);
    if (obj1 != 0) {
        char* vtbl = *(char**)(obj1 + 0x4C);
        short off = *(short*)(vtbl + 0x40);
        void (*fn)(void*) = *(void (**)(void*))(vtbl + 0x44);
        fn(obj1 + off);
    }

    char* obj2 = *(char**)(self + 0x288);
    if (obj2 != 0) {
        char* vtbl = *(char**)(obj2 + 0x4C);
        short off = *(short*)(vtbl + 0x40);
        void (*fn)(void*, void*) = *(void (**)(void*, void*))(vtbl + 0x44);
        fn(obj2 + off, arg);
    }

    char* obj3 = *(char**)(self + 0x28C);
    if (obj3 != 0) {
        char* vtbl = *(char**)(obj3 + 0x4C);
        short off = *(short*)(vtbl + 0x40);
        void (*fn)(void*, void*) = *(void (**)(void*, void*))(vtbl + 0x44);
        fn(obj3 + off, arg);
    }

    char* obj4 = *(char**)(self + 0x290);
    if (obj4 != 0) {
        fn_8015C4D8(obj4);
    }

    char* obj5 = *(char**)(self + 0x294);
    if (obj5 != 0) {
        fn_8015EE2C(obj5, lbl_8027517C);
    }
}
