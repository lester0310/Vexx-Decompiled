extern "C" {
extern char *m_EmptyData__Q25x_std6string;
extern void* lbl_802B24F0;
void Delete__Q25x_std6stringFv(void *object);
void fn_800F31B4(void*, int);

void fn_8015A008(void* self, int flags) {
    void* vt = &lbl_802B24F0;
    void* str = (char*)self + 0x340;
    char* empty = m_EmptyData__Q25x_std6string;
    *(void**)((char*)self + 0x260) = vt;
    if (*(char**)str != empty) {
        Delete__Q25x_std6stringFv(str);
    }
    fn_800F31B4(self, flags);
}
}
