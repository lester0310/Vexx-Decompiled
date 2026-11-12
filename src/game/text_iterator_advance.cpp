// NONMATCHING: 41/78 instructions (+148 bytes)
// BLOCKER: register-matrix
// NOTES: 12-float initialiser store order

// Vexx (GJXP51) - text_iterator_advance
// Address: 0x801A0C3C - 0x801A0D74 (size 0x138)

extern "C" {
extern void* _g_Game;

extern const float lbl_8027DE38;
extern const float lbl_8027DE3C;
extern const float lbl_8027DE40;
extern const float lbl_8027DE44;
extern const float lbl_8027DE48;
extern const float lbl_8027DE4C;
extern const float lbl_8027DE50;
extern const float lbl_8027DE54;
extern const float lbl_8027DE58;

extern float lbl_8032084C;
extern void* lbl_80320850;
extern void* lbl_80320854;
extern float m_MaximumTextWidth__19CTextMessageHandler;

extern char lbl_80274928;
extern char lbl_80274948;
extern char lbl_802B7CF0;

void __ct__6CActorFv_800BA1C4(void* self);
void fn_801A2EF8(void* self);
void fn_800D6450(void* self, int value);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);
void* fn_80124384(void* obj, void* arg);

void* fn_801A0C3C(void* self) {
    char* s = (char*)self;
    __ct__6CActorFv_800BA1C4(s);

    *(float*)(s + 0x284) = lbl_8027DE3C;
    *(float*)(s + 0x288) = lbl_8027DE38;
    *(float*)(s + 0x28c) = lbl_8027DE40;
    *(float*)(s + 0x290) = lbl_8027DE44;
    *(float*)(s + 0x298) = lbl_8027DE4C;
    *(float*)(s + 0x280) = lbl_8027DE38;
    *(void**)(s + 0x260) = &lbl_802B7CF0;
    *(int*)(s + 0x2a0) = 0;
    *(float*)(s + 0x294) = lbl_8027DE48;
    *(float*)(s + 0x2a8) = lbl_8027DE50;
    *(int*)(s + 0x27c) = 0;
    *(float*)(s + 0x29c) = lbl_8027DE50;
    *(float*)(s + 0x2a4) = lbl_8027DE50;

    fn_801A2EF8(s);
    fn_800D6450(s, 115);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(s, 0x80000);

    *(unsigned*)(s + 0x44) |= 0x2000;
    *(float*)(s + 0x26c) = lbl_8027DE54;
    *(float*)(s + 0x270) = lbl_8027DE58;
    lbl_8032084C = lbl_8027DE58;
    m_MaximumTextWidth__19CTextMessageHandler = lbl_8027DE54;
    lbl_80320850 = fn_80124384(*(void**)((char*)_g_Game + 0xa4), &lbl_80274928);
    lbl_80320854 = fn_80124384(*(void**)((char*)_g_Game + 0xa4), &lbl_80274948);
    return s;
}
}
