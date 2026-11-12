// NONMATCHING: 41/77 instructions (+144 bytes)
// BLOCKER: register-matrix
// NOTES: 12-float initialiser store order

// Vexx (GJXP51) - text_iterator_format
// Address: 0x801A0E30 - 0x801A0F64 (size 0x134)

extern "C" {
extern void* _g_Game;

extern const float lbl_8027DE5C;
extern const float lbl_8027DE60;
extern const float lbl_8027DE64;
extern const float lbl_8027DE68;
extern const float lbl_8027DE6C;
extern const float lbl_8027DE70;
extern const float lbl_8027DE74;
extern const float lbl_8027DE78;
extern const float lbl_8027DE7C;

extern float lbl_8032084C;
extern void* lbl_80320850;
extern void* lbl_80320854;
extern float m_MaximumTextWidth__19CTextMessageHandler;

extern char lbl_80274928;
extern char lbl_80274948;

void fn_801A0D74(void* self);
void SetActive__6CActorFi(void* self, int value);
void fn_801A2EF8(void* self);
void fn_800D6450(void* self, int value);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);
void* fn_80124384(void* obj, void* arg);

void fn_801A0E30(void* self) {
    char* s = (char*)self;
    fn_801A0D74(s);
    SetActive__6CActorFi(s, 1);

    *(float*)(s + 0x288) = lbl_8027DE5C;
    *(float*)(s + 0x28c) = lbl_8027DE64;
    *(float*)(s + 0x290) = lbl_8027DE68;
    *(float*)(s + 0x294) = lbl_8027DE6C;
    *(float*)(s + 0x298) = lbl_8027DE70;
    *(float*)(s + 0x280) = lbl_8027DE5C;
    *(int*)(s + 0x2a0) = 0;
    *(float*)(s + 0x284) = lbl_8027DE60;
    *(float*)(s + 0x2a8) = lbl_8027DE74;
    *(int*)(s + 0x27c) = 0;
    *(float*)(s + 0x29c) = lbl_8027DE74;
    *(float*)(s + 0x2a4) = lbl_8027DE74;

    fn_801A2EF8(s);
    fn_800D6450(s, 115);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(s, 0x80000);

    *(unsigned*)(s + 0x44) |= 0x2000;
    *(float*)(s + 0x26c) = lbl_8027DE78;
    *(float*)(s + 0x270) = lbl_8027DE7C;
    lbl_8032084C = lbl_8027DE7C;
    m_MaximumTextWidth__19CTextMessageHandler = lbl_8027DE78;
    lbl_80320850 = fn_80124384(*(void**)((char*)_g_Game + 0xa4), &lbl_80274928);
    lbl_80320854 = fn_80124384(*(void**)((char*)_g_Game + 0xa4), &lbl_80274948);
}
}
