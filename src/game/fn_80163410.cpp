// Vexx (GJXP51)
extern "C" {
extern void* __vt__19CVexxTimerLinkEvent;
extern const float lbl_80276A5C;
void* __ct__10CLinkEventFv(void*);

struct Target {
    char pad[0x28];
    void* vtable;
    int b;
    int a;
    float c;
};

void* __ct__19CVexxTimerLinkEventFv(Target* self) {
    __ct__10CLinkEventFv(self);
    self->b = 0;
    self->vtable = &__vt__19CVexxTimerLinkEvent;
    self->a = 0;
    self->c = lbl_80276A5C;
    return self;
}
}
