// Vexx (GJXP51) - Span Area 1: fn_80172ca8
// Address: 0x80172CA8 - 0x80172D98 (size 0xF0)
// Symbol: InhibitorShakeSetup__13CPlayerObjectFR6CActor (InhibitorShakeSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027A3DC;
extern const float m_ZeroVector__6CActor[];

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void AddPhysics__6CActorFv(void*);

void InhibitorShakeSetup__13CPlayerObjectFR6CActor(void* self) {
    char pad[3];
    (void)pad;

    char* p = (char*)self;
    float rate = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 1, rate, rate);

    if (*(void**)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(p + 0x114);
    float zero = lbl_8027A3DC;
    *(float*)(phys + 0x1C) = zero;

    if (*(void**)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys2 = *(char**)(p + 0x114);
    *(float*)(phys2 + 0x24) = zero;

    char* phys3 = *(char**)(p + 0x114);
    const float* v;
    if (phys3 != 0) {
        v = (const float*)(phys3 + 0x1C);
    } else {
        v = m_ZeroVector__6CActor;
    }

    float cmpZero = lbl_8027A3DC;
    if (v[1] > cmpZero) {
        if (*(void**)(p + 0x114) == 0) {
            AddPhysics__6CActorFv(self);
        }
        char* phys4 = *(char**)(p + 0x114);
        float* outV = (float*)(phys4 + 0x1C);
        const float* inV;
        if (phys4 != 0) {
            inV = (const float*)(phys4 + 0x1C);
        } else {
            inV = m_ZeroVector__6CActor;
        }
        outV[1] = -inV[1];
    }
}
}
