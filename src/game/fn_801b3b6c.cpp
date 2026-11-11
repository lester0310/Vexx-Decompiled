// Vexx (GJXP51) - Span Area 1: fn_801b3b6c
// Address: 0x801B3B6C - 0x801B3BD4 (size 0x68)
// Symbol: fn_801B3B6C (fn_801B3B6C)



extern "C" {
extern float lbl_80281EB4;
extern float lbl_80281EB8;

void fn_801B3B6C(char* self) {
    char* p = *(char**)(self + 0x144);
    float f = p ? *(float*)(p + 16) : lbl_80281EB8;
    if (f > lbl_80281EB4) {
        char* vt = *(char**)(self + 0x260);
        short off = *(short*)(vt + 0x260);
        void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 0x264);
        fn(self + off, 22);
    }
}
}
