// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3E30;
void fn_80059CCC(void*);

void* fn_8016301C(char* self) {
    fn_80059CCC(self);
    *(void**)(self + 0x28) = &lbl_802B3E30;
    return self;
}
}
