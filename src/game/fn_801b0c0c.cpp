// Vexx (GJXP51)
typedef void (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
void AdvanceDieMode__Q26Bosses10CMummyBallFf(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x1B8);
    entry->fn((char*)self + entry->delta);
}
}
