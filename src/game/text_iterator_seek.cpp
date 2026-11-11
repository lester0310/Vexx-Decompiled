// Vexx (GJXP51) - Span Area 1: text_iterator_seek
// Address: 0x801A0D74 - 0x801A0E2C (size 0xB8)
// Symbol: fn_801A0D74

extern "C" {
extern void* m_Messages__19CTextMessageHandler;
void* fn_80253484(void*, void*);

void fn_801A0D74(void* self) {
    if (m_Messages__19CTextMessageHandler != 0) {
        char* h = (char*)m_Messages__19CTextMessageHandler;
        int n = (int)(*(char**)(h + 8) - *(char**)(h + 4)) >> 2;
        for (int i = n; i != 0; i--) {
            int idx = i - 1;
            char** p = *(char***)((char*)m_Messages__19CTextMessageHandler + 4) + idx;
            char* msg = *p;
            if (*(int*)((char*)self + 0x58) == *(int*)(msg + 0x58)) {
                if (msg != 0) {
                    char* vtbl = *(char**)(msg + 0x260);
                    short delta = *(short*)(vtbl + 0x2D8);
                    void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 0x2DC);
                    fn(msg + delta, 3);
                }
                fn_80253484(m_Messages__19CTextMessageHandler,
                            *(char***)((char*)m_Messages__19CTextMessageHandler + 4) + (i - 1));
            }
        }
    }
}
}
