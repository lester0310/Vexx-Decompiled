// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3C50;
extern void* m_EmptyData__Q25x_std6string;
void* __ct__10CLinkEventFv(void*);

struct Base {
    char pad[0x28];
    void* vtable;
    int a;
    void* str;
};

void* __ct__13CHudLinkEventFv(Base* self) {
    __ct__10CLinkEventFv(self);
    self->str = m_EmptyData__Q25x_std6string;
    self->vtable = &lbl_802B3C50;
    self->a = 0;
    return self;
}
}
