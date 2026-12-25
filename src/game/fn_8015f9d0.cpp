// Vexx (GJXP51)
extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern void* __vt__23CVexxCountdownLinkCause;
void* __ct__10CLinkCauseFv(void*);

void* __ct__23CVexxCountdownLinkCauseFv(char* self) {
    __ct__10CLinkCauseFv(self);
    *(void**)(self + 0x14) = m_EmptyData__Q25x_std6string;
    *(void**)(self + 0x10) = &__vt__23CVexxCountdownLinkCause;
    return self;
}
}
