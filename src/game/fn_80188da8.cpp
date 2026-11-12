// NONMATCHING: 72/79 instructions (+28 bytes)
// BLOCKER: register-matrix
// NOTES: switch tree loses retail cmpw+cmplw pairs

// Vexx (GJXP51) - Span Area 1: fn_80188da8
// Address: 0x80188DA8 - 0x80188EE4 (size 0x13C)
// Symbol: fn_80188DA8 (fn_80188DA8)

extern "C" {
extern const float lbl_8027C2F8;
extern const float lbl_8027C2FC;

void AddPhysics__6CActorFv(void* self);
void fn_800D5944(void* self, int id);

void fn_80188DA8(void* self) {
    char* p = static_cast<char*>(self);

    if (*(int*)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* physics = *(char**)(p + 0x114);
    int* src = reinterpret_cast<int*>(p + 0x35A0);
    int s0 = src[0];
    int s1 = src[1];
    int s2 = src[2];
    int* dst = reinterpret_cast<int*>(physics + 0x1C);
    dst[0] = s0;
    dst[2] = s2;
    dst[1] = s1;

    *(int*)(p + 0x37F8) = 0;
    *(float*)(p + 0xFB4) = lbl_8027C2F8;
    *(float*)(p + 0x3800) = lbl_8027C2FC;

    switch (*(int*)(p + 0x35AC)) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
    case 0x80000:
        fn_800D5944(self, 164);
        break;
    case 0x10000:
    case 0x90000:
        fn_800D5944(self, 167);
        break;
    case 0x20000:
    case 0xA0000:
        fn_800D5944(self, 170);
        break;
    }
}
}
