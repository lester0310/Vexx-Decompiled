// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3C20;
void __ct__10CLinkEventFv(void*);

void* fn_80163A98(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &lbl_802B3C20;
    return self;
}
}
