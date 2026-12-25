extern "C" {
extern const float lbl_80281F40;

void ResetTargets__10CGeneralAiFv(void*);
void* Player__6CLevelCFi(void* level, int index);
void fn_801D3518(void*, void*);
void AddPhysics__6CActorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

static inline bool HasPtr(const void* p) {
    return p != 0;
}

static inline void SetMassHelper(char* p, float mass) {
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    SetMass__13CBasicPhysicsFf(*(void**)(p + 0x114), mass);
}

void EnterThrowRockMode__Q26Bosses6CSumo2Fv(char* self) {
    char* mode = *(char**)(self + 0x144);
    if (HasPtr(mode)) {
        *(int*)(mode + 0x24) = 1;
    }

    char* target = self + 0x558;
    ResetTargets__10CGeneralAiFv(self);
    fn_801D3518(target, Player__6CLevelCFi(*(void**)(self + 0x58), 0));

    char* phys = *(char**)(self + 0x114);
    float oldMass;
    if (phys != 0) {
        oldMass = *(float*)(phys + 4);
    } else {
        oldMass = lbl_80281F40;
    }
    *(float*)(self + 0x58C) = oldMass;

    SetMassHelper(self, lbl_80281F40);
}
}
