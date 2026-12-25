extern "C" {
extern const float lbl_80281ECC; // 0.0f; const so the SetMass read does not depend on the 0x58C store

void ResetTargets__10CGeneralAiFv(void*);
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

void EnterPresummonMode__Q26Bosses5CSumoFv(char* self) {
    char* mode = *(char**)(self + 0x144);
    if (HasPtr(mode)) {
        *(int*)(mode + 0x24) = 1;
    }

    ResetTargets__10CGeneralAiFv(self);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    float* vel = (float*)(*(char**)(self + 0x114) + 0x1C);
    float zero = lbl_80281ECC;
    vel[2] = zero;
    vel[1] = zero;
    vel[0] = zero;

    // Explicit else plus a shared two-set `tmp` keeps the then-arm two insns
    // through both jump passes, so the if/else (barrier) survives cse1/cse2 and
    // the join keeps its own reload of +0x114 and a fresh lis for the constant.
    char* phys = *(char**)(self + 0x114);
    float tmp;
    float om;
    if (phys != 0) {
        tmp = *(float*)(phys + 4);
        om = tmp;
    } else {
        om = zero;
    }
    *(float*)(self + 0x58C) = om;

    tmp = lbl_80281ECC;
    SetMassHelper(self, tmp);
}
}
