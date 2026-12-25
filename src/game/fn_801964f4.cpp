// Vexx (GJXP51)
extern "C" {
void AddPhysics__6CActorFv(void*);
extern const float lbl_8027CDF8;

struct Vector3 {
    float x, y, z;
};

void IgniteGauntletsSetup__13CPlayerObjectFR6CActor(void* actor) {
    char* p = (char*)actor;
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *(char**)(p + 0x114);
    Vector3* v = (Vector3*)(physics + 0x1c);
    float val = lbl_8027CDF8;
    v->z = val;
    v->y = val;
    *(float*)(physics + 0x1c) = val;
}
}
