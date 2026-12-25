// Vexx (GJXP51)
extern "C" {
extern void* __vt__29CVexxMessageStateChangedCause;
void __ct__10CLinkCauseFv(void*);

void* __ct__29CVexxMessageStateChangedCauseFv(char* self) {
    __ct__10CLinkCauseFv(self);
    *(void**)(self + 0x10) = &__vt__29CVexxMessageStateChangedCause;
    return self;
}
}
