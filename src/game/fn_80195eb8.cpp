// Vexx (GJXP51)
extern "C" {
void ReduceVelocity__13CPlayerObjectFf(void*);

void WaitForAnimEndThenGoToIdleMode__13CPlayerObjectFR6CActorf(char* self) {
    ReduceVelocity__13CPlayerObjectFf(self);
    if (*(int*)(self + 0xa34) != 0) {
        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Method)(void*, int);
        Method m = *(Method*)(vtable + 0x264);
        m(self + offset, 1);
    }
}
}
