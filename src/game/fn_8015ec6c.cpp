// Vexx (GJXP51) - Span Area 1: fn_8015ec6c
// Address: 0x8015EC6C - 0x8015ECD8 (size 0x6C)
// Symbol: __dt__9CPowerBarFv (__dt__9CPowerBarFv)



extern void* __vt__9CPowerBar[];

extern "C" {
void __dt__13CScreenSpriteFv(void* self, int flag);

void __dt__9CPowerBarFv(void* self, int flag) {
    *(void**)((char*)self + 0x4C) = __vt__9CPowerBar;
    void* child = *(void**)((char*)self + 0xCC);
    if (child != 0) {
        char* vtbl = *(char**)((char*)child + 0x4C);
        short delta = *(short*)(vtbl + 8);
        void (*fn)(void*, int) = *(void(**)(void*, int))(vtbl + 0xC);
        fn((char*)child + delta, 3);
    }
    __dt__13CScreenSpriteFv(self, flag);
}
}
