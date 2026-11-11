// Vexx (GJXP51) - Span Area 1: fn_80193cc4
// Address: 0x80193CC4 - 0x80193D54 (size 0x90)
// Symbol: fn_80193CC4 (fn_80193CC4)

extern "C" {
extern const float lbl_8027CD08;

void AddPhysics__6CActorFv(void *actor);
void SetCollides__6CActorFi(void *actor, int enabled);
void *fn_80182754(void *actor);

void fn_80193CC4(void *actor) {
    float *physics;
    void *camera;

    if (*(void **)((char *)actor + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    physics = (float *)*(void **)((char *)actor + 0x114);
    {
        float *v = (float *)((char *)physics + 0x1C);
        v[2] = lbl_8027CD08;
        v[1] = lbl_8027CD08;
        *(float *)((char *)physics + 0x1C) = lbl_8027CD08;
    }
    SetCollides__6CActorFi(actor, 1);
    *(unsigned int *)((char *)actor + 0x40) |= 0x20;

    camera = fn_80182754(actor);
    if (camera != 0) {
        camera = fn_80182754(actor);
        *(unsigned int *)((char *)camera + 0x5C4) &= ~0x2;
    }
}
}
