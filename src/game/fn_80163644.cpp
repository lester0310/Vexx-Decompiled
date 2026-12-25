// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3D10;
void* __ct__10CLinkEventFv(void*);

struct Base {
    char pad[0x28];
    void* vtable;
    int b;
    int a;
};

void* __ct__24CVexxConstraintLinkEventFv(Base* self) {
    __ct__10CLinkEventFv(self);
    self->b = 0;
    self->vtable = &lbl_802B3D10;
    self->a = 0;
    return self;
}
}
