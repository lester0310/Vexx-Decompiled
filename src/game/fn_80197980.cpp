// Vexx (GJXP51)
typedef void (*VFn1)(void*, int);
struct VTableEntry1 {
    short delta;
    short dummy;
    VFn1 fn;
};

extern "C" {
int AttemptToHandleSwanDive__13CPlayerObjectFv(char* self) {
    char* vtable = *(char**)(self + 0x260);
    VTableEntry1* entry = (VTableEntry1*)(vtable + 0x260);
    entry->fn(self + entry->delta, 92);
    return 1;
}
}
