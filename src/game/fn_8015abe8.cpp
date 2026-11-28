// Vexx (GJXP51) - Span Area 1: fn_8015abe8
// Address: 0x8015ABE8 - 0x8015AE28 (size 0x240)
// Symbol: fn_8015ABE8

extern "C" {
extern const char lbl_80275224[]; // "3"
extern const float lbl_80275228;
extern const float lbl_8027522C;
extern const float lbl_80275230;
extern const float lbl_80275234;
extern const float lbl_80275238;
extern const float lbl_8027523C;
extern const float lbl_80275240;
extern const float lbl_80275244;
extern const float lbl_80275248;
extern const float lbl_8027524C;
extern const float lbl_80275250;
extern const float lbl_80275254;
extern const float lbl_80275258;
extern const float lbl_8027525C;
extern const float lbl_80275260;
extern const float lbl_80275264;
extern const float lbl_80275268;
extern const float lbl_8027526C;
extern const float lbl_80275270;
extern const float lbl_80275274;
extern const float lbl_80275278;
extern const float lbl_8027527C;
extern const float lbl_80275280;
extern const float lbl_80275284;
extern const float lbl_80275288;
extern const float lbl_8027528C;
extern const float lbl_80275290;
extern void* _g_Game;

float fn_800B2A1C(void*, const char*);

void fn_8015ABE8(char* self) {
    *(int*)(self + 20) = 4;
    *(float*)(self + 732) = lbl_80275230;
    *(float*)(self + 740) = lbl_80275238;
    *(float*)(self + 744) = lbl_80275234;
    *(float*)(self + 748) = lbl_8027523C;
    *(float*)(self + 756) = lbl_80275240;
    *(int*)(self + 764) = 1;
    *(float*)(self + 772) = lbl_80275244;
    *(float*)(self + 776) = lbl_80275248;

    *(int*)(self + 80) = 0;
    *(float*)(self + 84) = lbl_80275228;
    *(float*)(self + 88) = lbl_80275228;
    *(float*)(self + 92) = lbl_80275228;
    *(float*)(self + 96) = lbl_80275228;
    *(int*)(self + 100) = 0;
    *(float*)(self + 104) = lbl_8027522C;
    *(float*)(self + 116) = lbl_8027522C;
    *(int*)(self + 112) = 0;
    *(float*)(self + 108) = lbl_80275228;

    *(float*)(self + 736) = lbl_80275234;
    *(float*)(self + 752) = lbl_8027522C;
    *(float*)(self + 760) = lbl_80275228;
    *(float*)(self + 768) = lbl_80275228;
    *(int*)(self + 708) = 0;
    *(int*)(self + 720) = 0;

    *(int*)(self + 132) = 0;
    *(float*)(self + 148) = lbl_80275228;
    *(float*)(self + 220) = lbl_8027524C;
    *(float*)(self + 224) = lbl_80275250;
    *(float*)(self + 208) = lbl_80275254;
    *(float*)(self + 212) = lbl_80275258;
    *(float*)(self + 196) = lbl_8027525C;
    *(float*)(self + 200) = lbl_80275260;
    *(float*)(self + 184) = lbl_80275264;
    *(float*)(self + 188) = lbl_80275268;
    *(float*)(self + 172) = lbl_8027526C;
    *(float*)(self + 176) = lbl_80275270;
    *(float*)(self + 160) = lbl_80275274;
    *(float*)(self + 164) = lbl_80275278;

    *(float*)(self + 724) = lbl_80275228;
    *(float*)(self + 124) = lbl_80275228;
    *(int*)(self + 128) = 0;
    *(float*)(self + 136) = lbl_80275228;
    *(float*)(self + 140) = lbl_80275228;
    *(float*)(self + 144) = lbl_80275228;

    *(float*)(self + 216) = lbl_8027527C;
    *(float*)(self + 204) = lbl_80275280;
    *(float*)(self + 192) = lbl_80275284;
    *(float*)(self + 180) = lbl_80275288;
    *(float*)(self + 168) = lbl_8027528C;
    *(float*)(self + 156) = lbl_8027522C;

    char* vtbl = *(char**)(self + 76);
    short adj1 = *(short*)(vtbl + 40);
    void (*setPos)(void*, float, float) = *(void (**)(void*, float, float))(vtbl + 44);
    setPos(self + adj1, *(float*)(self + 740), *(float*)(self + 744));

    char* game = *(char**)_g_Game;
    char* fontMgr = *(char**)(*(char**)(*(char**)(game + 164) + 4) + 4);
    *(float*)(self + 120) = fn_800B2A1C(fontMgr, lbl_80275224);

    short adj2 = *(short*)(vtbl + 48);
    void (*setSize)(void*, float, float) = *(void (**)(void*, float, float))(vtbl + 52);
    setSize(self + adj2, lbl_80275290, lbl_80275290);
}
}
