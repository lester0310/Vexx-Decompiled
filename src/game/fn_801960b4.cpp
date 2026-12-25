// Vexx (GJXP51)
typedef void (*VFn1)(void*, int);
struct VTableEntry1 {
    short delta;
    short dummy;
    VFn1 fn;
};

extern "C" {
void LoseGlidePowerupAdvance__13CPlayerObjectFR6CActorf(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry1* entry = (VTableEntry1*)(vtable + 0x260);
    entry->fn((char*)self + entry->delta, 1);
}
}
