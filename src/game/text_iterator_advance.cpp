// Vexx (GJXP51) - text_iterator_advance
// Address: 0x801A0C3C - 0x801A0D74 (size 0x138)
//
// Matching notes (sibling of text_iterator_format):
// - The float constants are read into locals first (one per store, in the
//   retail load order) and stored afterwards in a separate order. Decoupling
//   the two orders was needed: with direct `*(p) = lbl` stores the 0x294 and
//   0x2a0 stores tie in sched2 and fall back to sched1 luid order; a
//   single-list statement-order hill-climb stalled at 76/78 because moving
//   the 0x2a0 store also reshuffled the FPR allocation. Both orders here
//   were found by a two-list (loads, stores) hill-climb.
// - 0x44/0x26c/0x270 are written through a struct (MEM_IN_STRUCT_P) and the
//   repeated dead `width` store is kept, exactly as in text_iterator_format,
//   so the _g_Game load is scheduled ahead of the `addi r4` and
//   lbl_8027DE54 gets f0/r11.

struct TextIteratorFields {
    char pad0[0x44];
    unsigned flags;
    char pad48[0x26c - 0x48];
    float width;
    float height;
};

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
extern void* m_EnglishFontId__19CTextMessageHandler;
extern float m_MaximumTextWidth__19CTextMessageHandler;

extern char lbl_80274928;
extern char lbl_80274948;
extern char __vt__19CTextMessageHandler;

void __ct__6CActorFv_800BA1C4(void* self);
void SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(void* self);
void SetRenderOrder__6CActorFSc(void* self, int value);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);
void* Add__6CFontsFPCc(void* obj, void* arg);

void* fn_801A0C3C(void* self) {
    char* s = (char*)self;
    void* mgr;
    float w;
    __ct__6CActorFv_800BA1C4(s);

    float f288 = lbl_8027DE38;
    float f284 = lbl_8027DE3C;
    float f28c = lbl_8027DE40;
    float f290 = lbl_8027DE44;
    float f294 = lbl_8027DE48;
    float f298 = lbl_8027DE4C;
    float f280 = lbl_8027DE38;
    float f29c = lbl_8027DE50;
    float f2a8 = lbl_8027DE50;
    float f2a4 = lbl_8027DE50;
    *(void**)(s + 0x260) = &__vt__19CTextMessageHandler;
    *(int*)(s + 0x27c) = 0;
    *(int*)(s + 0x2a0) = 0;
    *(float*)(s + 0x284) = f284;
    *(float*)(s + 0x280) = f280;
    *(float*)(s + 0x288) = f288;
    *(float*)(s + 0x29c) = f29c;
    *(float*)(s + 0x28c) = f28c;
    *(float*)(s + 0x290) = f290;
    *(float*)(s + 0x294) = f294;
    *(float*)(s + 0x2a4) = f2a4;
    *(float*)(s + 0x298) = f298;
    *(float*)(s + 0x2a8) = f2a8;

    SetJoystickDoesNotNeedRestored__19CTextMessageHandlerFv(s);
    SetRenderOrder__6CActorFSc(s, 115);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(s, 0x80000);

    TextIteratorFields* f = (TextIteratorFields*)s;
    w = lbl_8027DE54;
    f->width = w;
    f->height = lbl_8027DE58;
    f->width = w;
    f->flags |= 0x2000;
    mgr = *(void**)((char*)_g_Game + 0xa4);
    m_MaximumTextWidth__19CTextMessageHandler = w;
    lbl_8032084C = lbl_8027DE58;
    lbl_80320850 = Add__6CFontsFPCc(mgr, &lbl_80274928);
    m_EnglishFontId__19CTextMessageHandler = Add__6CFontsFPCc(*(void**)((char*)_g_Game + 0xa4), &lbl_80274948);
    return s;
}
}
