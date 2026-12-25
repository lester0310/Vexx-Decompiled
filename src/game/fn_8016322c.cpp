// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3DA0;
void __ct__10CLinkEventFv(void*);

void* __ct__26CJinxNotificationLinkEventFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(int*)(self + 0x2c) = 0;
    *(void**)(self + 0x28) = &lbl_802B3DA0;
    return self;
}
}
