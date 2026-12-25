// Vexx (GJXP51)
extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern void* __vt__17CCommandLinkEvent;
void* __ct__10CLinkEventFv(void*);

void* __ct__17CCommandLinkEventFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x30) = m_EmptyData__Q25x_std6string;
    *(void**)(self + 0x28) = &__vt__17CCommandLinkEvent;
    return self;
}
}
