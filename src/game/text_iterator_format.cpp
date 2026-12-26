// Vexx (GJXP51) - text_iterator_format
// Address: 0x801A0E30 - 0x801A0F64 (size 0x134)
//
// Matching notes:
// - The 12-float initialiser order is the retail store order found by a
//   store-order hill-climb (it fixes the sched1 load order and FPR/GPR picks).
// - 0x44/0x26c/0x270 are written through a struct (COMPONENT_REF ->
//   MEM_IN_STRUCT_P), so the fixed-scalar _g_Game load no longer depends on
//   the float stores (fixed_scalar_and_varying_struct_p) and sched2 issues it
//   ahead of the `addi r4`.
// - The repeated `w` store is dead (removed by flow) but keeps the 0x26c
//   value's pseudo born first, giving lbl_8027DE78 f0/r11 and the retail
//   lis/lfs order.

struct TextIteratorFields {
    char pad0[0x44];
    unsigned flags;
    char pad48[0x26c - 0x48];
    float width;
    float height;
};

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
extern void* m_EnglishFontId__19CTextMessageHandler;
extern float m_MaximumTextWidth__19CTextMessageHandler;

extern char lbl_80274928;
extern char lbl_80274948;

void fn_801A0D74(void* self);
void SetActive__6CActorFi(void* self, int value);
void SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(void* self);
void SetRenderOrder__6CActorFSc(void* self, int value);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);
void* Add__6CFontsFPCc(void* obj, void* arg);

void fn_801A0E30(void* self) {
    char* s = (char*)self;
    void* mgr;
    float w;
    fn_801A0D74(s);
    SetActive__6CActorFi(s, 1);

    *(float*)(s + 0x280) = lbl_8027DE5C;
    *(int*)(s + 0x27c) = 0;
    *(int*)(s + 0x2a0) = 0;
    *(float*)(s + 0x284) = lbl_8027DE60;
    *(float*)(s + 0x288) = lbl_8027DE5C;
    *(float*)(s + 0x29c) = lbl_8027DE74;
    *(float*)(s + 0x28c) = lbl_8027DE64;
    *(float*)(s + 0x290) = lbl_8027DE68;
    *(float*)(s + 0x2a4) = lbl_8027DE74;
    *(float*)(s + 0x294) = lbl_8027DE6C;
    *(float*)(s + 0x298) = lbl_8027DE70;
    *(float*)(s + 0x2a8) = lbl_8027DE74;

    SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(s);
    SetRenderOrder__6CActorFSc(s, 115);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(s, 0x80000);

    TextIteratorFields* f = (TextIteratorFields*)s;
    w = lbl_8027DE78;
    f->width = w;
    f->height = lbl_8027DE7C;
    f->width = w;
    f->flags |= 0x2000;
    mgr = *(void**)((char*)_g_Game + 0xa4);
    m_MaximumTextWidth__19CTextMessageHandler = w;
    lbl_8032084C = lbl_8027DE7C;
    lbl_80320850 = Add__6CFontsFPCc(mgr, &lbl_80274928);
    m_EnglishFontId__19CTextMessageHandler = Add__6CFontsFPCc(*(void**)((char*)_g_Game + 0xa4), &lbl_80274948);
}
}
