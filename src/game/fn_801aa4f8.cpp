// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B8968;
void fn_80208A08(void* self);

char* fn_801AA4F8(char* self) {
    fn_80208A08(self);
    *(void**)(self + 0x260) = &lbl_802B8968;
    return self;
}
}
