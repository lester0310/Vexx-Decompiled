// Vexx (GJXP51)
extern "C" {
void LoseStonePowerupAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (*(unsigned char*)(self + 0x6c) != 0) {
        int arg = 1;
        if (*(unsigned char*)(self + 0x69) & 0x20) {
            arg = 0x41;
        }
        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Method)(void*, int);
        Method m = *(Method*)(vtable + 0x264);
        m(self + offset, arg);
    }
}
}
