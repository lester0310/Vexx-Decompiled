// Vexx (GJXP51) - Span Area 1: fn_8019549c
// Address: 0x8019549C - 0x8019550C (size 0x70)
// Symbol: FallCarryingActorAdvance__13CPlayerObjectFR6CActorf (FallCarryingActorAdvance__13CPlayerObjectFR6CActorf)



extern "C" {
void FallAdvance__13CPlayerObjectFR6CActorf(void* self);
void SetCarriedActorPositionRotation__13CPlayerObjectFv(void* self);

void FallCarryingActorAdvance__13CPlayerObjectFR6CActorf(void* self) {
    if (*(int*)((char*)self + 0xD30) == 0) {
        *(unsigned int*)((char*)self + 0x44) &= ~0x01000000U;
        char* vtbl = *(char**)((char*)self + 0x260);
        short delta = *(short*)(vtbl + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *(Callback*)(vtbl + 0x264);
        callback((char*)self + delta, 0x1E);
    } else {
        FallAdvance__13CPlayerObjectFR6CActorf(self);
        SetCarriedActorPositionRotation__13CPlayerObjectFv(self);
    }
}
}
