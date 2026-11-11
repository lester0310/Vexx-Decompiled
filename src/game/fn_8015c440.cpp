// Vexx (GJXP51) - Span Area 1: fn_8015c440
// Address: 0x8015C440 - 0x8015C4D8 (size 0x98)
// Symbol: fn_8015C440 (fn_8015C440)

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_802753B0;

void* Player__11CJinxedGameCFv(void*);

int fn_8015C440(int unused, float* out1, float* out2) {
    void* p = Player__11CJinxedGameCFv(_g_JinxedGame);

    *out1 = p ? *(float*)((char*)p + 0x830) : lbl_802753B0;
    *out2 = p ? *(float*)((char*)p + 0x828) : lbl_802753B0;

    int r = 0;
    if (*out1 > lbl_802753B0 && *out2 > lbl_802753B0) {
        r = 1;
    }
    return r;
}
}
