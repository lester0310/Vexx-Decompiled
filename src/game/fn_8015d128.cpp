// Vexx (GJXP51) - Span Area 1: fn_8015d128
// Address: 0x8015D128 - 0x8015D264 (size 0x13C)
// Symbol: __ct__14CLetterBoxBarsFPCc (__ct__14CLetterBoxBarsFPCc)
// MATCHING: 79/79 instructions (0x13C bytes)

extern "C" {
extern char __vt__14CLetterBoxBars[];
extern char lbl_802742A8[];
extern const float lbl_80275568;
extern const float lbl_8027556C;
extern const float lbl_80275570;

void __ct__13CScreenSpriteFi(void* self, int arg);
void SetScale__13CScreenSpriteFff(void* self, float a, float b);
int Load__13CScreenSpriteFiPCc(void* self, int arg, const char* name);

void* __ct__14CLetterBoxBarsFPCc(void* self, const char* name) {
    char* p = static_cast<char*>(self);

    __ct__13CScreenSpriteFi(self, 1);
    *(void**)(p + 0x4C) = __vt__14CLetterBoxBars;

    if (name == 0 || name[0] == 0) {
        name = lbl_802742A8;
    }

    float* v = reinterpret_cast<float*>(p + 0x5C);
    *(int*)(p + 0x14) = 0;
    float c0 = lbl_80275568;
    SetScale__13CScreenSpriteFff(self, c0, c0);

    float c1 = lbl_8027556C;
    float c2 = lbl_80275570;
    *(int*)(p + 0x50) = 3;
    *(float*)(p + 0x54) = c1;
    *(float*)(p + 0x58) = c2;
    v[1] = c1;
    v[0] = c1;

    if (Load__13CScreenSpriteFiPCc(self, 0, name) != 0) {
        *(int*)(p + 0x10) = 0;
        int* q = *(int**)(p + 4);
        int flag = 0;
        if (q[0] != -1) {
            flag = 1;
        }
        int x = 1;
        int y = 1;
        if (flag) {
            x = q[1];
            y = q[2];
        }
        v[0] = static_cast<float>(x);
        v[1] = static_cast<float>(y);
    }

    return self;
}
}
