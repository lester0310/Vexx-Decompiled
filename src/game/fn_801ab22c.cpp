// Vexx (GJXP51)
extern "C" {
extern void* __vt__4CSun;
void Initialize__4CSunFv(void* self);
void __dt__9CBackdropFv(void* self, int flags);

void __dt__4CSunFv(char* self, int flags) {
    *(void**)(self + 0x260) = &__vt__4CSun;
    Initialize__4CSunFv(self);
    __dt__9CBackdropFv(self, flags);
}
}
