// Vexx (GJXP51)
extern "C" {
void AddPhysics__6CActorFv(void*);
extern const float lbl_80281EE4;

struct Vector3 {
    float x, y, z;
};

void AdvanceKnockout3Mode__Q26Bosses5CSumoFf(void* actor) {
    char* p = (char*)actor;
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *(char**)(p + 0x114);
    Vector3* v = (Vector3*)(physics + 0x1c);
    float val = lbl_80281EE4;
    v->z = val;
    v->y = val;
    *(float*)(physics + 0x1c) = val;
}
}
