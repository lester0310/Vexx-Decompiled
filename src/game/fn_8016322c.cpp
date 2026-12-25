// Vexx (GJXP51)
extern "C" {
extern void* __vt__26CJinxNotificationLinkEvent;
void __ct__10CLinkEventFv(void*);

void* __ct__26CJinxNotificationLinkEventFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(int*)(self + 0x2c) = 0;
    *(void**)(self + 0x28) = &__vt__26CJinxNotificationLinkEvent;
    return self;
}
}
