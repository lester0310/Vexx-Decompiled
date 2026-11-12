// NONMATCHING: 73/76 instructions (+12 bytes)
// BLOCKER: register-matrix
// NOTES: store order + missing lbl_80275450 constant load

// Vexx (GJXP51) - Span Area 1: fn_8015c578
// Address: 0x8015C578 - 0x8015C6A8 (size 0x130)
// Symbol: fn_8015C578 (fn_8015C578)

extern "C" {
extern void* lbl_802B3010;
extern const char lbl_80275430;
extern const float lbl_80275434;
extern const float lbl_80275438;
extern const float lbl_8027543C;
extern const float lbl_80275440;
extern const float lbl_80275444;
extern const float lbl_80275448;
extern const float lbl_8027544C;
extern float lbl_80275450;
extern void* _g_Game;

void* fn_8012FF64(void*, int);
void fn_80130168(void*, int, void*);
void fn_80130270(void*);
void fn_80130264(void*, float, float);
float fn_800B2A1C(void*, const void*);

void* fn_8015C578(char* self, void* arg) {
    fn_8012FF64(self, 1);
    *(void**)(self + 0x4C) = &lbl_802B3010;
    *(int*)(self + 0x50) = -1;
    *(int*)(self + 0x14) = 4;
    if (arg != 0) {
        fn_80130168(self, 0, arg);
        *(int*)(self + 0x10) = 0;
    }

    *(float*)(self + 0x54) = lbl_80275434;
    *(float*)(self + 0x58) = lbl_80275438;
    *(float*)(self + 0x5C) = lbl_8027543C;
    *(float*)(self + 0x60) = lbl_80275438;
    *(float*)(self + 0x64) = lbl_80275440;
    *(float*)(self + 0x68) = lbl_80275444;
    *(float*)(self + 0x6C) = lbl_80275448;
    *(float*)(self + 0x70) = lbl_8027544C;
    *(int*)(self + 0x74) = 1;
    *(float*)(self + 0x78) = lbl_8027544C;
    *(float*)(self + 0x7C) = lbl_80275444;
    *(float*)(self + 0x84) = lbl_80275434;
    *(int*)(self + 0x88) = 0;

    fn_80130270(self);

    char* game = (char*)_g_Game;
    char* a = *(char**)(game + 0xA4);
    char* b = *(char**)(a + 4);
    char* c = *(char**)(b + 4);
    *(float*)(self + 0x80) = fn_800B2A1C(c, &lbl_80275430);

    fn_80130264(self, *(float*)(self + 0x5C), *(float*)(self + 0x60));
    return self;
}
}
