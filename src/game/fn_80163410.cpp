// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3D40;
extern const float lbl_80276A5C;
void* fn_80059CCC(void*);

struct Target {
    char pad[0x28];
    void* vtable;
    int b;
    int a;
    float c;
};

void* fn_80163410(Target* self) {
    fn_80059CCC(self);
    self->b = 0;
    self->vtable = &lbl_802B3D40;
    self->a = 0;
    self->c = lbl_80276A5C;
    return self;
}
}
