// MATCHING: 76/76 instructions (0x130 bytes)
// .rodata (0x80275430..0x80275454) matches byte-for-byte with retail.

// Vexx (GJXP51) - Span Area 1: fn_8015c578
// Address: 0x8015C578 - 0x8015C6A8 (size 0x130)
// Symbol: __ct__17CInventoryCounterFPCcPCc (__ct__17CInventoryCounterFPCcPCc)

extern "C" {
extern void* lbl_802B3010;
extern void* _g_Game;

void* __ct__13CScreenSpriteFi(void*, int);
void Load__13CScreenSpriteFiPCc(void*, int, void*);
void SetScale__13CScreenSpriteFff(void*, float, float);
void SetPosition__13CScreenSpriteFff(void*, float, float);
float Width__5CFontCFPCc(void*, const void*);

void* __ct__17CInventoryCounterFPCcPCc(char* self, void* arg) {
    __ct__13CScreenSpriteFi(self, 1);
    *(void**)(self + 0x4C) = &lbl_802B3010;
    *(int*)(self + 0x50) = -1;
    *(int*)(self + 0x14) = 4;
    if (arg != 0) {
        Load__13CScreenSpriteFiPCc(self, 0, arg);
        *(int*)(self + 0x10) = 0;
    }

    *(float*)(self + 0x54) = -0.13f;
    *(float*)(self + 0x58) = 0.35f;
    *(float*)(self + 0x5C) = 0.13f;
    *(float*)(self + 0x60) = 0.35f;
    *(float*)(self + 0x64) = 0.2f;
    *(float*)(self + 0x68) = 1.0f;
    *(float*)(self + 0x6C) = 3.0f;
    *(float*)(self + 0x70) = 0.0f;
    *(int*)(self + 0x74) = 1;
    *(float*)(self + 0x78) = 0.0f;
    *(float*)(self + 0x7C) = 1.0f;
    *(float*)(self + 0x84) = 0.0f;
    *(int*)(self + 0x88) = 0;

    SetScale__13CScreenSpriteFff(self, 0.8f, 0.8f);

    char* game = (char*)_g_Game;
    char* a = *(char**)(game + 0xA4);
    char* b = *(char**)(a + 4);
    char* c = *(char**)(b + 4);
    *(float*)(self + 0x80) = Width__5CFontCFPCc(c, "3");

    SetPosition__13CScreenSpriteFff(self, *(float*)(self + 0x5C), *(float*)(self + 0x60));
    return self;
}
}
