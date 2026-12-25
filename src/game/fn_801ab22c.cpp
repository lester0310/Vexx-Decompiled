// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B9908;
void fn_801AB274(void* self);
void fn_80208A4C(void* self, int flags);

void __dt__4CSunFv(char* self, int flags) {
    *(void**)(self + 0x260) = &lbl_802B9908;
    fn_801AB274(self);
    fn_80208A4C(self, flags);
}
}
