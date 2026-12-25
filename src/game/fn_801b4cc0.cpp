// Vexx (GJXP51)
typedef void (*VFn1)(void*, int);
struct VTableEntry1 {
    short delta;
    short dummy;
    VFn1 fn;
};

extern "C" {
extern const float lbl_80281EF8;
void DoSummonAttack__Q26Bosses6CSumo1Fv(char* self) {
    *(float*)(self + 0x664) = lbl_80281EF8;
    char* vtable = *(char**)(self + 0x260);
    VTableEntry1* entry = (VTableEntry1*)(vtable + 0x260);
    entry->fn(self + entry->delta, 31);
}
}
