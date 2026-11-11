// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3C50;
extern void* m_EmptyData__Q25x_std6string;
void* fn_80059CCC(void*);

struct Base {
    char pad[0x28];
    void* vtable;
    int a;
    void* str;
};

void* fn_801639EC(Base* self) {
    fn_80059CCC(self);
    self->str = m_EmptyData__Q25x_std6string;
    self->vtable = &lbl_802B3C50;
    self->a = 0;
    return self;
}
}
