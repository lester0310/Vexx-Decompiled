// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B8968;
void __ct__9CBackdropFPCcPCcPCc(void* self);

char* fn_801AA4F8(char* self) {
    __ct__9CBackdropFPCcPCcPCc(self);
    *(void**)(self + 0x260) = &lbl_802B8968;
    return self;
}
}
