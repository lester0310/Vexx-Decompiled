// Vexx (GJXP51) - Span Area 1: fn_80194af0
// Address: 0x80194AF0 - 0x80194B74 (size 0x84)
// Symbol: TestForGoingToPoleSit__13CPlayerObjectFv (TestForGoingToPoleSit__13CPlayerObjectFv)

extern "C" {
extern const float lbl_8027CD6C;
extern const float lbl_8027CD70;

int TestForGoingToPoleSit__13CPlayerObjectFv(char* self) {
    char* p = *(char**)(self + 0xA90);
    float limit = *(float*)(p + 0x98) * lbl_8027CD6C - lbl_8027CD70;
    if (!(*(float*)(self + 0xA9C) >= limit)) {
        return 0;
    }
    if (!(*(float*)(self + 0xAA8) >= limit)) {
        return 0;
    }

    typedef int (*VFn)(void*, int);
    struct Entry { short delta; short pad; VFn fn; };
    char* vtable = *(char**)(self + 0x260);
    Entry* entry = (Entry*)(vtable + 0x260);
    entry->fn(self + entry->delta, 76);
    return 1;
}
}
