// Vexx (GJXP51)
extern "C" {
extern void* __vt__21CRespawnGameLinkEvent;
extern void* m_EmptyData__Q25x_std6string;
void* __ct__10CLinkEventFv(void*);

struct Target {
    char pad[0x28];
    void* vtable;
    int a;
    void* s2;
    void* s1;
};

void* __ct__21CRespawnGameLinkEventFv(Target* self) {
    __ct__10CLinkEventFv(self);
    self->vtable = &__vt__21CRespawnGameLinkEvent;
    self->s2 = m_EmptyData__Q25x_std6string;
    self->s1 = m_EmptyData__Q25x_std6string;
    self->a = 0;
    return self;
}
}
