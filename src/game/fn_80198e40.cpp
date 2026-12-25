// Vexx (GJXP51) - Span Area 1: fn_80198e40
// Address: 0x80198E40 - 0x80198EB4 (size 0x74)
// Symbol: ClimbLeapAnticipateAdvance__13CPlayerObjectFR6CActorf (fn_80198e40)

extern "C" {
extern const float lbl_8027CF84;
void* Mesh__6CActorFv(void*);

void ClimbLeapAnticipateAdvance__13CPlayerObjectFR6CActorf(char* self) {
    char* r = (char*)Mesh__6CActorFv(self);
    char* vt = *(char**)(r + 0x58);
    short delta = *(short*)(vt + 0x100);
    typedef int (*VFn)(void*);
    VFn fn = *(VFn*)(vt + 0x104);
    if (fn(r + delta) != 0) {
        float f = lbl_8027CF84;
        *(float*)(self + 0x894) = f;
        char* vt2 = *(char**)(self + 0x260);
        short delta2 = *(short*)(vt2 + 0x260);
        typedef void (*VFn2)(void*, int);
        VFn2 fn2 = *(VFn2*)(vt2 + 0x264);
        fn2(self + delta2, 0x30);
    }
}
}
