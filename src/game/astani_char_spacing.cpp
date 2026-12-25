extern "C" {
extern char *m_EmptyData__Q25x_std6string;
extern void* lbl_802B24F0;
void Delete__Q25x_std6stringFv(void *object);
void __dt__7CWidgetFv(void*, int);

void fn_8015A008(void* self, int flags) {
    void* vt = &lbl_802B24F0;
    void* str = (char*)self + 0x340;
    char* empty = m_EmptyData__Q25x_std6string;
    *(void**)((char*)self + 0x260) = vt;
    if (*(char**)str != empty) {
        Delete__Q25x_std6stringFv(str);
    }
    __dt__7CWidgetFv(self, flags);
}
}
