// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3DD0;
extern const float lbl_80276A54;
void fn_80059CCC(void*);

void* fn_8016312C(char* self) {
    fn_80059CCC(self);
    *(void**)(self + 0x28) = &lbl_802B3DD0;
    *(float*)(self + 0x2c) = lbl_80276A54;
    return self;
}
}
