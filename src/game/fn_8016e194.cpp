// NONMATCHING: 72/77 instructions (+20 bytes)
// BLOCKER: frame-size
// NOTES: frame 64 vs 56, same saved set; mfcr/rlwinm bool idiom

// Vexx (GJXP51) - Span Area 1: fn_8016e194
// Address: 0x8016E194 - 0x8016E2C8 (size 0x134)
// Symbol: fn_8016E194 (fn_8016E194)

struct vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern const float lbl_8027A188;

void AddPhysics__6CActorFv(void*);
void ForwardInWorld__6CActorCFv(vector3* out, const void* self);
void fn_8016A638(void*);
void fn_8017A108(void*, float);

void fn_8016E194(void* self) {
    char* p = (char*)self;

    if (*(void**)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* physics = *(char**)(p + 0x114);
    vector3 forward;
    ForwardInWorld__6CActorCFv(&forward, self);

    float* position = (float*)(physics + 0x1C);
    float offset = *(float*)(p + 0x2BC)
        - (position[0] * forward.x + position[1] * forward.y + position[2] * forward.z);

    vector3 delta;
    delta.x = forward.x * offset;
    delta.y = forward.y * offset;
    delta.z = forward.z * offset;

    position[0] += delta.x;
    position[1] += delta.y;
    position[2] += delta.z;

    if (*(void**)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    physics = *(char**)(p + 0x114);
    *(float*)(physics + 0x20) = *(float*)(p + 0x2B8);
    *(int*)(p + 0xA6C) = 13;

    float zero = lbl_8027A188;
    if (*(float*)(p + 0x5A4) != zero || *(float*)(p + 0x5A8) != zero) {
        fn_8016A638(self);
        fn_8017A108(self, zero);
    }
}
}
