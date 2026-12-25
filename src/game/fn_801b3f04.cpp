// Vexx (GJXP51)
extern "C" {
void AddPhysics__6CActorFv(void*);
void SetMass__13CBasicPhysicsFf(void*, float);

void ExitPresummonMode__Q26Bosses5CSumoFv(char* self) {
    float mass = *(float*)(self + 0x58c);
    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    SetMass__13CBasicPhysicsFf(*(void**)(self + 0x114), mass);
}
}
