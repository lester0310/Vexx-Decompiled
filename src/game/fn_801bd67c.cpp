// Vexx (GJXP51)
typedef void (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
void fn_801BD67C(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x6E0);
    entry->fn((char*)self + entry->delta);
}
}
