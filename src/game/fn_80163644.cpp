// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3D10;
void* fn_80059CCC(void*);

struct Base {
    char pad[0x28];
    void* vtable;
    int b;
    int a;
};

void* fn_80163644(Base* self) {
    fn_80059CCC(self);
    self->b = 0;
    self->vtable = &lbl_802B3D10;
    self->a = 0;
    return self;
}
}
