// Vexx (GJXP51) - Span Area 1: fn_801704b4
// Address: 0x801704B4 - 0x80170598 (size 0xE4)
// Symbol: PoleClimbSetup__13CPlayerObjectFR6CActor (PoleClimbSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern const float lbl_8027A270;
extern const float lbl_8027A274;
extern const float lbl_8027A278;

void AddPhysics__6CActorFv(void* self);
void* Mesh__6CActorFv(void* self);

void PoleClimbSetup__13CPlayerObjectFR6CActor(void* self) {
    char* p = static_cast<char*>(self);
    if (*reinterpret_cast<void**>(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    float c = lbl_8027A270;
    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float* a = reinterpret_cast<float*>(physics + 0x1C);
    float* b = reinterpret_cast<float*>(p + 0x11C);
    a[2] = c;
    a[1] = c;
    a[0] = c;
    b[2] = c;
    b[1] = c;
    b[0] = c;

    int mode = 0;
    char* obj = *reinterpret_cast<char**>(p + 0x144);
    if (obj != 0) {
        mode = *reinterpret_cast<int*>(obj + 4);
    }
    if (mode == 77) {
        *reinterpret_cast<int*>(p + 0xA64) = 0;
        char* q = static_cast<char*>(Mesh__6CActorFv(self));
        char* vtable = *reinterpret_cast<char**>(q + 0x58);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0xC0);
        typedef void (*Callback)(void*, float);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0xC4);
        callback(q + thisOffset, lbl_8027A274);
    } else {
        *reinterpret_cast<int*>(p + 0xA64) = 1;
        char* q = static_cast<char*>(Mesh__6CActorFv(self));
        char* vtable = *reinterpret_cast<char**>(q + 0x58);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0xC0);
        typedef void (*Callback)(void*, float);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0xC4);
        callback(q + thisOffset, lbl_8027A278);
    }
}
}
