typedef int (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
int IsAbleToLeaveStunModeToEnter__Q26Bosses5CSumoCFi(char* self, int type) {
    int res = 0;
    do {
        if (type == 0x19) {
            res = 1;
            break;
        }
        char* vtable = *(char**)(self + 0x260);
        VTableEntry* entry = (VTableEntry*)(vtable + 0x6b0);
        if (entry->fn(self + entry->delta)) {
            res = 1;
        }
    } while (0);
    return res;
}
}
