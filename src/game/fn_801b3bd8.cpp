// Vexx (GJXP51)
typedef void (*VFn1)(void*, int);
struct VTableEntry1 {
    short delta;
    short dummy;
    VFn1 fn;
};

extern "C" {
void EnterPatrolMode__Q26Bosses5CSumoFv(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry1* entry = (VTableEntry1*)(vtable + 0x498);
    entry->fn((char*)self + entry->delta, 0);
}
}
