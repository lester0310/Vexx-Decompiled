// Vexx (GJXP51)
extern "C" {
extern void* __vt__19CHitByCreatureCause;
void* __ct__10CLinkCauseFv(void*);

struct Base {
    char pad[0x10];
    void* vtable;
    int a;
    int b;
    int c;
};

void* __ct__19CHitByCreatureCauseFv(Base* self) {
    __ct__10CLinkCauseFv(self);
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->vtable = &__vt__19CHitByCreatureCause;
    return self;
}
}
