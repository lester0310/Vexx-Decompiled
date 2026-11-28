extern "C" {
extern float lbl_80281ECC; // non-const: 1 load into f0 for vel/oldMass, 1 reload into f31 for SetMassHelper

void fn_801CF960(void*);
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

void fn_801B3DD4(char* self) {
    volatile char pad[4];
    char* mode = *(char**)(self + 0x144);
    if (HasPtr(mode)) {
        *(int*)(mode + 0x24) = 1;
    }

    fn_801CF960(self);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    float* vel = (float*)(*(char**)(self + 0x114) + 0x1C);
    float zero = 0.0f;
    vel[1] = zero;
    vel[2] = zero;
    vel[0] = zero;

    char* phys = *(char**)(self + 0x114);
    float oldMass = zero;
    if (phys != 0) {
        oldMass = *(float*)(phys + 4);
    }
    *(float*)(self + 0x58C) = oldMass;

    SetMassHelper(self, 0.0f);
}
}
