// Vexx (GJXP51)
extern "C" {
extern void* __vt__28CLinkEventToApplyJinxImpulse;
void __ct__10CLinkEventFv(void*);

void* __ct__28CLinkEventToApplyJinxImpulseFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &__vt__28CLinkEventToApplyJinxImpulse;
    return self;
}
}
