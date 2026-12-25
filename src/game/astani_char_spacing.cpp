extern "C" {
extern char *m_EmptyData__Q25x_std6string;
extern void* __vt__22CAstaniTranslatingText;
void Delete__Q25x_std6stringFv(void *object);
void __dt__7CWidgetFv(void*, int);

void __dt__22CAstaniTranslatingTextFv(void* self, int flags) {
    void* vt = &__vt__22CAstaniTranslatingText;
    void* str = (char*)self + 0x340;
    char* empty = m_EmptyData__Q25x_std6string;
    *(void**)((char*)self + 0x260) = vt;
    if (*(char**)str != empty) {
        Delete__Q25x_std6stringFv(str);
    }
    __dt__7CWidgetFv(self, flags);
}
}
