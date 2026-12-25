// Vexx (GJXP51)
// Symbol: AdvanceSlamAttackLandMode__Q26Bosses6CMummyFf

extern "C" {
extern const float lbl_8028160C;
extern const float lbl_80281608;

void ResetTargets__10CGeneralAiFv(void *self);

void AdvanceSlamAttackLandMode__Q26Bosses6CMummyFf(void *object) {
    char *self = (char *)object;
    void *physics = *(void **)(self + 0x144);
    float value = physics != 0
        ? *(float *)((char *)physics + 0x10)
        : lbl_8028160C;

    if (value > lbl_80281608) {
        char *vtable = *(char **)(self + 0x260);
        short offset = *(short *)(vtable + 0x3A0);
        typedef void (*Callback)(void *);
        Callback cb = *(Callback *)(vtable + 0x3A4);
        cb(self + offset);
        ResetTargets__10CGeneralAiFv(self);
    }

    if (*(unsigned char *)(self + 0x6C) != 0) {
        char *vtable = *(char **)(self + 0x260);
        short offset = *(short *)(vtable + 0x260);
        typedef void (*Callback)(void *, int);
        Callback cb = *(Callback *)(vtable + 0x264);
        cb(self + offset, 13);
    }
}
}
