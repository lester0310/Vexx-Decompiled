// Vexx (GJXP51) - Span Area 1: fn_8015ec6c
// Address: 0x8015EC6C - 0x8015ECD8 (size 0x6C)
// Symbol: fn_8015EC6C (fn_8015EC6C)



extern void* lbl_802B33D0[];

extern "C" {
void fn_8012FFD8(void* self, int flag);

void fn_8015EC6C(void* self, int flag) {
    *(void**)((char*)self + 0x4C) = lbl_802B33D0;
    void* child = *(void**)((char*)self + 0xCC);
    if (child != 0) {
        char* vtbl = *(char**)((char*)child + 0x4C);
        short delta = *(short*)(vtbl + 8);
        void (*fn)(void*, int) = *(void(**)(void*, int))(vtbl + 0xC);
        fn((char*)child + delta, 3);
    }
    fn_8012FFD8(self, flag);
}
}
