// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3B60;
void fn_80059CCC(void*);

void* fn_80163D90(char* self) {
    fn_80059CCC(self);
    *(void**)(self + 0x28) = &lbl_802B3B60;
    return self;
}
}
