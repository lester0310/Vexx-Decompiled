// Vexx (GJXP51)
typedef void (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
void EnterEdgeGrabMode__Q26Bosses6CSumo2Fv(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x6B8);
    entry->fn((char*)self + entry->delta);
}
}
