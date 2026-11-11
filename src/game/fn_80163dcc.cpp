// Vexx (GJXP51) - Span Area 1: fn_80163dcc
// Address: 0x80163DCC - 0x80163E4C (size 0x80)
// Symbol: fn_80163DCC (fn_80163DCC)

extern "C" {
extern void* _g_JinxedGame;
void fn_80155AA0(void* game);
void fn_800E72B8(int);
void fn_80155974(void* game);

void fn_80163DCC(void* self) {
    void* game = _g_JinxedGame;
    volatile int* pFlags = (volatile int*)((char*)self + 0x2C);
    if (*pFlags & 1) {
        fn_80155AA0(game);
    }
    if (*pFlags & 2) {
        fn_800E72B8(0);
    }
    if (*pFlags & 4) {
        fn_800E72B8(1);
    }
    if (*pFlags & 8) {
        fn_80155974(game);
    }
}
}
