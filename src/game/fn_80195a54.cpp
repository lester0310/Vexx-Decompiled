// Vexx (GJXP51) - Span Area 1: fn_80195a54
// Address: 0x80195A54 - 0x80195AC4 (size 0x70)
// Symbol: HardLandingSetup__13CPlayerObjectFR6CActor

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027CDC8;
extern float fPLAYER_MAX_STEP_HEIGHT;

void AddPhysics__6CActorFv(void* actor);
void SetStepping__13CPlayerObjectFiff(void* actor, int a, float f1, float f2);

void HardLandingSetup__13CPlayerObjectFR6CActor(void* self)
{
    if (*(void**)((char*)self + 0x114) == 0)
    {
        AddPhysics__6CActorFv(self);
    }

    char* phys = *(char**)((char*)self + 0x114);
    float zero = lbl_8027CDC8;
    float rate = fPLAYER_MAX_STEP_HEIGHT;
    Vec3* v = (Vec3*)(phys + 0x1C);
    v->z = zero;
    v->y = zero;
    v->x = zero;
    *(float*)((char*)self + 0x848) = zero;

    SetStepping__13CPlayerObjectFiff(self, 1, rate, rate);
}
}
