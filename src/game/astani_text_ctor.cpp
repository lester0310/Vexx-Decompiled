extern "C" {
extern void* const _g_JinxedGame;
extern void* m_EmptyData__Q25x_std6string;
extern char __vt__22CAstaniTranslatingText;
extern char lbl_80274928[];
extern char lbl_80273DF8[];
extern char lbl_80273DDC[];
extern const float lbl_802750B0;

void __ct__7CWidgetFPCcPCcPCc(void*, const char*, int, int);
void reserve__Q25x_std6stringFUi(void*, unsigned int);
void* FindFontId__6CFontsCFPCc(void*, const char*);
void* Find__11CTextGroupsCFPCc(void*, const char*);

void* __ct__22CAstaniTranslatingTextPCc(char* self, const char* arg1) {
    __ct__7CWidgetFPCcPCcPCc(self, arg1, 0, 0);
    *(void**)(self + 0x340) = m_EmptyData__Q25x_std6string;
    *(void**)(self + 0x260) = &__vt__22CAstaniTranslatingText;
    char* game = (char*)_g_JinxedGame;
    reserve__Q25x_std6stringFUi(self + 0x340, 300);
    *(void**)(self + 0x344) = FindFontId__6CFontsCFPCc(*(void**)(game + 0xA4), lbl_80274928);
    *(void**)(self + 0x34C) = Find__11CTextGroupsCFPCc(*(void**)(game + 0xC4), lbl_80273DF8);
    *(void**)(self + 0x350) = Find__11CTextGroupsCFPCc(*(void**)(game + 0xC4), lbl_80273DDC);
    *(float*)(self + 0x348) = lbl_802750B0;
    return self;
}
}
