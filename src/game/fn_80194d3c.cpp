// Vexx (GJXP51)
extern "C" {
void AddPhysics__6CActorFv(void*);

void PulseJumpSetup__13CPlayerObjectFR6CActor(char* self) {
    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(self + 0x114);
    *(float*)(phys + 0x20) = *(float*)(self + 0x2d0);
    *(int*)(self + 0xa6c) = 5;
}
}
