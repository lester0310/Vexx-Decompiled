extern "C" {
extern const float lbl_8027CEF8;
extern const float lbl_8027CEFC;

void HandleNudge__6CActorFUif(void*, int);

typedef void (*VFn)(void*, int);
struct Entry { short delta; short pad; VFn fn; };

void HandleNudge__13CPlayerObjectFUif(char* self, int flags, float f) {
    char stack_pad[6];
    (void)stack_pad;
    HandleNudge__6CActorFUif(self, flags);

    char* vtable;
    int mode;
    if (flags & 1) {
        vtable = *(char**)(self + 0x260);
        mode = 100;
    } else if (flags & 2) {
        vtable = *(char**)(self + 0x260);
        mode = 101;
    } else {
        return;
    }
    Entry* entry = (Entry*)(vtable + 0x260);
    entry->fn(self + entry->delta, mode);

    *(float*)(self + 0xb00) = f;
    const float* pA = &lbl_8027CEF8;
    float val = *pA;
    if (f == val) val = lbl_8027CEFC;
    *(float*)(self + 0xafc) = val;
    char* r9 = *(char**)(self + 0x58);
    *(int*)(self + 0xb04) = *(int*)(r9 + 0x188);
}
}
