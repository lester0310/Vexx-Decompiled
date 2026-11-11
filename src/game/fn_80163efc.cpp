// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3E90;
extern const float lbl_80276C78;
void* fn_80070F60(void*);

struct Base {
    char pad[0x2c];
    void* vtable;
    float val;
};

void* fn_80163EFC(Base* self) {
    fn_80070F60(self);
    void* vt = &lbl_802B3E90;
    const float* pf = &lbl_80276C78;
    self->vtable = vt;
    self->val = *pf;
    return self;
}
}
