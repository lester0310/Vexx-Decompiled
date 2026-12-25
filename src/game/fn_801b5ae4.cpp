// Vexx (GJXP51) - Span Area 1: fn_801b5ae4

extern "C" {
extern const float lbl_80281F3C;
void AddPhysics__6CActorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

void ExitSummonRockMode__Q26Bosses6CSumo2Fv(char* self) {
    float mass = *(float*)(self + 0x58C);
    *(float*)(self + 0x384) = lbl_80281F3C;
    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    SetMass__13CBasicPhysicsFf(*(void**)(self + 0x114), mass);
}
}
