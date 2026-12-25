extern "C" {
extern void *_g_Game;
extern const char lbl_80275048[];
void *__opP6CActor__Ct8safe_ptr1Z6CActor(const void *);
void LogWarning__5CGameFPCce(void *, const char *, ...);

void PrepareTextId__22CAstaniTranslatingTextFv(char *self) {
    char *sub = *(char **)(self + 0x208);
    void *actor = sub ? __opP6CActor__Ct8safe_ptr1Z6CActor(sub + 0x24) : 0;
    if (!actor) {
        LogWarning__5CGameFPCce(_g_Game, lbl_80275048);
    }
}
}
