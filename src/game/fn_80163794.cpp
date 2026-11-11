// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3CE0;
void fn_80059CCC(void*);

void* fn_80163794(char* self) {
    fn_80059CCC(self);
    *(int*)(self + 0x2c) = 0;
    *(void**)(self + 0x28) = &lbl_802B3CE0;
    return self;
}
}
