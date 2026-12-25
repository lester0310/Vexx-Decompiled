// Vexx (GJXP51)
extern "C" {
extern void* __vt__4CSun;
void __ct__9CBackdropFPCcPCcPCc(void* self);
void Initialize__4CSunFv(void* self);

void* __ct__4CSunFPCcPCcPCc(char* self) {
    __ct__9CBackdropFPCcPCcPCc(self);
    *(void**)(self + 0x260) = &__vt__4CSun;
    Initialize__4CSunFv(self);
    return self;
}
}
