// Vexx (GJXP51) - Span Area 1: fn_801b59ac
// Address: 0x801B59AC - 0x801B5A78 (size 0xCC)
// Symbol: EnterSummonRockMode__Q26Bosses6CSumo2Fv (EnterSummonRockMode__Q26Bosses6CSumo2Fv)

extern "C" {
extern const float lbl_80281F34;
extern const float lbl_80281F38;
void ResetTargets__10CGeneralAiFv(void*);
void* Player__6CLevelCFi(void*, int);
void fn_801D3518(void*, void*);
void AddPhysics__6CActorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

void EnterSummonRockMode__Q26Bosses6CSumo2Fv(char* self) {
    char* target = *(char**)(self + 0x144);
    bool hasTarget = (target != 0);
    if (hasTarget) {
        *(int*)(target + 0x24) = 1;
    }

    char* rotation = self + 0x558;
    ResetTargets__10CGeneralAiFv(self);

    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    fn_801D3518(rotation, player);

    *(float*)(self + 0x384) = lbl_80281F34;

    char* physics = *(char**)(self + 0x114);
    float mass;
    if (physics != 0) {
        mass = *(float*)(physics + 4);
    } else {
        mass = lbl_80281F38;
    }
    *(float*)(self + 0x58C) = mass;

    float finalMass = lbl_80281F38;
    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    SetMass__13CBasicPhysicsFf(*(void**)(self + 0x114), finalMass);
}
}
