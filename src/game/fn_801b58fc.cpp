// Vexx (GJXP51) - Span Area 1: fn_801b58fc
// Address: 0x801B58FC - 0x801B5988 (size 0x8C)
// Symbol: AdvanceEdgeGrabMode__Q26Bosses6CSumo2Ff (AdvanceEdgeGrabMode__Q26Bosses6CSumo2Ff)

extern "C" {
extern const float lbl_80281F30;
void AddPhysics__6CActorFv(void*);
void EndRound__Q26Bosses5CSumoFii(void*, int, int);

void AdvanceEdgeGrabMode__Q26Bosses6CSumo2Ff(char* self) {
    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(self + 276);
    float zero = lbl_80281F30;
    float* p = (float*)(phys + 28);
    p[2] = zero;
    p[1] = zero;
    p[0] = zero;

    if (self[108] != 0) {
        EndRound__Q26Bosses5CSumoFii(self, 0, 0);
        char* vtable = *(char**)(self + 608);
        short thisOffset = *(short*)(vtable + 608);
        typedef void (*Fn)(void*, int);
        Fn fn = *(Fn*)(vtable + 612);
        fn(self + thisOffset, 0);
    }
}
}
