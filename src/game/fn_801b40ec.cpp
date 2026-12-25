// Vexx (GJXP51)
typedef void (*VFn1)(void*, int);
struct VTableEntry1 {
    short delta;
    short dummy;
    VFn1 fn;
};

extern "C" {
void AdvanceFlinchMode__Q26Bosses5CSumoFf(char* self) {
    if (*(unsigned char*)(self + 0x6C) != 0) {
        char* vtable = *(char**)(self + 0x260);
        VTableEntry1* entry = (VTableEntry1*)(vtable + 0x260);
        entry->fn(self + entry->delta, 4);
    }
}
}
