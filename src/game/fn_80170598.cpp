// NONMATCHING: 76/78 instructions (+8 bytes)
// BLOCKER: register-matrix
// NOTES: retail keeps this+0x3880 in r30; ours addresses from r31

// Vexx (GJXP51) - Span Area 1: fn_80170598
// Address: 0x80170598 - 0x801706D0 (size 0x138)

struct vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
void SetPosition__6CActorFRC7vector3(void* self, const vector3* pos);
void* fn_800D2ACC(void* self);

void fn_80170598(void* self) {
    char* s = (char*)self;
    char* p = *(char**)(s + 0xa90);
    if (((*(unsigned*)(p + 0x21c) | *(unsigned*)(p + 0x220)) & 0x400) == 0) {
        vector3 d;
        d.x = *(float*)(p + 0x48) - *(float*)(s + 0x3880);
        d.y = *(float*)(p + 0x4c) - *(float*)(s + 0x3884);
        d.z = *(float*)(p + 0x50) - *(float*)(s + 0x3888);
        vector3 v = *(vector3*)(s + 0x48);
        v.x += d.x;
        v.y += d.y;
        v.z += d.z;
        SetPosition__6CActorFRC7vector3(s, &v);
        char* q = *(char**)(s + 0xa90);
        *(vector3*)(s + 0x3880) = *(vector3*)(q + 0x48);
    }

    char* r = (char*)fn_800D2ACC(s);
    void* vt = *(void**)(r + 0x58);
    int (*fn)(void*) = (int (*)(void*))(*(void**)((char*)vt + 0x104));
    if (fn(r + *(short*)((char*)vt + 0x100)) != 0) {
        void* vt2 = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt2 + 0x264)))(
            s + *(short*)((char*)vt2 + 0x260), 80);
    }
}
}
