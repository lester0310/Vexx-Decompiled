// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3BC0;
void __ct__10CLinkEventFv(void*);

void* __ct__28CLinkEventToCheckSavedHeartsFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &lbl_802B3BC0;
    return self;
}
}
