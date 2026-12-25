// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3A48;
void __ct__10CLinkCauseFv(void*);

void* __ct__19CVexxKilledCreatureFv(char* self) {
    __ct__10CLinkCauseFv(self);
    *(void**)(self + 0x10) = &lbl_802B3A48;
    return self;
}
}
