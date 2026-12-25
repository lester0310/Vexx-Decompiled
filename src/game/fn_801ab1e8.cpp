// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B9908;
void __ct__9CBackdropFPCcPCcPCc(void* self);
void Initialize__4CSunFv(void* self);

void* __ct__4CSunFPCcPCcPCc(char* self) {
    __ct__9CBackdropFPCcPCcPCc(self);
    *(void**)(self + 0x260) = &lbl_802B9908;
    Initialize__4CSunFv(self);
    return self;
}
}
