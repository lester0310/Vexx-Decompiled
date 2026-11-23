extern "C" {
extern const float lbl_8027CEF8;
extern const float lbl_8027CEFC;

void fn_800D3878(void*);

void fn_80197CD8(char* self, int flags, float f) {
    char stack_pad[6];
    (void)stack_pad;
    fn_800D3878(self);

    int mode = 0;
    if (flags & 1) {
        mode = 100;
    } else if (flags & 2) {
        mode = 101;
    }

    if (mode != 0) {
        typedef void (*VFn)(void*, int);
        struct Entry { short delta; short pad; VFn fn; };
        char* vtable = *(char**)(self + 0x260);
        Entry* entry = (Entry*)(vtable + 0x260);
        entry->fn(self + entry->delta, mode);

        *(float*)(self + 0xb00) = f;
        float val = lbl_8027CEF8;
        if (f == val) {
            val = lbl_8027CEFC;
        }
        *(float*)(self + 0xafc) = val;
        char* r9 = *(char**)(self + 0x58);
        *(int*)(self + 0xb04) = *(int*)(r9 + 0x188);
    }
}
}
