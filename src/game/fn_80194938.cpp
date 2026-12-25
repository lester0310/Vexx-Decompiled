// Vexx (GJXP51) - Span Area 1: PoleIdleSetup__13CPlayerObjectFR6CActor
// Address: 0x80194938 - 0x8019499C (size 0x64)
// Symbol: PoleIdleSetup__13CPlayerObjectFR6CActor (PoleIdleSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern const float lbl_8027CD58;

void AddPhysics__6CActorFv(void*);

void PoleIdleSetup__13CPlayerObjectFR6CActor(void* self) {
    if (*(void**)((char*)self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* p = *(char**)((char*)self + 0x114);
    float c = lbl_8027CD58;
    float* a = (float*)(p + 0x1c);
    float* b = (float*)((char*)self + 0x11c);
    a[2] = c;
    a[1] = c;
    a[0] = c;
    b[2] = c;
    b[1] = c;
    b[0] = c;
}
}
