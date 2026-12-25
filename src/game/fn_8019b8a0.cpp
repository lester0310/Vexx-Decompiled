// Vexx (GJXP51)
extern "C" {
void SetState__13CStateMachineFPQ213CStateMachine6CState(char* self, char* new_item) {
    char* old_item = *(char**)(self + 0x26c);
    if (old_item != 0) {
        typedef void (*VFn)(void*, void*);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)old_item;
        VTableEntry* entry = (VTableEntry*)(vtable + 0x20);
        entry->fn(old_item + entry->delta, self);
    }
    *(void**)(self + 0x270) = *(void**)(self + 0x26c);
    *(void**)(self + 0x26c) = new_item;
    typedef void (*VFn2)(void*, void*);
    struct VTableEntry { short delta; short dummy; VFn2 fn; };
    char* vtable2 = *(char**)new_item;
    VTableEntry* entry2 = (VTableEntry*)(vtable2 + 0x10);
    entry2->fn(new_item + entry2->delta, self);
}
}
