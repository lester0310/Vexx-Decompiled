extern "C" {
extern const float lbl_80281F10;
extern const float lbl_80281F14;

void fn_801CF960();
void* Player__6CLevelCFi(void* level, int index);
void fn_801D3518(void* sub, void* player);
void AddPhysics__6CActorFv(void* actor);
void SetMass__13CBasicPhysicsFf(void* phys, float mass);

void fn_801B5050(char* self) {
    float zero = lbl_80281F10;
    char* sub = self + 1368;
    *(float*)(self + 1632) = zero;
    fn_801CF960();

    void* level = *(void**)(self + 88);
    void* player = Player__6CLevelCFi(level, 0);
    fn_801D3518(sub, player);

    char* phys = *(char**)(self + 276);
    *(float*)(self + 900) = lbl_80281F14;

    float mass;
    if (phys != 0) {
        mass = *(float*)(phys + 4);
    } else {
        mass = zero;
    }

    float zero2 = lbl_80281F10;
    *(float*)(self + 1420) = mass;

    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }

    SetMass__13CBasicPhysicsFf(*(void**)(self + 276), zero2);
}
}
