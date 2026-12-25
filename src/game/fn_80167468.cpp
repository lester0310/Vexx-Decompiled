// Vexx (GJXP51) - Span Area 1: fn_80167468
// Address: 0x80167468 - 0x801674DC (size 0x74)
// Symbol: fn_80167468 (fn_80167468)

extern "C" {
extern const float lbl_8027706C;
extern void* _g_JinxedGame;
void SetVexxPowerOn__11CJinxedGameFi(void*, int);

void fn_80167468(char* self, int flag) {
    void* game = _g_JinxedGame;
    float c;
    if (flag != 0) {
        SetVexxPowerOn__11CJinxedGameFi(game, 1);
        *(int*)(self + 0x34) = 0;
        c = lbl_8027706C;
        *(float*)(self + 0x04) = c;
    } else {
        char* p = *(char**)(self + 0x3C);
        *(int*)(p + 0x3840) = 0;
        SetVexxPowerOn__11CJinxedGameFi(game, 0);
        c = lbl_8027706C;
    }
    *(float*)self = c;
}
}
