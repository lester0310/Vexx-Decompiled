// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3DD0;
extern const float lbl_80276A54;
void __ct__10CLinkEventFv(void*);

void* __ct__33CLinkEventToLockoutJinxAirControlFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &lbl_802B3DD0;
    *(float*)(self + 0x2c) = lbl_80276A54;
    return self;
}
}
