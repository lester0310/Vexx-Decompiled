// Vexx (GJXP51)
extern "C" {
struct Container {
    int size;
    char* array;
};

void fn_8019B83C(char* self, int index, void* val) {
    Container* c = (Container*)(self + 0x274);
    int offset = index << 2;
    char* item = *(char**)(c->array + offset);
    if (item != 0) {
        typedef void (*VFn)(void*, int);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)item;
        VTableEntry* entry = (VTableEntry*)(vtable + 0x8);
        entry->fn(item + entry->delta, 3);
    }
    *(char**)(c->array + offset) = (char*)val;
}
}
