// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B8008;
void fn_801AA4F8(void* self);
void fn_801AA404(void* self);

void* fn_801AA3C0(char* self) {
    fn_801AA4F8(self);
    *(void**)(self + 0x260) = &lbl_802B8008;
    fn_801AA404(self);
    return self;
}
}
