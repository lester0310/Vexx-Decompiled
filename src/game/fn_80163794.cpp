// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3CE0;
void __ct__10CLinkEventFv(void*);

void* __ct__22CVexxFeaturesLinkEventFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(int*)(self + 0x2c) = 0;
    *(void**)(self + 0x28) = &lbl_802B3CE0;
    return self;
}
}
