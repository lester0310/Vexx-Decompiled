// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3AD8;
void* fn_80057594(void*);

struct Base {
    char pad[0x10];
    void* vtable;
    int a;
    int b;
    int c;
};

void* fn_8015F928(Base* self) {
    fn_80057594(self);
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->vtable = &lbl_802B3AD8;
    return self;
}
}
