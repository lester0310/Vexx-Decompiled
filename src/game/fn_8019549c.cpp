// Vexx (GJXP51) - Span Area 1: fn_8019549c
// Address: 0x8019549C - 0x8019550C (size 0x70)
// Symbol: fn_8019549C (fn_8019549C)



extern "C" {
void fn_8016DD68(void* self);
void SetCarriedActorPositionRotation__13CPlayerObjectFv(void* self);

void fn_8019549C(void* self) {
    if (*(int*)((char*)self + 0xD30) == 0) {
        *(unsigned int*)((char*)self + 0x44) &= ~0x01000000U;
        char* vtbl = *(char**)((char*)self + 0x260);
        short delta = *(short*)(vtbl + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *(Callback*)(vtbl + 0x264);
        callback((char*)self + delta, 0x1E);
    } else {
        fn_8016DD68(self);
        SetCarriedActorPositionRotation__13CPlayerObjectFv(self);
    }
}
}
