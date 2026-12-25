// Vexx (GJXP51) - Span Area 1: fn_80188da8
// Address: 0x80188DA8 - 0x80188EE4 (size 0x13C)
// Symbol: ClimbLeapFallSetup__13CPlayerObjectFR6CActor (ClimbLeapFallSetup__13CPlayerObjectFR6CActor)

struct Vec3Words { int x, y, z; };
extern "C" {
extern const float lbl_8027C2F8;
extern const float lbl_8027C2FC;

void AddPhysics__6CActorFv(void* self);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int id);

void ClimbLeapFallSetup__13CPlayerObjectFR6CActor(void* self) {
    char* p = static_cast<char*>(self);

    const Vec3Words* src = (const Vec3Words*)(p + 0x35A0);
    if (*(int*)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* physics = *(char**)(p + 0x114);
    Vec3Words* dst = (Vec3Words*)(physics + 0x1C);
    *dst = *src;

    *(int*)(p + 0x37F8) = 0;
    *(float*)(p + 0xFB4) = lbl_8027C2F8;
    *(float*)(p + 0x3800) = lbl_8027C2FC;

    switch (*(unsigned*)(p + 0x35AC)) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
        PlayAnyModeAnimationFrom__6CActorFi(self, 164);
        break;
    case 0x10000:
    case 0x90000:
        PlayAnyModeAnimationFrom__6CActorFi(self, 167);
        break;
    case 0x20000:
    case 0xA0000:
        PlayAnyModeAnimationFrom__6CActorFi(self, 170);
        break;
    case 0x80000:
        PlayAnyModeAnimationFrom__6CActorFi(self, 164);
        break;
    }
}
}
