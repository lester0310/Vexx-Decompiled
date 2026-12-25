// Vexx (GJXP51) - Span Area 1: fn_801634c0
extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern char __vt__23CVexxCountdownLinkEvent;
extern const float lbl_80276A60;
void* __ct__10CLinkEventFv(void*);
void* __ct__12CHistoryItemFv(void*);
void* __ct__10CSoundInfoFv(void*);

void* __ct__23CVexxCountdownLinkEventFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x3C) = m_EmptyData__Q25x_std6string;
    *(void**)(self + 0x28) = &__vt__23CVexxCountdownLinkEvent;
    __ct__12CHistoryItemFv(self + 0x48);
    *(void**)(self + 0x50) = m_EmptyData__Q25x_std6string;
    __ct__10CSoundInfoFv(self + 0x54);
    *(int*)(self + 0x2C) = 0;
    *(int*)(self + 0x30) = 1;
    *(int*)(self + 0x34) = 0;
    *(float*)(self + 0x38) = lbl_80276A60;
    *(int*)(self + 0x44) = 0;
    *(int*)(self + 0x40) = 1;
    return self;
}
}
