// Vexx (GJXP51)
extern "C" {
extern void* __vt__33CLinkEventToLockoutJinxAirControl;
extern const float lbl_80276A54;
void __ct__10CLinkEventFv(void*);

void* __ct__33CLinkEventToLockoutJinxAirControlFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &__vt__33CLinkEventToLockoutJinxAirControl;
    *(float*)(self + 0x2c) = lbl_80276A54;
    return self;
}
}
